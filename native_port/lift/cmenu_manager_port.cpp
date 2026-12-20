#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

void valkyrie_sound_next_follows_bgm(int size);

// Hand ports of CMenuManager::Update(int) (ELF 0x327354) and CMenuManager::Draw() (ELF 0x327798), from the
// disassembly. They replace the TEMP no-op stubs that kept every menu (the title menu included) from advancing or
// drawing. The generated Update body (generated/0x427354.c) does not compile and calls the first child's update
// without its receiver.
//
// CMenuManager layout used here:
//   +0x00 .. +0x18  four child menus (vtable +0x08 deleting dtor, +0x18 update, +0x20 draw); a child is finished
//                   when its fade (+0x50, float) has reached 1.0 and its state (+0x5c) is past 2
//   +0x24 int update count, +0x28 int accumulated frame delta, +0x34 u8 title-menu mode (Draw only draws then)
//   +0x38 int[7]    pending sound requests, serviced once and cleared
namespace {

constexpr unsigned long kSoundGetInstance = 0x2e09e4UL;
constexpr unsigned long kSetReservationSoundData = 0x300dc0UL;  // (int slot, std::string file, int volume, int length)

template <typename T>
T &at(unsigned char *p, unsigned long off) {
    return *reinterpret_cast<T *>(p + off);
}

void vcall(unsigned char *obj, unsigned long slot) {
    lift_icall(reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + slot), obj);
}

struct SoundRequest {
    int slot;
    const char *file;
    int length;
};

// Indexed by the request flag at +0x38 + 4 * i. Volume is 0x7f40 for all of them.
constexpr SoundRequest kSoundRequests[7] = {
    {3, "winData/SE003_hca.hca", 0x14a1},  {3, "winData/SE004_hca.hca", 0x209},
    {3, "winData/SE001_hca.hca", 0x2b3},   {3, "winData/SE007_hca.hca", 0x1f96},
    {3, "winData/SE007_hca.hca", 0x1f96},  {3, "winData/SE005_hca.hca", 0x407},
    {4, "winData/gamestart_hca.hca", 0x11570},
};

void cmenu_manager_update(unsigned char *self, int frames) {
    for (unsigned long off = 0; off <= 0x18; off += 8) {
        unsigned char *child = at<unsigned char *>(self, off);
        if (child == nullptr) continue;
        vcall(child, 0x18);
        child = at<unsigned char *>(self, off);
        if (at<float>(child, 0x50) >= 1.0f && at<int>(child, 0x5c) > 2) {
            vcall(child, 0x08);
            at<unsigned char *>(self, off) = nullptr;
        }
    }
    at<int>(self, 0x24) += 1;
    at<int>(self, 0x28) += frames;

    for (int i = 0; i < 7; ++i) {
        int &pending = at<int>(self, 0x38 + 4 * i);
        if (pending == 0) continue;
        const SoundRequest &req = kSoundRequests[i];
        void *sound = reinterpret_cast<void *>(lift_fcall(kSoundGetInstance));
        lift_string file;
        lift_string_lift_string(&file, req.file);
        // The New Game jingle (slot 4) is heard as music: played at the BGM volume setting, not SE.
        if (req.slot == 4) valkyrie_sound_next_follows_bgm(req.length);
        lift_fcall(kSetReservationSoundData, sound, req.slot, &file, 0x7f40, req.length);
        if ((reinterpret_cast<unsigned char *>(&file)[0] & 1) != 0) {
            lift_delete(*reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&file) + 0x10));
        }
        pending = 0;
    }
}

void cmenu_manager_draw(unsigned char *self) {
    if (self[0x34] == 0) return;
    for (unsigned long off = 0; off <= 0x18; off += 8) {
        if (unsigned char *child = at<unsigned char *>(self, off)) vcall(child, 0x20);
    }
}

}  // namespace

static lift_fn_register lift_reg_cmenu_manager_update(0x327354UL, reinterpret_cast<void *>(&cmenu_manager_update));
static lift_fn_register lift_reg_cmenu_manager_draw(0x327798UL, reinterpret_cast<void *>(&cmenu_manager_draw));
