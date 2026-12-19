#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"

// Replays the ccTypes.cpp static initializer (ELF 0x2de164), which the host never runs. It fills the .bss colour
// constants (Color3B/Color4B/Color4F WHITE..GRAY) through GOT slots; the data image otherwise leaves them zero, so
// every Node is constructed with a black _displayedColor and premultiplied sprites render black.
//
// Target vaddrs are the ELF symbols (analysis/elf_symbols.txt). Values follow the initializer: Color3B/Color4B are
// immediates, Color4F copies 16-byte .rodata literals already present in the image, and Color4F::WHITE is fmov 1.0.
// STD_STRING_EMPTY (same initializer) is left alone: an all-zero libc++ string is already a valid empty string.

namespace {

struct ColorBytes {
    unsigned long vaddr;
    unsigned char bytes[4];
    std::size_t size;
};

constexpr ColorBytes kColorBytes[] = {
    // Color3B
    {0xc89d50, {0xff, 0xff, 0xff}, 3},  // WHITE
    {0xc89d53, {0xff, 0xff, 0x00}, 3},  // YELLOW
    {0xc89d56, {0x00, 0xff, 0x00}, 3},  // GREEN
    {0xc89d59, {0x00, 0x00, 0xff}, 3},  // BLUE
    {0xc89d5c, {0xff, 0x00, 0x00}, 3},  // RED
    {0xc89d5f, {0xff, 0x00, 0xff}, 3},  // MAGENTA
    {0xc89d62, {0x00, 0x00, 0x00}, 3},  // BLACK
    {0xc89d65, {0xff, 0x7f, 0x00}, 3},  // ORANGE
    {0xc89d68, {0xa6, 0xa6, 0xa6}, 3},  // GRAY
    // Color4B
    {0xc89d6b, {0xff, 0xff, 0xff, 0xff}, 4},  // WHITE
    {0xc89d6f, {0xff, 0xff, 0x00, 0xff}, 4},  // YELLOW
    {0xc89d73, {0x00, 0xff, 0x00, 0xff}, 4},  // GREEN
    {0xc89d77, {0x00, 0x00, 0xff, 0xff}, 4},  // BLUE
    {0xc89d7b, {0xff, 0x00, 0x00, 0xff}, 4},  // RED
    {0xc89d7f, {0xff, 0x00, 0xff, 0xff}, 4},  // MAGENTA
    {0xc89d83, {0x00, 0x00, 0x00, 0xff}, 4},  // BLACK
    {0xc89d87, {0xff, 0x7f, 0x00, 0xff}, 4},  // ORANGE
    {0xc89d8b, {0xa6, 0xa6, 0xa6, 0xff}, 4},  // GRAY
};

struct ColorFloatsFromRodata {
    unsigned long vaddr;
    unsigned long source;
};

constexpr ColorFloatsFromRodata kColor4F[] = {
    {0xc89da0, 0x944fa0},  // YELLOW
    {0xc89db0, 0x944fb0},  // GREEN
    {0xc89dc0, 0x8e8b80},  // BLUE
    {0xc89dd0, 0x9301f0},  // RED
    {0xc89de0, 0x944fc0},  // MAGENTA
    {0xc89df0, 0x8c7340},  // BLACK
    {0xc89e00, 0x944fd0},  // ORANGE
    {0xc89e10, 0x944fe0},  // GRAY
};

constexpr unsigned long kColor4FWhite = 0xc89d90;

}  // namespace

void lift_fixup_static_colors() {
    for (const ColorBytes &c : kColorBytes) {
        std::memcpy(&LIFT_DATA_AT(c.vaddr), c.bytes, c.size);
    }
    const float one[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    std::memcpy(&LIFT_DATA_AT(kColor4FWhite), one, sizeof one);
    for (const ColorFloatsFromRodata &c : kColor4F) {
        std::memcpy(&LIFT_DATA_AT(c.vaddr), &LIFT_DATA_AT(c.source), 16);
    }
}
