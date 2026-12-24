// Windows versions of the POSIX calls declared in win_compat.h and win/include.
#include <cstdlib>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>

#include <atomic>
#include <cstdio>
#include <mutex>
#include <random>
#include <string>

#include "native_port/win/win_compat.h"
#include <dlfcn.h>
#include <execinfo.h>
#include <sys/mman.h>

// Paths are UTF-8 throughout: win/valkyrie_game.manifest sets the process code page.
int lift_win_rename(const char *from, const char *to) {
    return MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) ? 0 : -1;
}

std::string lift_win_exe_dir() {
    char buf[4096];
    const DWORD n = GetModuleFileNameA(nullptr, buf, sizeof buf);
    if (n == 0 || n >= sizeof buf) return ".";
    std::string p(buf, n);
    for (char &c : p) {
        if (c == '\\') c = '/';
    }
    return p.substr(0, p.find_last_of('/'));
}

unsigned int arc4random() {
    static thread_local std::random_device source;
    return source();
}

// The callers release the block with free(), so it has to come from malloc, which aligns to 16 bytes on x64.
int posix_memalign(void **out, std::size_t alignment, std::size_t size) {
    if (alignment > 16) return 22;  // EINVAL
    *out = std::malloc(size);
    return *out != nullptr ? 0 : 12;  // ENOMEM
}

// Reserved address space whose pages are committed when first touched, as an anonymous POSIX mapping behaves (the
// audio code reserves far more than it decodes).
namespace {
struct LazyRange {
    std::atomic<std::uintptr_t> lo{0}, hi{0};
};
LazyRange g_lazy[4096];
std::mutex g_lazy_mutex;

LONG CALLBACK commit_on_touch(EXCEPTION_POINTERS *p) {
    const EXCEPTION_RECORD *r = p->ExceptionRecord;
    if (r->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || r->NumberParameters < 2) return EXCEPTION_CONTINUE_SEARCH;
    const std::uintptr_t a = r->ExceptionInformation[1];
    for (const LazyRange &range : g_lazy) {
        const std::uintptr_t lo = range.lo.load(std::memory_order_acquire), hi = range.hi.load(std::memory_order_acquire);
        if (lo == 0 || a < lo || a >= hi) continue;
        const std::uintptr_t start = a & ~static_cast<std::uintptr_t>(0xffff);
        const std::uintptr_t end = start + 0x10000 < hi ? start + 0x10000 : hi;
        if (VirtualAlloc(reinterpret_cast<void *>(start), end - start, MEM_COMMIT, PAGE_READWRITE)) {
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        break;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
}  // namespace

extern "C" void *mmap(void *, std::size_t bytes, int, int, int, long long) {
    static const bool handler = AddVectoredExceptionHandler(1, commit_on_touch) != nullptr;
    std::lock_guard<std::mutex> lock(g_lazy_mutex);
    for (LazyRange &range : g_lazy) {
        if (!handler || range.lo.load() != 0) continue;
        void *p = VirtualAlloc(nullptr, bytes, MEM_RESERVE, PAGE_READWRITE);
        if (p == nullptr) return MAP_FAILED;
        range.hi.store(reinterpret_cast<std::uintptr_t>(p) + bytes, std::memory_order_release);
        range.lo.store(reinterpret_cast<std::uintptr_t>(p), std::memory_order_release);
        return p;
    }
    void *p = VirtualAlloc(nullptr, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    return p != nullptr ? p : MAP_FAILED;
}
extern "C" int munmap(void *address, std::size_t) {
    std::lock_guard<std::mutex> lock(g_lazy_mutex);
    for (LazyRange &range : g_lazy) {
        if (range.lo.load() == reinterpret_cast<std::uintptr_t>(address)) range.lo.store(0, std::memory_order_release);
    }
    return VirtualFree(address, 0, MEM_RELEASE) ? 0 : -1;
}

namespace {
std::mutex g_symbol_mutex;
bool symbols_ready() {
    static const bool ok = [] {
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
        return SymInitialize(GetCurrentProcess(), nullptr, TRUE) != FALSE;
    }();
    return ok;
}
}  // namespace

extern "C" int backtrace(void **frames, int size) {
    return CaptureStackBackTrace(1, static_cast<DWORD>(size), frames, nullptr);
}

extern "C" int dladdr(const void *address, Dl_info *info) {
    static thread_local char name[512];
    std::lock_guard<std::mutex> lock(g_symbol_mutex);
    if (!symbols_ready()) return 0;
    alignas(SYMBOL_INFO) char buf[sizeof(SYMBOL_INFO) + 512] = {};
    auto *s = reinterpret_cast<SYMBOL_INFO *>(buf);
    s->SizeOfStruct = sizeof(SYMBOL_INFO);
    s->MaxNameLen = 511;
    DWORD64 off = 0;
    if (!SymFromAddr(GetCurrentProcess(), reinterpret_cast<DWORD64>(address), &off, s)) return 0;
    std::snprintf(name, sizeof name, "%s", s->Name);
    *info = Dl_info{"", reinterpret_cast<void *>(s->ModBase), name, reinterpret_cast<void *>(s->Address)};
    return 1;
}

extern "C" void backtrace_symbols_fd(void *const *frames, int size, int fd) {
    for (int i = 0; i < size; ++i) {
        char line[700];
        HMODULE mod = nullptr;
        char path[MAX_PATH] = "?";
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               static_cast<const char *>(frames[i]), &mod)) {
            GetModuleFileNameA(mod, path, sizeof path);
        }
        const char *base = path;
        for (const char *p = path; *p; ++p) {
            if (*p == '\\') base = p + 1;
        }
        Dl_info di{};
        const bool named = dladdr(frames[i], &di) != 0;
        // module+offset can be looked up later with llvm-symbolizer.
        const int n = std::snprintf(line, sizeof line, "%-3d %s+0x%llx %s\n", i, base,
                                    static_cast<unsigned long long>(static_cast<char *>(frames[i]) - reinterpret_cast<char *>(mod)),
                                    named ? di.dli_sname : "");
        if (n > 0) ::_write(fd, line, static_cast<unsigned>(n < static_cast<int>(sizeof line) ? n : static_cast<int>(sizeof line) - 1));
    }
}
