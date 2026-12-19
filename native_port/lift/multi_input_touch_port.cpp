#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of fine_lib::Lib_MultiInput::onTouchBegan/Moved/Ended/Cancelled (ELF 0x302804, 0x302970, 0x302a54,
// 0x302b50) and cocos2d::Touch::getLocation (ELF 0x7542fc). The generated bodies drop `this` (Ghidra typed the
// Touch as the receiver), lose the bool result, and call getLocation without its sret Vec2, so they are excluded in
// CMakeLists.txt.
//
// Lib_MultiInput layout: see lib_multi_input_ctor_port.cpp. The handlers use
//   +0x08 Node* (the game layer set by initMultiTouch; virtual +0x88 getScale, +0xa8 getPosition)
//   +0x20 vector<int>  slot state (1 began, 2 moved, 3 ended/cancelled)
//   +0x38 vector<Vec2> slot position (began: layer-relative and scale-divided; others: raw GL location)
//   +0x50/+0x68/+0x80 vector<bool> began / moved / (cleared on end) flags
//   +0x98 vector<int>  hold counters (zeroed on end)
//   +0xb0 vector<int>  ids of the (at most two) tracked touches; +0xc8/+0xe0 vector<Vec2> their start / current
// Touch: _id at +0xc, _point (UI coordinates) at +0x1c. Director::convertToGL for the z=0 plane is
// (x, designHeight - y); the design size is GLView+0x14 and the GLView is Director+0xf0.

namespace {

struct Vec2f {
    float x, y;
};

template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

template <typename T>
T *vec_begin(void *self, unsigned long off) {
    return get<T *>(self, off);
}

template <typename T>
T *vec_end(void *self, unsigned long off) {
    return get<T *>(self, off + 8);
}

std::uint64_t &bool_word(void *self, unsigned long off, long id) {
    return get<std::uint64_t *>(self, off)[id >> 6];
}

Vec2f touch_location(const void *touch) {
    Vec2f p = get<Vec2f>(touch, 0x1c);
    unsigned char *director = reinterpret_cast<unsigned char *>(cocos2d_Director_getInstance());
    const unsigned char *glview = get<const unsigned char *>(director, 0xf0);
    float designHeight = get<float>(glview, 0x14 + 4);
    return Vec2f{p.x, designHeight - p.y};
}

std::uint64_t touch_get_location(void *touch) {
    Vec2f p = touch_location(touch);
    std::uint64_t packed;
    std::memcpy(&packed, &p, sizeof packed);
    return packed;
}

long touch_id(const void *touch) {
    return get<int>(touch, 0xc);
}

// Virtual slot `off` of the layer at +0x8, called with the layer as receiver.
void *layer_vcall(void *self, unsigned long off) {
    void *layer = get<void *>(self, 0x8);
    return lift_resolve(get<unsigned long>(get<unsigned char *>(layer, 0), off));
}

unsigned long on_touch_began(void *self, void *touch, void *) {
    long id = touch_id(touch);
    if (id > 4) {
        return 0;
    }
    bool_word(self, 0x50, id) |= 1UL << (id & 63);
    vec_begin<int>(self, 0x20)[id] = 1;

    Vec2f loc = touch_location(touch);
    void *layer = get<void *>(self, 0x8);
    const Vec2f *origin = reinterpret_cast<const Vec2f *(*)(void *)>(layer_vcall(self, 0xa8))(layer);
    float scale = reinterpret_cast<float (*)(void *)>(layer_vcall(self, 0x88))(layer);
    Vec2f pos{(loc.x - origin->x) / scale, (loc.y - origin->y) / scale};
    vec_begin<Vec2f>(self, 0x38)[id] = pos;

    int *ids = vec_begin<int>(self, 0xb0);
    int *idsEnd = vec_end<int>(self, 0xb0);
    if (idsEnd - ids < 2) {
        int value = static_cast<int>(id);
        lift_vector_push_back<int>(static_cast<unsigned char *>(self) + 0xb0, &value);
        long n = vec_end<int>(self, 0xb0) - vec_begin<int>(self, 0xb0);
        vec_begin<Vec2f>(self, 0xc8)[n - 1] = pos;
        vec_begin<Vec2f>(self, 0xe0)[n - 1] = pos;
    }
    return 1;
}

void on_touch_moved(void *self, void *touch, void *) {
    long id = touch_id(touch);
    if (id > 4) {
        return;
    }
    bool_word(self, 0x68, id) |= 1UL << (id & 63);
    vec_begin<int>(self, 0x20)[id] = 2;
    Vec2f loc = touch_location(touch);
    vec_begin<Vec2f>(self, 0x38)[id] = loc;

    int *ids = vec_begin<int>(self, 0xb0);
    long n = vec_end<int>(self, 0xb0) - ids;
    for (long i = 0; i < n; ++i) {
        if (ids[i] == id) {
            vec_begin<Vec2f>(self, 0xe0)[i] = loc;
        }
    }
}

void on_touch_released(void *self, void *touch, bool cancelled) {
    long id = touch_id(touch);
    if (id > 4) {
        return;
    }
    std::uint64_t bit = 1UL << (id & 63);
    bool_word(self, 0x50, id) &= ~bit;
    bool_word(self, 0x68, id) &= ~bit;
    bool_word(self, 0x80, id) &= ~bit;
    vec_begin<int>(self, 0x20)[id] = 3;
    vec_begin<Vec2f>(self, 0x38)[id] = touch_location(touch);
    vec_begin<int>(self, 0x98)[id] = 0;

    int *ids = vec_begin<int>(self, 0xb0);
    if (cancelled) {
        // Every tracked touch is dropped.
        put(self, 0xb8, ids);
        return;
    }
    // The tracked list is cleared when it contains this touch.
    long n = vec_end<int>(self, 0xb0) - ids;
    for (long i = 0; i < n; ++i) {
        if (ids[i] == id) {
            put(self, 0xb8, ids);
            return;
        }
    }
}

void on_touch_ended(void *self, void *touch, void *) {
    on_touch_released(self, touch, false);
}

void on_touch_cancelled(void *self, void *touch, void *) {
    on_touch_released(self, touch, true);
}

lift_fn_register lift_reg_touch_get_location(0x7542fcUL, reinterpret_cast<void *>(&touch_get_location));
lift_fn_register lift_reg_on_touch_began(0x302804UL, reinterpret_cast<void *>(&on_touch_began));
lift_fn_register lift_reg_on_touch_moved(0x302970UL, reinterpret_cast<void *>(&on_touch_moved));
lift_fn_register lift_reg_on_touch_ended(0x302a54UL, reinterpret_cast<void *>(&on_touch_ended));
lift_fn_register lift_reg_on_touch_cancelled(0x302b50UL, reinterpret_cast<void *>(&on_touch_cancelled));

}  // namespace
