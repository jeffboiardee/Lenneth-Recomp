#include <cstdint>
#include <cstring>
#include <map>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::GLView touch entry points:
//   handleTouchesBegin            0x72da30
//   handleTouchesMove (4 args)    0x72de70  -> 6-arg form with null force arrays
//   handleTouchesMove (6 args)    0x72de84
//   handleTouchesOfEndOrCancel    0x72e0ac
//   handleTouchesEnd              0x72e3dc  (code 2)
//   handleTouchesCancel           0x72e3f4  (code 3)
//   Touch::~Touch D2/D0           0x72e4f8 / 0x72e4fc
// The lifted bodies inline libc++ std::map tree code and don't compile, so this port keeps the touch-id -> index map
// (originally g_touchIdReorderMap at 0xc872d8) on the host. g_touches[15] (0xc872e8) and g_indexBitsUsed (0xc87360)
// stay in the data image, because GLView::getAllTouches and other code read them.
//
// Layouts taken from the disassembly:
//   Touch (0x38): Ref, vptr _ZTVN7cocos2d5TouchE 0xa9a2a0+0x10, +0xc id, +0x10 startPointCaptured,
//                 +0x14 startPoint, +0x1c point, +0x24 prevPoint, +0x2c force, +0x30 maxForce.
//   EventTouch (0x40): Event(Type 0), vptr _ZTVN7cocos2d10EventTouchE 0xa9a2d8+0x10, +0x20 event code,
//                 +0x28 std::vector<Touch*> (begin, end, cap), reserved to 15 entries.
namespace {

constexpr unsigned long kEventCtor = 0x73fd84UL;       // cocos2d::Event::Event(Type)
constexpr unsigned long kEventDtor = 0x73fdc4UL;       // cocos2d::Event::~Event()
constexpr unsigned long kRefCtor = 0x74f440UL;         // cocos2d::Ref::Ref()
constexpr unsigned long kRefRelease = 0x74f474UL;      // cocos2d::Ref::release()
constexpr unsigned long kRefDtor = 0x74f45cUL;         // cocos2d::Ref::~Ref()
constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kDispatchEvent = 0x743154UL;   // cocos2d::EventDispatcher::dispatchEvent(Event*)

constexpr int kMaxTouches = 15;

std::map<long, int> g_touch_id_reorder;

void **touches_array() { return reinterpret_cast<void **>(&LIFT_DATA_AT(0xc872e8)); }
uint32_t &index_bits_used() { return *reinterpret_cast<uint32_t *>(&LIFT_DATA_AT(0xc87360)); }

struct EventTouchBuf {
    alignas(16) unsigned char bytes[0x40];
};

void event_touch_init(EventTouchBuf &ev) {
    std::memset(ev.bytes, 0, sizeof(ev.bytes));
    lift_fcall(kEventCtor, ev.bytes, 0);
    *reinterpret_cast<void **>(ev.bytes) = &LIFT_DATA_AT(0xa9a2d8 + 0x10);
    auto **storage = static_cast<void **>(::operator new(kMaxTouches * sizeof(void *)));
    auto **vec = reinterpret_cast<void ***>(ev.bytes + 0x28);
    vec[0] = storage;
    vec[1] = storage;
    vec[2] = storage + kMaxTouches;
}

void event_touch_push(EventTouchBuf &ev, void *touch) {
    auto **vec = reinterpret_cast<void ***>(ev.bytes + 0x28);
    if (vec[1] == vec[2]) {
        return;  // at most 15 touches can be live, so the reserved storage never fills
    }
    *vec[1]++ = touch;
}

bool event_touch_empty(EventTouchBuf &ev) {
    auto **vec = reinterpret_cast<void ***>(ev.bytes + 0x28);
    return vec[0] == vec[1];
}

void event_touch_dispatch(EventTouchBuf &ev, int code) {
    *reinterpret_cast<int *>(ev.bytes + 0x20) = code;
    auto *director = reinterpret_cast<unsigned char *>(lift_fcall(kDirectorGetInstance));
    void *dispatcher = *reinterpret_cast<void **>(director + 0xb0);
    lift_fcall(kDispatchEvent, dispatcher, ev.bytes);
}

void event_touch_destroy(EventTouchBuf &ev) {
    auto **vec = reinterpret_cast<void ***>(ev.bytes + 0x28);
    ::operator delete(vec[0]);
    vec[0] = vec[1] = vec[2] = nullptr;
    *reinterpret_cast<void **>(ev.bytes) = &LIFT_DATA_AT(0xa9a2d8 + 0x10);
    lift_fcall(kEventDtor, ev.bytes);
}

// Touch::setTouchInfo(id, x, y, force, maxForce), inlined in every handler. x/y are already in GL view space.
void touch_set_info(unsigned char *touch, int id, float x, float y, float force, float max_force) {
    *reinterpret_cast<int *>(touch + 0xc) = id;
    std::memcpy(touch + 0x24, touch + 0x1c, 8);  // prevPoint = old point
    std::memcpy(touch + 0x1c, &x, 4);
    std::memcpy(touch + 0x20, &y, 4);
    std::memcpy(touch + 0x2c, &force, 4);
    std::memcpy(touch + 0x30, &max_force, 4);
    if (touch[0x10] == 0) {
        touch[0x10] = 1;
        std::memcpy(touch + 0x14, touch + 0x1c, 8);  // startPoint
        std::memcpy(touch + 0x24, touch + 0x1c, 8);  // prevPoint
    }
}

// (screen - viewport origin) / scale, using GLView +0x1c (_viewPortRect.origin) and +0x48 (_scaleX, _scaleY).
void to_view_space(unsigned char *glview, float sx, float sy, float &x, float &y) {
    float ox, oy, scx, scy;
    std::memcpy(&ox, glview + 0x1c, 4);
    std::memcpy(&oy, glview + 0x20, 4);
    std::memcpy(&scx, glview + 0x48, 4);
    std::memcpy(&scy, glview + 0x4c, 4);
    x = (sx - ox) / scx;
    y = (sy - oy) / scy;
}

void handle_touches_begin(void *self, int num, long *ids, float *xs, float *ys) {
    auto *glview = static_cast<unsigned char *>(self);
    EventTouchBuf ev;
    event_touch_init(ev);
    for (int i = 0; i < num; ++i) {
        long id = ids[i];
        if (g_touch_id_reorder.count(id) != 0) {
            continue;  // already down
        }
        uint32_t &bits = index_bits_used();
        int index = -1;
        for (int b = 0; b < kMaxTouches; ++b) {
            if ((bits & (1u << b)) == 0) {
                index = b;
                break;
            }
        }
        if (index < 0) {
            continue;
        }
        bits |= 1u << index;

        auto *touch = static_cast<unsigned char *>(::operator new(0x38, std::nothrow));
        if (touch == nullptr) {
            continue;
        }
        lift_fcall(kRefCtor, touch);
        *reinterpret_cast<void **>(touch) = &LIFT_DATA_AT(0xa9a2a0 + 0x10);
        std::memset(touch + 0xc, 0, 0x38 - 0xc);
        touches_array()[index] = touch;

        float x, y;
        to_view_space(glview, xs[i], ys[i], x, y);
        touch_set_info(touch, index, x, y, 0.0f, 0.0f);
        g_touch_id_reorder[id] = index;
        event_touch_push(ev, touch);
    }
    if (!event_touch_empty(ev)) {
        event_touch_dispatch(ev, 0);  // BEGAN
    }
    event_touch_destroy(ev);
}

void handle_touches_move6(void *self, int num, long *ids, float *xs, float *ys, float *fs, float *mfs) {
    auto *glview = static_cast<unsigned char *>(self);
    EventTouchBuf ev;
    event_touch_init(ev);
    bool dispatch = true;
    for (int i = 0; i < num; ++i) {
        auto it = g_touch_id_reorder.find(ids[i]);
        if (it == g_touch_id_reorder.end()) {
            continue;
        }
        int index = it->second;
        auto *touch = static_cast<unsigned char *>(touches_array()[index]);
        if (touch == nullptr) {
            dispatch = false;  // the original bails straight to cleanup here
            break;
        }
        float x, y;
        to_view_space(glview, xs[i], ys[i], x, y);
        touch_set_info(touch, index, x, y, fs ? fs[i] : 0.0f, mfs ? mfs[i] : 0.0f);
        event_touch_push(ev, touch);
    }
    if (dispatch && !event_touch_empty(ev)) {
        event_touch_dispatch(ev, 1);  // MOVED
    }
    event_touch_destroy(ev);
}

void handle_touches_move4(void *self, int num, long *ids, float *xs, float *ys) {
    handle_touches_move6(self, num, ids, xs, ys, nullptr, nullptr);
}

void handle_touches_end_or_cancel(void *self, int code, int num, long *ids, float *xs, float *ys) {
    auto *glview = static_cast<unsigned char *>(self);
    EventTouchBuf ev;
    event_touch_init(ev);
    bool dispatch = true;
    for (int i = 0; i < num; ++i) {
        auto it = g_touch_id_reorder.find(ids[i]);
        if (it == g_touch_id_reorder.end()) {
            continue;
        }
        int index = it->second;
        auto *touch = static_cast<unsigned char *>(touches_array()[index]);
        if (touch == nullptr) {
            dispatch = false;
            break;
        }
        float x, y;
        to_view_space(glview, xs[i], ys[i], x, y);
        touch_set_info(touch, index, x, y, 0.0f, 0.0f);
        event_touch_push(ev, touch);
        touches_array()[index] = nullptr;
        if (index < kMaxTouches) {
            index_bits_used() &= ~(1u << index);
        }
        g_touch_id_reorder.erase(it);
    }
    if (dispatch && !event_touch_empty(ev)) {
        event_touch_dispatch(ev, code);
        auto **vec = reinterpret_cast<void ***>(ev.bytes + 0x28);
        for (void **p = vec[0]; p != vec[1]; ++p) {
            lift_fcall(kRefRelease, *p);
        }
    }
    event_touch_destroy(ev);
}

void handle_touches_end(void *self, int num, long *ids, float *xs, float *ys) {
    handle_touches_end_or_cancel(self, 2, num, ids, xs, ys);
}

void handle_touches_cancel(void *self, int num, long *ids, float *xs, float *ys) {
    handle_touches_end_or_cancel(self, 3, num, ids, xs, ys);
}

// Touch::~Touch() (0x72e4f8) and its deleting form (0x72e4fc), reached through Ref::release.
void touch_dtor(void *self) { lift_fcall(kRefDtor, self); }

void touch_deleting_dtor(void *self) {
    lift_fcall(kRefDtor, self);
    ::operator delete(self);
}

}  // namespace

static lift_fn_register lift_reg_touch_d2(0x72e4f8UL, reinterpret_cast<void *>(&touch_dtor));
static lift_fn_register lift_reg_touch_d0(0x72e4fcUL, reinterpret_cast<void *>(&touch_deleting_dtor));
static lift_fn_register lift_reg_htb(0x72da30UL, reinterpret_cast<void *>(&handle_touches_begin));
static lift_fn_register lift_reg_htm4(0x72de70UL, reinterpret_cast<void *>(&handle_touches_move4));
static lift_fn_register lift_reg_htm6(0x72de84UL, reinterpret_cast<void *>(&handle_touches_move6));
static lift_fn_register lift_reg_hteoc(0x72e0acUL, reinterpret_cast<void *>(&handle_touches_end_or_cancel));
static lift_fn_register lift_reg_hte(0x72e3dcUL, reinterpret_cast<void *>(&handle_touches_end));
static lift_fn_register lift_reg_htc(0x72e3f4UL, reinterpret_cast<void *>(&handle_touches_cancel));
