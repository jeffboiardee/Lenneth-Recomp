#include <dlfcn.h>

#include <cstdio>
#include <cstring>
#include <set>

#include "native_port/lift/data_image.h"

#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::EventListener::init(Type, const std::string&, const std::function<void(Event*)>&) (Ghidra
// 0x8d5da0, vaddr 0x7d5da0). The generator skipped the body because its header comment contains "cocos2d::".
// The callback is copied into _onEvent at +0x10 (the original copies it into a temporary and swaps; the slot is
// empty at this point, so copying in place is equivalent).
//
// libc++ std::function layout: a 0x20-byte small buffer then __f_ at +0x20. __f_ is null (empty), points at the
// buffer (stored inline: clone into it via vtable +0x18), or points at a heap __func (clone via vtable +0x10).
//
// Lifted callers build their stack std::function as separate locals, so the +0x20 read can land on unrelated stack
// (a canary, say). A __f_ is trusted only if its __func's vptr points into the data image's vtable range and the
// operator() slot holds a code vaddr; anything else is treated as empty and reported once per caller, so that
// caller can be hand-ported when its callback matters.
namespace {

constexpr unsigned long kVtablesLo = 0x9c0000UL;  // .data.rel.ro start (first address past .text)
constexpr unsigned long kVtablesHi = 0xc90000UL;

// f must be a canonical, aligned user address (macOS maps nothing useful below 4 GiB) before it is read.
bool plausible_func(const unsigned char *f) {
    const unsigned long addr = reinterpret_cast<unsigned long>(f);
    if (addr < 0x100000000UL || addr >= (1UL << 47) || (addr & 7) != 0) return false;
    const unsigned long vptr = *reinterpret_cast<const unsigned long *>(f);
    const unsigned long lo = reinterpret_cast<unsigned long>(&LIFT_DATA_AT(kVtablesLo));
    const unsigned long hi = reinterpret_cast<unsigned long>(&LIFT_DATA_AT(kVtablesHi));
    if (vptr < lo || vptr >= hi || (vptr & 7) != 0) return false;
    const unsigned long call = *reinterpret_cast<const unsigned long *>(vptr + 0x30);
    return call >= LIFT_DATA_IMAGE_LO && call < kVtablesLo;
}

}  // namespace

// Shared with event_listener_custom_port.cpp.
void lift_copy_std_function(unsigned char *dst, const unsigned char *src);
void lift_copy_std_function(unsigned char *dst, const unsigned char *src) {
    std::memset(dst, 0, 0x28);
    unsigned char *f = *reinterpret_cast<unsigned char *const *>(src + 0x20);
    if (!f) return;
    if (!plausible_func(f)) {
        // Frames 2 and 3: past the listener init ports, the lifted body that built the function.
        static std::set<void *> reported;
        void *caller = __builtin_return_address(3);
        if (reported.insert(caller).second) {
            Dl_info a = {}, b = {};
            dladdr(__builtin_return_address(2), &a);
            dladdr(caller, &b);
            std::fprintf(stderr, "lift: std::function with implausible __f_ %p treated as empty (from %s <- %s)\n",
                         static_cast<void *>(f), a.dli_sname ? a.dli_sname : "?", b.dli_sname ? b.dli_sname : "?");
        }
        return;
    }
    const unsigned long vptr = *reinterpret_cast<unsigned long *>(f);
    unsigned char **dst_f = reinterpret_cast<unsigned char **>(dst + 0x20);
    if (f == src) {
        lift_icall(reinterpret_cast<void *>(vptr + 0x18), f, dst);
        *dst_f = dst;
    } else {
        *dst_f = reinterpret_cast<unsigned char *>(lift_icall(reinterpret_cast<void *>(vptr + 0x10), f));
    }
}

namespace {

unsigned long event_listener_init(unsigned char *self, unsigned int type, const lift_string *listener_id,
                                  const unsigned char *callback) {
    lift_copy_std_function(self + 0x10, callback);
    *reinterpret_cast<unsigned int *>(self + 0x40) = type;

    // NDK libc++ string layout: a short string keeps its size in the first byte's upper bits, a long string holds
    // the size at +8 and the data pointer at +0x10.
    const unsigned char *src = reinterpret_cast<const unsigned char *>(listener_id);
    const char *text = nullptr;
    unsigned long length = 0;
    if ((src[0] & 1) == 0) {
        text = reinterpret_cast<const char *>(src + 1);
        length = src[0] >> 1;
    } else {
        text = *reinterpret_cast<const char *const *>(src + 0x10);
        length = *reinterpret_cast<const unsigned long *>(src + 8);
    }
    lift_string_assign(reinterpret_cast<lift_string *>(self + 0x48), text, length);

    self[0x60] = 0;
    *reinterpret_cast<unsigned short *>(self + 0x70) = 0x101;
    return 1;
}

}  // namespace

unsigned long event_listener_check_available(unsigned char *self) {
    return *reinterpret_cast<unsigned long *>(self + 0x30) != 0;
}

static lift_fn_register lift_reg_event_listener_init(
    0x7d5da0UL, reinterpret_cast<void *>(&event_listener_init));
static lift_fn_register lift_reg_event_listener_check_available(
    0x7d5ebcUL, reinterpret_cast<void *>(&event_listener_check_available));
