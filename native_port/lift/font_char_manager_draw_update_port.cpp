#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of FontCharManager::drawUpdate (ELF 0x3cdd74). The manager holds a std::vector<CHAR_DATA*> at offsets 0 and 8.
// CHAR_DATA field offsets: 0x10 and 0x18 are cocos2d::Sprite*, 0x90 and 0x9c are u32, 0xb9 is a flag, 0xba is a countdown
// byte, and 0xbb is a hold flag. CHAR_DATA::releaseEdge (0x3cbd9c) and forceDeleteCocosNode<Sprite> (0x3cbf14) are
// reached through lift_fcall, so they are not ported yet.

namespace {

constexpr unsigned long kCharDataReleaseEdge = 0x3cbd9c;
constexpr unsigned long kForceDeleteSprite = 0x3cbf14;

constexpr std::size_t kSpriteAt18 = 0x18;
constexpr std::size_t kSpriteAt10 = 0x10;
constexpr std::size_t kU32At90 = 0x90;
constexpr std::size_t kU32At9c = 0x9c;
constexpr std::size_t kFlagB9 = 0xb9;
constexpr std::size_t kCountdownBa = 0xba;
constexpr std::size_t kHoldBb = 0xbb;
constexpr unsigned char kCountdownReset = 0x1e;
constexpr unsigned char kCountdownRelease = 0xf;

unsigned char **vec_begin(unsigned char *self) { return *reinterpret_cast<unsigned char ***>(self); }
unsigned char **vec_end(unsigned char *self) { return *reinterpret_cast<unsigned char ***>(self + 8); }
void set_vec_end(unsigned char *self, unsigned char **end) { *reinterpret_cast<unsigned char ***>(self + 8) = end; }

void clear_sprite_at(unsigned char *charData, std::size_t spriteOff) {
    unsigned char **slot = reinterpret_cast<unsigned char **>(charData + spriteOff);
    if (*slot != nullptr) {
        lift_fcall(kForceDeleteSprite, slot);
        *reinterpret_cast<std::uint32_t *>(charData + kU32At90) = 0;
        *reinterpret_cast<std::uint32_t *>(charData + kU32At9c) = 0;
        charData[kFlagB9] = 0;
    }
}

void release_char_data_edge(unsigned char *charData) {
    lift_fcall(kCharDataReleaseEdge, charData);
    clear_sprite_at(charData, kSpriteAt18);
}

}  // namespace

static void font_char_manager_draw_update(void *selfPtr) {
    unsigned char *self = static_cast<unsigned char *>(selfPtr);
    std::size_t count = static_cast<std::size_t>(vec_end(self) - vec_begin(self));
    for (std::size_t i = count; i-- > 0;) {
        unsigned char *charData = vec_begin(self)[i];
        if (charData[kHoldBb] != 0) {
            charData[kCountdownBa] = kCountdownReset;
            continue;
        }

        if (charData[kCountdownBa] != 0) {
            unsigned char remaining = static_cast<unsigned char>(charData[kCountdownBa] - 1);
            charData[kCountdownBa] = remaining;
            if (remaining == kCountdownRelease) {
                release_char_data_edge(charData);
                remaining = charData[kCountdownBa];
            }
            if (remaining != 0) {
                continue;
            }
        }

        charData = vec_begin(self)[i];
        if (charData != nullptr) {
            release_char_data_edge(charData);
            unsigned char **spriteAt10 = reinterpret_cast<unsigned char **>(charData + kSpriteAt10);
            if (*spriteAt10 != nullptr) {
                lift_fcall(kForceDeleteSprite, spriteAt10);
            }
            lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), charData);
        }

        vec_begin(self)[i] = nullptr;
        unsigned char **dest = vec_begin(self) + i;
        unsigned char **end = vec_end(self);
        std::size_t tail = static_cast<std::size_t>(end - (dest + 1));
        if (tail != 0) {
            std::memmove(dest, dest + 1, tail * sizeof(unsigned char *));
        }
        set_vec_end(self, end - 1);
    }
}

static lift_fn_register lift_reg_font_char_manager_draw_update(0x3cdd74UL,
                                                               reinterpret_cast<void *>(&font_char_manager_draw_update));
