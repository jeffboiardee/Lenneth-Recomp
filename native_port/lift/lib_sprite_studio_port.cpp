#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of fine_lib::Lib_SpriteStudio (decompiles analysis/ss_decomp/0x3e9ba8.c, 0x3e9c20.c, 0x3e5f6c.c):
//   Lib_SpriteStudio(int z)                                  ELF 0x2e9ba8
//   LoadFromFile(Node *parent, std::string const &path, int z)  ELF 0x2e9c20
//   setAnimation(std::string const &ssae, std::string const &anime, bool play, bool loop, int startFrame, float)
//                                                             ELF 0x2e5f6c
// Ghidra drops `this` and shifts the arguments of setAnimation (the disassembly fixes the order: x3 play, x4 loop,
// x5 startFrame) and loses the sret std::string temporaries, so the bodies are written out here.
//
// Layout (0x50): +0x10/+0x18 two 8-byte words from rodata 0x8c7730/0x8c7738, +0x20 float z, +0x24 1.0f, +0x28 0,
// +0x2c Color4F (zeroed), +0x40 ss::ResourceManager*, +0x48 ss::Player*. The Player's +0x4d4 int is the ctor's z.

std::string lift_string_to_std(const void *blob);

namespace {

constexpr unsigned long kResourceManagerGetInstance = 0x303798UL;
constexpr unsigned long kPlayerCreate = 0x305950UL;
constexpr unsigned long kPlayerSetData = 0x305f1cUL;
constexpr unsigned long kPlayerPlayName = 0x306148UL;  // play(std::string const&, int loop, int startFrame)
constexpr unsigned long kPlayerStop = 0x308918UL;
constexpr unsigned long kPlayerSetPartVisible = 0x309664UL;  // setPartVisible(std::string const&, bool)
constexpr unsigned long kResourceManagerAddDataFile = 0x3043fcUL;  // addData(ssbp path, image base dir)
constexpr unsigned long kNodeSetPositionSlot = 0xb8;
constexpr unsigned long kNodeAddChildSlot = 0x200;
constexpr unsigned long kNodeRemoveFromParentAndCleanupSlot = 0x268;

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

void *vslot(void *obj, unsigned long off) {
    return *reinterpret_cast<unsigned char **>(obj) + off;
}

lift_string to_blob(const std::string &s) {
    lift_string blob;
    std::memset(blob.lift_bytes, 0, sizeof blob.lift_bytes);
    lift_string_assign(&blob, s.data(), s.size());
    return blob;
}

void free_blob(lift_string &blob) {
    if (blob.lift_bytes[0] & 1) {
        void *heap = nullptr;
        std::memcpy(&heap, blob.lift_bytes + 16, sizeof heap);
        ::operator delete(heap);
    }
}

void lib_sprite_studio_ctor(void *self, int z) {
    std::memset(self, 0, 0x50);
    put<std::uint64_t>(self, 0x10, lift_load(&LIFT_DATA_AT(0x8c7730), 0, 8));
    put<std::uint64_t>(self, 0x18, lift_load(&LIFT_DATA_AT(0x8c7738), 0, 8));
    put(self, 0x24, 1.0f);
    put<void *>(self, 0x40, reinterpret_cast<void *>(lift_fcall(kResourceManagerGetInstance)));
    void *player = reinterpret_cast<void *>(lift_fcall(kPlayerCreate, static_cast<void *>(nullptr)));
    put(self, 0x48, player);
    put(player, 0x4d4, z);
}

void *lib_sprite_studio_load_from_file(void *self, void *parent, const void *pathBlob, int z) {
    if (void *old = get<void *>(self, 0x48)) {
        lift_icall(vslot(old, kNodeRemoveFromParentAndCleanupSlot), old, 1);
        put<void *>(self, 0x48, nullptr);
    }
    const std::string path = lift_string_to_std(pathBlob);
    lift_string ssbp = to_blob(path + ".ssbp");
    lift_string emptyDir = to_blob(std::string());
    // Returns the data key through sret; the 24-byte result is dropped as in the original.
    reinterpret_cast<lift_string (*)(void *, const void *, const void *)>(lift_resolve(kResourceManagerAddDataFile))(
        get<void *>(self, 0x40), &ssbp, &emptyDir);
    free_blob(ssbp);
    free_blob(emptyDir);

    void *player = reinterpret_cast<void *>(lift_fcall(kPlayerCreate, static_cast<void *>(nullptr)));
    put(self, 0x48, player);
    // The data key is the path without its directory part.
    std::string key = path;
    if (std::size_t slash = key.rfind('/'); slash != std::string::npos) {
        key = key.substr(slash + 1);
    }
    lift_string keyBlob = to_blob(key);
    lift_fcall(kPlayerSetData, player, &keyBlob);
    free_blob(keyBlob);
    lift_icall(vslot(player, kNodeSetPositionSlot), player, 0.0f, 0.0f);
    put(self, 0x20, static_cast<float>(z));
    lift_icall(vslot(parent, kNodeAddChildSlot), parent, player, z);
    return self;
}

void *lib_sprite_studio_set_animation(void *self, const void *ssaeBlob, const void *animeBlob, bool play, bool loop,
                                      int startFrame, float) {
    lift_string name = to_blob(lift_string_to_std(ssaeBlob) + "/" + lift_string_to_std(animeBlob));
    void *player = get<void *>(self, 0x48);
    if (std::getenv("VALKYRIE_TRACE_SS")) {
        std::fprintf(stderr, "ss: setAnimation player=%p name=%s/%s play=%d loop=%d frame=%d\n", player,
                     lift_string_to_std(ssaeBlob).c_str(), lift_string_to_std(animeBlob).c_str(), play, loop, startFrame);
    }
    lift_fcall(kPlayerPlayName, player, &name, static_cast<int>(loop), startFrame);
    if (!play) {
        lift_fcall(kPlayerStop, player);
    }
    free_blob(name);
    // The title artwork (ttl_img) carries the CRIWARE middleware mark as its own part; it is hidden on the host,
    // which plays its audio and movies without CRIWARE.
    if (lift_string_to_std(ssaeBlob) == "ttl_img") {
        lift_string part = to_blob("ttl_icon_criware");
        lift_fcall(kPlayerSetPartVisible, player, &part, 0);
        free_blob(part);
    }
    return self;
}

lift_fn_register lift_reg_lib_sprite_studio_ctor(0x2e9ba8UL, reinterpret_cast<void *>(&lib_sprite_studio_ctor));
lift_fn_register lift_reg_lib_sprite_studio_load_from_file(0x2e9c20UL,
                                                           reinterpret_cast<void *>(&lib_sprite_studio_load_from_file));
lift_fn_register lift_reg_lib_sprite_studio_set_animation(0x2e5f6cUL,
                                                          reinterpret_cast<void *>(&lib_sprite_studio_set_animation));

}  // namespace
