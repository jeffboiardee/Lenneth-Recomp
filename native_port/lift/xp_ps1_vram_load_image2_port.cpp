#include <cstdint>
#include <cstring>
#include <cstdio>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of XpPs1VRam::loadImage2(PS1_RECT *, uint *) (vaddr 0x3f65dc). The generated body builds the
// clipped rectangle with Ghidra's undefined6/CONCAT26 sub-register pieces, which do not compile.
//
// It copies a w x h block of 16-bit pixels from `src` into the 1024 x 512 PS1 VRAM (gTPage, 0x400
// pixels per row), clipped to VRAM, then clears the TPage/CLUT cache for the clipped rectangle.
// Original clipping behaviour is kept, including that a negative y moves y to 0 but leaves h unchanged
// in the rectangle handed to the cache clear (only the cache range is affected, not the copy).

struct PS1_RECT {
    std::int16_t x, y, w, h;
};

undefined8 XpPs1VRam_loadImage2(PS1_RECT *rect, uint *src_pixels) {
    unsigned char *vram = reinterpret_cast<unsigned char *>(lift_load(&PTR_gTPage_00bbfda0, 0, 8));

    PS1_RECT clipped = *rect;  // local_70
    int x = rect->x;
    int y = rect->y;
    const int w = rect->w;
    const int h = rect->h;
    if (x > 0x3ff || y > 0x1ff) {
        return 0;
    }
    const int x_end = w + x;
    int y_end = h + y;
    if ((x_end | y_end) < 0) {
        return 0;
    }

    auto *src = reinterpret_cast<std::int16_t *>(src_pixels);
    int row = y;
    if (y < 0) {  // skip the rows above VRAM
        src += static_cast<long>(-(w * y));
        row = 0;
        clipped.y = 0;
    }
    if (y_end > 0x200) {
        y_end = 0x200;
        clipped.h = static_cast<std::int16_t>(0x200 - row);
    }

    int skip_left = 0;
    int trim_right = 0;
    int dst_x = x;
    if (x < 0) {
        skip_left = -x;
        dst_x = 0;
        clipped.x = 0;
        x = 0;
    }
    if (x_end > 0x400) {
        trim_right = x_end - 0x400;
        clipped.w = static_cast<std::int16_t>(0x400 - x);
    }

    if (row < y_end) {
        const int count = w - skip_left - trim_right;
        int dst = dst_x + row * 0x400;
        const std::int16_t *line = src + skip_left;
        for (; row < y_end; ++row) {
            if (count > 0) {
                std::memmove(vram + static_cast<long>(dst) * 2, line, static_cast<std::size_t>(count) * 2);
            }
            dst += 0x400;
            line += w;
        }
    }
    xpLibgpu_TPageClutCacheClear(reinterpret_cast<::PS1_RECT *>(&clipped));
    return 0;
}

static lift_fn_register lift_reg_XpPs1VRam_loadImage2(
    0x3f65dcUL, reinterpret_cast<void *>(static_cast<undefined8 (*)(::PS1_RECT *, uint *)>(&XpPs1VRam_loadImage2)));

// Writes the 1024 x 512 PS1 VRAM as a PPM, each 16-bit word shown as a 15-bit colour (texture pages that hold
// 4- or 8-bit indices show up as noise-like stripes; CLUT rows and 15-bit images look normal). Debug aid for
// VALKYRIE_DUMP_VRAM (src/game_main.cpp).
extern "C" void valkyrie_dump_vram(const char *path) {
    const auto *vram = reinterpret_cast<const std::uint16_t *>(lift_load(&PTR_gTPage_00bbfda0, 0, 8));
    if (vram == nullptr) return;
    if (FILE *f = std::fopen(path, "wb")) {
        std::fprintf(f, "P6\n1024 512\n255\n");
        for (int i = 0; i < 1024 * 512; ++i) {
            const std::uint16_t p = vram[i];
            const unsigned char rgb[3] = {static_cast<unsigned char>((p & 31) << 3), static_cast<unsigned char>(((p >> 5) & 31) << 3),
                                          static_cast<unsigned char>(((p >> 10) & 31) << 3)};
            std::fwrite(rgb, 1, 3, f);
        }
        std::fclose(f);
    }
}
