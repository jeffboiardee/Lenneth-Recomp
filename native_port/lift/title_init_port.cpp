#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Lib_Display::setDisplaySize (ELF 0x300fe4), Lib_GameManager::create (ELF 0x2df304), and
// Lib_GameManager::setLayer (ELF 0x2df450). Director::getVisibleSize and getVisibleOrigin return a Size and a
// Vec2 by value, which the lifted call ABI does not carry, so the helpers here read the GLView fields that those
// functions use. The GLView virtual at Director+0xf0 is taken to be GLView::getVisibleSize (ELF 0x72d82c), the
// only GLView implementation in this build.

#define PTR_ZERO_00bc2620 LIFT_DATA_AT(0xac2620)
#define PTR_ZERO_00bc1870 LIFT_DATA_AT(0xac1870)
#define PTR_s_root_layer_00bc4328 LIFT_DATA_AT(0xac4328)
#define PTR_s_game_layer_00bc4868 LIFT_DATA_AT(0xac4868)
#define PTR_ANCHOR_BOTTOM_LEFT_00bc0660 LIFT_DATA_AT(0xac0660)

namespace {

constexpr unsigned long kDirectorGLView = 0xf0;
constexpr unsigned long kGLViewPolicy = 0x50;
constexpr unsigned long kGLViewRect = 0x14;
constexpr unsigned long kGLViewFrame = 0xc;
constexpr unsigned long kGLViewScale = 0x48;
constexpr unsigned long kVptrAddChild = 0x1f8;
constexpr unsigned long kVptrSetAnchor = 0x138;
constexpr int kGameLayerCount = 4;

struct Pair {
    float first;
    float second;
};

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

float float_at(const void *base, unsigned long off) {
    float value;
    std::memcpy(&value, static_cast<const unsigned char *>(base) + off, sizeof value);
    return value;
}

std::uint64_t vptr_of(void *obj) {
    return *field<std::uint64_t>(obj, 0);
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(vptr_of(obj) + off);
}

Pair load_pair(const void *src) {
    Pair value;
    std::memcpy(&value, src, sizeof value);
    return value;
}

const void *slot_target(const void *ptrSlot) {
    return reinterpret_cast<const void *>(lift_load(ptrSlot, 0, 8));
}

void store_pair(void *dst, Pair value) {
    std::memcpy(dst, &value, sizeof value);
}

Pair glview_visible_size(void *view) {
    if (*field<int>(view, kGLViewPolicy) == 1) {
        return {float_at(view, kGLViewFrame) / float_at(view, kGLViewScale),
                float_at(view, 0x10) / float_at(view, 0x4c)};
    }
    return load_pair(static_cast<unsigned char *>(view) + kGLViewRect);
}

Pair glview_visible_origin(void *view) {
    if (*field<int>(view, kGLViewPolicy) == 1) {
        float x = (float_at(view, kGLViewRect) - float_at(view, kGLViewFrame) / float_at(view, kGLViewScale)) * 0.5f;
        float y = (float_at(view, 0x18) - float_at(view, 0x10) / float_at(view, 0x4c)) * 0.5f;
        return {x, y};
    }
    return load_pair(slot_target(&PTR_ZERO_00bc1870));
}

Pair director_visible_size(void *director) {
    void *view = *field<void *>(director, kDirectorGLView);
    if (view == nullptr) {
        return load_pair(slot_target(&PTR_ZERO_00bc2620));
    }
    return glview_visible_size(view);
}

Pair director_visible_origin(void *director) {
    void *view = *field<void *>(director, kDirectorGLView);
    if (view == nullptr) {
        return load_pair(slot_target(&PTR_ZERO_00bc1870));
    }
    return glview_visible_origin(view);
}

void lib_display_set_display_size(void *self, int param) {
    void *director = reinterpret_cast<void *>(lift_fcall(0x73b614UL));
    Pair size = director_visible_size(director);
    if (param == 0) {
        store_pair(self, size);
        return;
    }
    store_pair(field<void>(self, 8), size);
    store_pair(field<void>(self, 0x10), director_visible_origin(director));
}

void **root_layer_storage() {
    return reinterpret_cast<void **>(lift_load(&PTR_s_root_layer_00bc4328, 0, 8));
}

void **game_layer_storage() {
    return reinterpret_cast<void **>(lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
}

void *anchor_bottom_left() {
    return reinterpret_cast<void *>(lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8));
}

void game_manager_create(void *layer) {
    void **rootStorage = root_layer_storage();
    void **gameLayers = game_layer_storage();
    *rootStorage = layer;
    for (int i = 0; i < kGameLayerCount; ++i) {
        void *child = reinterpret_cast<void *>(lift_fcall(0x6fad00UL));
        gameLayers[i] = child;
        void *root = *rootStorage;
        if (root != nullptr) {
            lift_icall(vtable_slot(root, kVptrAddChild), root, child);
        }
        lift_icall(vtable_slot(child, kVptrSetAnchor), child, anchor_bottom_left());
    }
    lift_fcall(0x2df480UL, 0);
}

void game_manager_set_layer(int index, void *layer) {
    void **gameLayers = game_layer_storage();
    void *root = *root_layer_storage();
    gameLayers[index] = layer;
    if (root != nullptr) {
        lift_icall(vtable_slot(root, kVptrAddChild), root, layer);
    }
}

}  // namespace

static lift_fn_register lift_reg_lib_display_set_display_size(0x300fe4UL, reinterpret_cast<void *>(&lib_display_set_display_size));
static lift_fn_register lift_reg_game_manager_create(0x2df304UL, reinterpret_cast<void *>(&game_manager_create));
static lift_fn_register lift_reg_game_manager_set_layer(0x2df450UL, reinterpret_cast<void *>(&game_manager_set_layer));
