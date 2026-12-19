#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/font_manager_singleton.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Lib_SceneManager::createScene() (ELF 0x2df7f0) and Lib_SceneManager::init() (ELF 0x2df8e0).
// createScene builds a Scene, then a 0x310-byte Layer subclass, and adds the Layer to the Scene through
// Node::addChild (vtable+0x1f8) after it is autoreleased. init follows the decompile in order through
// Lib_GameManager::create and setGameViewMode.
// Divergences (stubbed, not yet ported; the title is not complete):
//   - Lib_GameControllerInput registration (the host maps gamepads to keyboard events instead).
//   - Debugs (debug overlay, depends on Lib_TouchButton), SS5Manager, BackKeyAnimManager.
//   - DownloadScene is added to the TaskManager at +0x2e8 (task_manager_add_scene_port.cpp); its update is not run yet.
//   - FontManager ctor and init are called (font_manager_port.cpp). FontCharResource::create is stubbed (font
//     textures are not loaded). DrawNode is created and added to the layer (draw_node_port.cpp).
//   - VirtualPad init is not yet ported and is needed for the title's visible content.
//   - __cxa_guard/__cxa_atexit registrations for the singletons above are skipped. The FontManager ctor guard is
//     font_manager_singleton() (font_manager_singleton.h), shared with the GFontManager wrappers.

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

// Follows Lib_SceneManager::init (0x3df8e0.c) from the FontManager ctor through FontManager::init.
void font_manager_step() {
    void *fontManager = font_manager_singleton();
    void **gameLayers = reinterpret_cast<void **>(lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
    void *layer = gameLayers[0];
    *field<void *>(fontManager, 0x12c0) = layer;
    void *drawNode = reinterpret_cast<void *>(lift_fcall(0x6ed1a4UL, 2));
    *field<void *>(fontManager, 0xc88) = drawNode;
    lift_icall(vtable_slot(layer, 0x200), layer, drawNode, 0x100);
    lift_fcall(0x3cf7ccUL, fontManager);
}

// Follows Lib_SceneManager::init (0x3df8e0.c) after FontManager::init: WindowManager and SpriteNumberManager take
// the game layer. The SpriteNumberManager singleton is created on first use with the 0x30-byte size from the decompile.
void window_and_sprite_number_step() {
    void **gameLayers = reinterpret_cast<void **>(lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
    void *layer = gameLayers[0];
    void *windowManager = reinterpret_cast<void *>(lift_fcall(0x3af550UL));
    lift_fcall(0x3af95cUL, windowManager, layer);
    // The GOT slot holds the address of the singleton pointer (the same holder Lib_SceneManager::update reads).
    void **holder = reinterpret_cast<void **>(lift_load(&PTR_singleton_00bc3a60, 0, 8));
    void *spriteNumberManager = *holder;
    if (spriteNumberManager == nullptr) {
        spriteNumberManager = std::calloc(1, 0x30);
        lift_fcall(0x3b0c20UL, spriteNumberManager);
        *holder = spriteNumberManager;
    }
    lift_fcall(0x3b0d60UL, spriteNumberManager, layer);
}

// Follows Lib_SceneManager::init after Lib_GameManager::create: the function-local Lib_MultiInput singleton
// (guard GOT 0xac38c0, object GOT 0xac2628) is constructed on first use, then initMultiTouch registers its touch and
// keyboard listeners on the scene layer. The __cxa_atexit destructor registration is skipped.
void multi_input_step(void *self) {
    auto *guard = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(0xac38c0), 0, 8));
    void *multiInput = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac2628), 0, 8));
    if ((guard[0] & 1) == 0) {
        lift_fcall(0x2e1400UL, multiInput);  // Lib_MultiInput::Lib_MultiInput()
        guard[0] = 1;
    }
    lift_fcall(0x30254cUL, multiInput, self);  // Lib_MultiInput::initMultiTouch(Node*)
}

void download_scene_step(void *self) {
    void *taskManager = reinterpret_cast<unsigned char *>(self) + 0x2e8;
    *field<std::uint64_t>(self, 0x2e8) = reinterpret_cast<std::uint64_t>(taskManager);
    void *downloadScene = lift_new(0x88);
    lift_fcall(0x31f200UL, downloadScene);
    lift_fcall(0x2dfd58UL, taskManager, 0, downloadScene);
}

long lib_scene_manager_init(void *self) {
    if ((lift_fcall(0x6facc4UL, self) & 1) == 0) {
        return 0;
    }
    void *display = reinterpret_cast<void *>(lift_load(&PTR_singleton_00bc03a0, 0, 8));
    lift_fcall(0x300fe4UL, display, 1);
    void *anchor = reinterpret_cast<void *>(lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8));
    lift_icall(vtable_slot(self, 0x138), self, anchor);
    lift_fcall(0x701634UL, self);
    lift_fcall(0x2df304UL, self);
    multi_input_step(self);
    font_manager_step();
    window_and_sprite_number_step();
    download_scene_step(self);
    return 1;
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

    if (lib_scene_manager_init(layer) != 0) {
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
static lift_fn_register lift_reg_lib_scene_manager_init(0x2df8e0UL, reinterpret_cast<void *>(&lib_scene_manager_init));

}  // namespace
