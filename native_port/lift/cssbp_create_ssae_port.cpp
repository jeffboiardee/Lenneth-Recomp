#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of CSprSSBP::CreateSSAE (ELF 0x2e5280). Offsets are byte offsets from the decompile
// (analysis/vpad_init_decomp/0x3e5280.c). Each StInfoSSAE entry is 0x3138 bytes.
//
// Getting the camp path goes through Lib_FileManager::getOSConvertPath (ELF 0x2f5d24), which copies its input
// string unchanged. Both camp branches therefore pass the camp name itself to LoadFromFile, so the port uses the
// camp name directly and does not register 0x2f5d24.

#define PTR_s_game_layer_00bc4868 LIFT_DATA_AT(0xac4868)

namespace {

constexpr std::size_t kStInfoSSAESize = 0x3138;
constexpr std::size_t kSSAEEntryCount = 0x94;
constexpr std::size_t kCampNameOffset = 0x11;
constexpr std::size_t kSSAENameSize = 0x20;
constexpr std::size_t kLiftSpriteStudioSize = 0x50;

template <typename T>
void put(void *base, std::size_t off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

template <typename T>
T get(const void *base, std::size_t off) {
    T value;
    std::memcpy(&value, static_cast<const unsigned char *>(base) + off, sizeof value);
    return value;
}

void *nothrow_tag() {
    return reinterpret_cast<void *>(lift_load(&PTR_nothrow_00bc58f0, 0, 8));
}

// Loads the camp name into a libc++ string blob and passes it to Lib_SpriteStudio::LoadFromFile.
void load_camp_from_file(void *sprite, void *node, const char *camp) {
    lift_string path;
    std::memset(path.lift_bytes, 0, sizeof path.lift_bytes);
    lift_string_assign(&path, camp, std::strlen(camp));
    lift_fcall(0x2e9c20UL, sprite, node, &path, 0);
    if (path.lift_bytes[0] & 1) {
        void *data = nullptr;
        std::memcpy(&data, path.lift_bytes + 16, sizeof data);
        std::free(data);
    }
}

// CSprSSBP::CreateSSAE (ELF 0x2e5280). Claims the first free StInfoSSAE entry and returns it, or null if none is free.
void *cssbp_create_ssae(void *self, const char *name, int param2, void *param3) {
    auto *cs = static_cast<unsigned char *>(self);
    if (name == nullptr) {
        cs[0x91] = 1;
    } else if (cs[0x91] == 0) {
        return nullptr;
    }

    auto *entries = static_cast<unsigned char *>(get<void *>(cs, 0));
    for (std::size_t k = 0; k != kSSAEEntryCount; ++k) {
        unsigned char *entry = entries + k * kStInfoSSAESize;
        if (entry[4] != 0) {
            continue;
        }

        lift_fcall(0x2e54e0UL, entry);
        // Default parent: Lib_GameManager::s_game_layer[0] (the slot holds the array's address).
        void *node = *reinterpret_cast<void **>(lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
        if (param3 != nullptr) {
            node = param3;
        }

        if (name != nullptr) {
            std::snprintf(reinterpret_cast<char *>(entry + 0xa4), kSSAENameSize, "%s", name);
            void *sprite = operator_new__(kLiftSpriteStudioSize, reinterpret_cast<nothrow_t *>(nothrow_tag()));
            lift_fcall(0x2e9ba8UL, sprite, -1);
            put<void *>(entry, 0x30, sprite);

            load_camp_from_file(sprite, node, reinterpret_cast<const char *>(cs + kCampNameOffset));

            // The TEMP Lib_SpriteStudio ctor stub zeroes the object, so this reference is null until the ss:: runtime
            // is ported. Skip the retain in that case.
            auto *ref = get<Ref *>(sprite, 0x48);
            if (ref != nullptr) {
                cocos2d_Ref_retain(ref);
            }
        }

        put<std::uint8_t>(entry, 0xa0, 0);
        put<void *>(entry, 0x30e0, node);
        put<std::uint8_t>(entry, 4, 1);
        put<std::uint64_t>(entry, 0x94, 1);
        put<float>(entry, 0x44, static_cast<float>(param2));
        put<std::int32_t>(entry, 0x38, -1);
        put<std::int32_t>(cs, 8, get<std::int32_t>(cs, 8) + 1);
        return entry;
    }
    return nullptr;
}

lift_fn_register lift_reg_cssbp_create_ssae(0x2e5280UL, reinterpret_cast<void *>(&cssbp_create_ssae));

}  // namespace
