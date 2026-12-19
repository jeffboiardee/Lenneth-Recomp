#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/font_manager_singleton.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/virtual_pad_construct.h"

// Hand port of Lib_SceneManager::createScene() (ELF 0x2df7f0). createScene builds a Scene, then a 0x310-byte Layer
// subclass, and adds the Layer to the Scene through Node::addChild (vtable+0x1f8) after it is autoreleased.
// Lib_SceneManager::init (ELF 0x2df8e0) is translated from the disassembly (generated/0x3df8e0.c) and runs every
// startup step of the original in order: Lib_MultiInput, Debugs, FontManager, WindowManager, SpriteNumberManager,
// Lib_GameControllerInput, SS5Manager's effect buffer, VirtualPad::init, DownloadScene and BackKeyAnimManager.

#define PTR_vtable_00bc0b40 LIFT_DATA_AT(0xac0b40)
#define PTR_singleton_00bc03a0 LIFT_DATA_AT(0xac03a0)
#define PTR_ANCHOR_BOTTOM_LEFT_00bc0660 LIFT_DATA_AT(0xac0660)
#define PTR_singleton_00bc1d30 LIFT_DATA_AT(0xac1d30)
#define PTR_s_game_layer_00bc4868 LIFT_DATA_AT(0xac4868)
#define PTR_singleton_00bc3a60 LIFT_DATA_AT(0xac3a60)

namespace {

constexpr unsigned long kLayerSize = 0x310;
constexpr unsigned long kNodeAddChildSlot = 0x1f8;
constexpr unsigned long kObjectDeleteSlot = 0x8;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(obj, 0) + off);
}

void *lib_scene_manager_create_scene() {
    void *scene = reinterpret_cast<void *>(lift_fcall(0x7132b8UL));
    void *layer = operator_new__(kLayerSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    if (layer == nullptr) {
        return scene;
    }
    std::memset(layer, 0, kLayerSize);
    lift_fcall(0x6fabf8UL, layer);
    *field<std::uint64_t>(layer, 0) = vtable_value(&PTR_vtable_00bc0b40);
    *field<std::uint64_t>(layer, 0x2e8) = 0;
    *field<std::uint64_t>(layer, 0x2f0) = 0;
    *field<std::uint64_t>(layer, 0x2f8) = 0;
    *field<std::uint64_t>(layer, 0x300) = 0;
    *field<std::uint32_t>(layer, 0x308) = 0;

    // The VirtualPad singleton is a static object the loader constructs before JNI_OnLoad. Construct it before
    // Lib_SceneManager::init runs VirtualPad::init; constructing it lazily later would wipe what init set up.
    construct_virtual_pad_once(reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(0xac21c0), 0, 8)));
    if ((lift_fcall(0x2df8e0UL, layer) & 1) != 0) {  // Lib_SceneManager::init, generated/0x3df8e0.c
        lift_fcall(0x74f498UL, layer);
        std::uint64_t sceneVptr = *field<std::uint64_t>(scene, 0);
        lift_icall(reinterpret_cast<void *>(sceneVptr + kNodeAddChildSlot), scene, layer);
    } else {
        std::uint64_t vptr = *field<std::uint64_t>(layer, 0);
        lift_icall(reinterpret_cast<void *>(vptr + kObjectDeleteSlot), layer);
    }
    return scene;
}

static lift_fn_register lift_reg_lib_scene_manager_create_scene(0x2df7f0UL,
                                                                reinterpret_cast<void *>(&lib_scene_manager_create_scene));

}  // namespace
