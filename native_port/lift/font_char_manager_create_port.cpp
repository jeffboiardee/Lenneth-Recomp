#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of FontCharManager::createFontChar (ELF 0x3cdb10). The manager holds a std::vector<CHAR_DATA*> at
// offsets 0, 8 and 0x10, with the shadow and edge scales at 0x18 and 0x1c. The argument order follows the AAPCS64
// layout from the disassembly, because the Ghidra signature is unreliable for this function. Stack arguments are
// the shadow enable, shadow colour, edge enable, edge colour, anchor and visible flag, in that order.

namespace {

constexpr unsigned long kCharDataInit = 0x3cbfc0UL;
constexpr unsigned long kCharDataSetEdge = 0x3ccfc4UL;
constexpr unsigned long kCharDataSetShadow = 0x3ccd40UL;
constexpr unsigned long kCharDataSetOpacity = 0x3ccb3cUL;
constexpr unsigned long kCharDataSetAnchor = 0x3cd614UL;
constexpr unsigned long kCharDataSetVisible = 0x3cc6b8UL;

constexpr std::size_t kCharDataSize = 0xc0;
constexpr std::size_t kMainSpriteOff = 0x10;
constexpr std::size_t kScaleFloatOff = 0x70;
constexpr std::size_t kColourOff = 0x98;
constexpr std::size_t kSetColor3BSlot = 0x4b0;
constexpr std::size_t kManagerShadowScaleOff = 0x18;
constexpr std::size_t kManagerEdgeScaleOff = 0x1c;
constexpr std::size_t kManagerVecEndOff = 0x8;
constexpr std::size_t kHoldBb = 0xbb;
constexpr std::uint32_t kOpaqueAlpha = 0xff000000u;

void *vslot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + off);
}

float load_float(const unsigned char *base, std::size_t off) {
    float value;
    std::memcpy(&value, base + off, sizeof value);
    return value;
}

std::uint32_t load_u32(const unsigned char *base, std::size_t off) {
    std::uint32_t value;
    std::memcpy(&value, base + off, sizeof value);
    return value;
}

void store_u32(unsigned char *base, std::size_t off, std::uint32_t value) {
    std::memcpy(base + off, &value, sizeof value);
}

std::uint32_t float_bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

std::uint64_t create_font_char(void *selfPtr, void *charDataPtr, std::uint32_t code, std::uint32_t fontType,
                               void *node, int order, float s0, float s1, int opacity, std::uint32_t colour,
                               bool shadowEnable, std::uint32_t shadowColour, bool edgeEnable,
                               std::uint32_t edgeColour, const void *anchor, bool visible) {
    unsigned char *manager = static_cast<unsigned char *>(selfPtr);
    unsigned char *charData = static_cast<unsigned char *>(charDataPtr);
    if (code == 0 || node == nullptr) {
        return 0;
    }

    if (charData == nullptr) {
        charData = static_cast<unsigned char *>(::operator new(kCharDataSize));
        std::memset(charData, 0, kCharDataSize);
        lift_vector_push_back<unsigned char *>(manager, &charData);
    }

    LIFT_DATA_PTR_BYTE(0xac31c8) = 1;
    const bool initOk = (lift_fcall(kCharDataInit, charData, code, node, order, fontType) & 1) != 0;
    if (!initOk) {
        LIFT_DATA_PTR_BYTE(0xac31c8) = 0;
        return 0;
    }

    store_u32(charData, kScaleFloatOff, float_bits(s0));
    store_u32(charData, kScaleFloatOff + 4, float_bits(s1));

    const float edgeWidth = load_float(manager, kManagerEdgeScaleOff) * static_cast<float>(edgeEnable);
    lift_fcall(kCharDataSetEdge, charData, edgeWidth, edgeColour, true);

    const float shadowWidth = load_float(manager, kManagerShadowScaleOff) * static_cast<float>(shadowEnable);
    lift_fcall(kCharDataSetShadow, charData, shadowWidth, shadowColour & 0xffffffu,
               static_cast<int>(shadowColour >> 24), true);

    const std::uint32_t target = colour | kOpaqueAlpha;
    if (load_u32(charData, kColourOff) != target || LIFT_DATA_PTR_BYTE(0xac31c8) != 0) {
        void *sprite = *reinterpret_cast<void **>(charData + kMainSpriteOff);
        if (sprite != nullptr) {
            unsigned char rgb[4] = {static_cast<unsigned char>(colour >> 16), static_cast<unsigned char>(colour >> 8),
                                    static_cast<unsigned char>(colour), 0};
            lift_icall(vslot(sprite, kSetColor3BSlot), sprite, rgb);
        }
        store_u32(charData, kColourOff, target);
    }

    lift_fcall(kCharDataSetOpacity, charData, opacity);
    lift_fcall(kCharDataSetAnchor, charData, anchor);
    lift_fcall(kCharDataSetVisible, charData, static_cast<int>(visible));
    LIFT_DATA_PTR_BYTE(0xac31c8) = 0;
    return reinterpret_cast<std::uint64_t>(charData);
}

std::uint64_t delete_data(void *selfPtr, void *charDataPtr) {
    unsigned char *manager = static_cast<unsigned char *>(selfPtr);
    unsigned char **begin = *reinterpret_cast<unsigned char ***>(manager);
    unsigned char **end = *reinterpret_cast<unsigned char ***>(manager + kManagerVecEndOff);
    unsigned char **found = begin;
    while (found != end && *found != charDataPtr) {
        ++found;
    }
    if (found == end || charDataPtr == nullptr) {
        return 0;
    }
    unsigned char *charData = static_cast<unsigned char *>(charDataPtr);
    lift_fcall(kCharDataSetVisible, charData, 0);
    charData[kHoldBb] = 0;
    return 0;
}

}  // namespace

static lift_fn_register lift_reg_font_char_manager_create_font_char(0x3cdb10UL, reinterpret_cast<void *>(&create_font_char));
static lift_fn_register lift_reg_font_char_manager_delete_data(0x3cdd20UL, reinterpret_cast<void *>(&delete_data));
