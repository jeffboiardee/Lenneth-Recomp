#include <cstdint>

#include "native_port/lift/font_manager_singleton.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the GFontManager wrappers that TaskManager::addScene calls: setFontGroup (ELF 0x3b2dd0) and
// callModuleChange (ELF 0x3b3798). Each wrapper gets the FontManager singleton through font_manager_singleton(), then
// runs the FontManager body as a local function: FontManager::setFontGroup (0x3cfbf0) and FontManager::callModuleChange
// (0x3cfe48).
// Divergence: callModuleChange sets the vector<int> end back to begin after its loop. The decompile's post-loop
// store is ambiguous; this matches the clear that the loop implies.

namespace {

constexpr int kFontGroupCount = 10;
constexpr unsigned long kFontGroupOffset = 0x12c8;
constexpr unsigned long kFontGroupStride = 0x90;
constexpr std::uint64_t kDequeBlockElements = 170;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void font_manager_set_font_group_body(void *self, int group) {
    if (static_cast<unsigned>(group) <= kFontGroupCount) {
        *field<std::int32_t>(self, kFontGroupOffset) = group;
    }
}

// Clears the labels of the current group. Each entry in the group's deque is hidden and reset.
void font_manager_call_module_change_body(void *self) {
    std::int32_t group = *field<std::int32_t>(self, kFontGroupOffset);
    unsigned char *g = static_cast<unsigned char *>(self) + static_cast<std::int64_t>(group) * kFontGroupStride;

    *field<std::int32_t>(g, 0xd14) = 0;
    *field<std::uint8_t>(g, 0xcf5) = 0;
    *field<std::uint32_t>(g, 0xd00) = *field<std::uint8_t>(g, 0xcfe) == 0 ? 0u : 0xffffffu;

    std::int32_t *begin = *field<std::int32_t *>(g, 0xcc0);
    std::int32_t *end = *field<std::int32_t *>(g, 0xcc8);
    if (begin != end) {
        void **map = *field<void **>(g, 0xc98);
        std::uint64_t start = *field<std::uint64_t>(g, 0xcb0);
        for (std::int32_t *p = begin; p != end; ++p) {
            std::uint64_t index = start + static_cast<std::int64_t>(*p);
            unsigned char *element = static_cast<unsigned char *>(map[index / kDequeBlockElements]) +
                                     (index % kDequeBlockElements) * 0x18;
            lift_fcall(0x3ac88cUL, *field<void *>(element, 0), false);
            *field<std::uint16_t>(element, 0x10) = 255;
            *field<std::uint64_t>(element, 0x8) = 0;
        }
        *field<std::int32_t *>(g, 0xcc8) = begin;
    }
    *field<std::int32_t>(self, kFontGroupOffset) = kFontGroupCount;
}

void g_font_manager_set_font_group(int group) {
    font_manager_set_font_group_body(font_manager_singleton(), group);
}

void g_font_manager_call_module_change() {
    font_manager_call_module_change_body(font_manager_singleton());
}

}  // namespace

static lift_fn_register lift_reg_g_font_manager_set_font_group(0x3b2dd0UL,
                                                               reinterpret_cast<void *>(&g_font_manager_set_font_group));
static lift_fn_register lift_reg_g_font_manager_call_module_change(
    0x3b3798UL, reinterpret_cast<void *>(&g_font_manager_call_module_change));
