#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of small predicates used by VirtualPad::touch_update and the title screen's input poll.
//   CCursor::IsBackButton (ELF 0x2ee868), CCursor::IsPush(int) (ELF 0x2ee89c), CCursor::IsTrig(int) (ELF 0x2ee924),
//   CCursor::IsRelease(int) (ELF 0x2ee9a8),
//   CSprSSBP::StInfoSSAE::IsTouch(StSprVec*) (ELF 0x2e8008), StInfoSSAE::IsRelease() (ELF 0x2e8094).
// The CCursor static slot holds the address of CCursor::s_pInstance. The idx < 0 path allocates the 0x74-byte instance
// on first use. The original writes most of that block field by field. This port zeroes all of it.

#define PTR_s_pInstance_00bc1f68 LIFT_DATA_AT(0xac1f68)
#define PTR_s_instance_00bc0fd0 LIFT_DATA_AT(0xac0fd0)

namespace {

constexpr unsigned long kCCursorBytes = 0x74;

template <typename T>
T read_at(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

template <typename T>
void write_at(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

void **cursor_static() {
    return reinterpret_cast<void **>(lift_load(&PTR_s_pInstance_00bc1f68, 0, 8));
}

unsigned int ccursor_is_back_button() {
    void *inst = *cursor_static();
    if (read_at<std::int32_t>(inst, 0x64) != 1) {
        return 0;
    }
    auto *other = reinterpret_cast<unsigned char *>(lift_load(&PTR_s_instance_00bc0fd0, 0, 8));
    other[0x92] = 1;
    return 1;
}

// Shared shape of IsPush/IsTrig/IsRelease: a per-slot byte at base_off + idx, or the fallback byte for idx < 0 and
// out-of-range idx. Only the idx < 0 path allocates the instance, as in the original.
unsigned int ccursor_flag(int idx, unsigned long fallback_off, unsigned long base_off) {
    void **static_slot = cursor_static();
    auto *inst = static_cast<unsigned char *>(*static_slot);
    if (idx < 0) {
        if (inst == nullptr) {
            inst = static_cast<unsigned char *>(::operator new(kCCursorBytes));
            std::memset(inst, 0, kCCursorBytes);
            *static_slot = inst;
        }
        return inst[fallback_off];
    }
    if (idx >= read_at<std::int32_t>(inst, 0x14)) {
        return inst[fallback_off];
    }
    return inst[base_off + idx];
}

unsigned int ccursor_is_push(int idx) { return ccursor_flag(idx, 0x2, 0x4a); }

// CCursor::IsTrig(int) (ELF 0x2ee924) and CCursor::IsRelease(int) (ELF 0x2ee9a8).
unsigned int ccursor_is_trig(int idx) { return ccursor_flag(idx, 0x0, 0x40); }

unsigned int ccursor_is_release(int idx) { return ccursor_flag(idx, 0x1, 0x45); }

}  // namespace
bool pad_nav_touch_counts(const void *ssae);  // lift/pad_nav_port.cpp
void pad_nav_note_query(const void *ssae);
namespace {

unsigned int stinfo_ssae_is_touch(void *self, void *out) {
    if (out != nullptr) {
        write_at<std::uint32_t>(out, 0, read_at<std::uint32_t>(self, 0x30e8));
        write_at<std::uint32_t>(out, 4, read_at<std::uint32_t>(self, 0x30ec));
    }
    auto *b = static_cast<const unsigned char *>(self);
    pad_nav_note_query(self);
    return (b[0x6] != 0 && b[0x5] != 0 && b[0xe] != 0 && pad_nav_touch_counts(self)) ? 1u : 0u;
}

unsigned int stinfo_ssae_is_release(void *self) {
    auto *b = static_cast<const unsigned char *>(self);
    pad_nav_note_query(self);
    return (b[0x6] != 0 && b[0x5] != 0 && b[0xc] != 0) ? 1u : 0u;
}

} // namespace

static lift_fn_register lift_reg_ccursor_is_back_button(0x2ee868UL, reinterpret_cast<void *>(&ccursor_is_back_button));
static lift_fn_register lift_reg_ccursor_is_push(0x2ee89cUL, reinterpret_cast<void *>(&ccursor_is_push));
static lift_fn_register lift_reg_ccursor_is_trig(0x2ee924UL, reinterpret_cast<void *>(&ccursor_is_trig));
static lift_fn_register lift_reg_ccursor_is_release(0x2ee9a8UL, reinterpret_cast<void *>(&ccursor_is_release));
static lift_fn_register lift_reg_stinfo_ssae_is_touch(0x2e8008UL, reinterpret_cast<void *>(&stinfo_ssae_is_touch));
static lift_fn_register lift_reg_stinfo_ssae_is_release(0x2e8094UL, reinterpret_cast<void *>(&stinfo_ssae_is_release));
