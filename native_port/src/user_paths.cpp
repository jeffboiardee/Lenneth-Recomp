#include "user_paths.h"

#include <sys/stat.h>

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <filesystem>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>

#include <cstdint>
#else
#include <unistd.h>
#endif

namespace {

std::string env(const char *name) {
    const char *v = std::getenv(name);
    return v != nullptr ? std::string(v) : std::string();
}

void set_env(const char *name, const std::string &value) {
#if defined(_WIN32)
    _putenv_s(name, value.c_str());
#else
    ::setenv(name, value.c_str(), 1);
#endif
}

void set_if_unset(const char *name, const std::string &value) {
    if (env(name).empty() && !value.empty()) set_env(name, value);
}

std::string slashes(std::string s) {
    for (char &c : s) {
        if (c == '\\') c = '/';
    }
    return s;
}

std::string parent(const std::string &p) {
    const auto slash = p.find_last_of('/');
    return slash == std::string::npos ? std::string(".") : p.substr(0, slash);
}

bool ends_with(const std::string &s, const std::string &suffix) {
    return s.size() >= suffix.size() && s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

// The data folder when not portable.
std::string home_base() {
#if defined(_WIN32)
    const std::string a = env("APPDATA");
    return a.empty() ? std::string() : slashes(a) + "/ValkyrieProfileRecomp";
#elif defined(__APPLE__)
    const std::string h = env("HOME");
    return h.empty() ? std::string() : h + "/Library/Application Support/ValkyrieProfileRecomp";
#else
    std::string base = env("XDG_DATA_HOME");
    if (base.empty()) {
        const std::string h = env("HOME");
        if (h.empty()) return std::string();
        base = h + "/.local/share";
    }
    return base + "/ValkyrieProfileRecomp";
#endif
}

std::string game_data_base() {
#if defined(_WIN32)
    std::string a = env("LOCALAPPDATA");
    if (a.empty()) a = env("APPDATA");
    return a.empty() ? std::string() : slashes(a) + "/ValkyrieProfileRecomp";
#else
    return home_base();
#endif
}

}  // namespace

std::string valkyrie_program_dir() {
#if defined(_WIN32)
    wchar_t buf[32768];
    const DWORD n = GetModuleFileNameW(nullptr, buf, sizeof buf / sizeof buf[0]);
    if (n == 0 || n >= sizeof buf / sizeof buf[0]) return ".";
    const std::string p = slashes(std::filesystem::path(std::wstring(buf, n)).u8string());
    return parent(p);
#elif defined(__APPLE__)
    char buf[4096];
    std::uint32_t n = sizeof buf;
    if (_NSGetExecutablePath(buf, &n) == 0) {
        char real[PATH_MAX];
        const std::string p = ::realpath(buf, real) != nullptr ? std::string(real) : std::string(buf);
        return parent(p);
    }
    return ".";
#else
    char buf[4096];
    const ssize_t n = ::readlink("/proc/self/exe", buf, sizeof buf - 1);
    return n > 0 ? parent(std::string(buf, static_cast<std::size_t>(n))) : std::string(".");
#endif
}

namespace {

// The folder the player unpacked: the program's, or on macOS the one holding the .app bundle.
std::string install_dir_of(const std::string &program_dir) {
#if defined(__APPLE__)
    // <install>/Lenneth Recomp.app/Contents/MacOS
    if (ends_with(program_dir, "/Contents/MacOS")) {
        const std::string app = parent(parent(program_dir));
        if (ends_with(app, ".app")) return parent(app);
    }
#endif
    return program_dir;
}

// Whether files can be made in `dir` (made if missing): a test file written and removed.
bool folder_writable(const std::string &dir) {
    std::error_code ec;
    const std::filesystem::path d = std::filesystem::u8path(dir);
    std::filesystem::create_directories(d, ec);
    const std::filesystem::path probe = d / ".write-test";
    std::FILE *f = nullptr;
#if defined(_WIN32)
    f = _wfopen(probe.wstring().c_str(), L"wb");
#else
    f = std::fopen(probe.c_str(), "wb");
#endif
    if (f == nullptr) return false;
    const bool ok = std::fputc('x', f) != EOF;
    std::fclose(f);
    std::filesystem::remove(probe, ec);
    return ok;
}

}  // namespace

std::string valkyrie_portable_marker() { return install_dir_of(valkyrie_program_dir()) + "/portable.txt"; }

ValkyriePaths valkyrie_paths(int portable) {
    ValkyriePaths p;
    p.program_dir = valkyrie_program_dir();
    p.install_dir = install_dir_of(p.program_dir);
    if (portable < 0) {
        // Releases ship portable.txt (scripts/ci/package_release.py): portable unless the player removed it, or the
        // folder can't be written (unzipped under Program Files, a read-only drive), when the user folders are used.
        struct stat st {};
        p.portable = ::stat((p.install_dir + "/portable.txt").c_str(), &st) == 0 && folder_writable(p.install_dir + "/save");
    } else {
        p.portable = portable != 0;
    }
    if (p.portable) {
        p.save_dir = p.install_dir + "/save";
        p.data_dir = p.install_dir + "/game-data";
        p.settings_file = p.install_dir + "/vp-settings.ini";
        p.custom_root = p.install_dir;
    } else {
        const std::string base = home_base();
        p.save_dir = base;
        const std::string data = game_data_base();
        p.data_dir = data.empty() ? std::string() : data + "/game-data";
        p.settings_file = base.empty() ? std::string() : base + "/vp-settings.ini";
        p.custom_root = base;
    }
    // The player's own overrides, as the game reads them: VALKYRIE_SAVE_DIR is also where the custom-* folders go.
    auto env = [](const char *n) {
        const char *v = std::getenv(n);
        return v != nullptr ? std::string(v) : std::string();
    };
    if (const std::string v = env("VALKYRIE_SAVE_DIR"); !v.empty()) {
        p.save_dir = v;
        p.custom_root = v;
        if (!p.portable) p.settings_file = v + "/vp-settings.ini";
    }
    if (const std::string v = env("VALKYRIE_DATA_DIR"); !v.empty()) p.data_dir = v;
    if (const std::string v = env("VALKYRIE_SETTINGS"); !v.empty()) p.settings_file = v;
    return p;
}

void valkyrie_apply_paths() {
    const ValkyriePaths p = valkyrie_paths();
#if !defined(VALKYRIE_RELEASE_BUILD)
    if (!p.portable) return;  // a developer build keeps its source-tree defaults
#endif
    std::error_code ec;
    if (!p.save_dir.empty()) std::filesystem::create_directories(std::filesystem::u8path(p.save_dir), ec);
    set_if_unset("VALKYRIE_SAVE_DIR", p.save_dir);
    set_if_unset("VALKYRIE_DATA_DIR", p.data_dir);
    set_if_unset("VALKYRIE_SETTINGS", p.settings_file);
    if (!p.custom_root.empty()) {
        set_if_unset("VALKYRIE_CUSTOM_BGM", p.custom_root + "/custom-bgm");
        set_if_unset("VALKYRIE_CUSTOM_SFX", p.custom_root + "/custom-sfx");
        set_if_unset("VALKYRIE_CUSTOM_UNDUB", p.custom_root + "/custom-undub");
        set_if_unset("VALKYRIE_CUSTOM_VOICES", p.custom_root + "/custom-voices");
        set_if_unset("VALKYRIE_CUSTOM_VIDEOS", p.custom_root + "/custom-videos");
    }
}
