#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/font_manager_singleton.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/virtual_pad_construct.h"

// Hand port of Lib_SceneManager::update(float), ELF 0x2e0008 (Ghidra 0x3e0008).
// Computes the frame count from the fps setting and dt, then runs the per-frame work that many times
// (VirtualPad, children update, menus, sound, file manager, draw), and finishes with FrameEnd, LazyFreeManager,
// the Lib_MultiInput / BackKeyAnim block, and the FrameWallNode time and battery update.
// Divergences:
//   - FontManager is constructed by Lib_SceneManager::init (font_manager_step), so the inline FontManager ctor
//     guards are skipped.
//   - The VirtualPad ctor is inlined in the decompile. It is replicated once behind a static flag. The singleton
//     lives in zeroed .bss, so zeroing its 0x174-byte block and writing the nonzero fields matches the ctor.
//   - The LazyFreeManager vector reserve(0x80) is skipped (vector<void*>::__append address is unknown). Its
//     vectors start empty, which is a valid state.
//   - Lib_FileManager's std::string "" is written as 24 zero bytes (the libc++ empty-string representation).
//   - __cxa_atexit and __cxa_guard calls are replaced by static flags. Process-lifetime singletons are not destroyed.
//   - FontManager::drawInit (0x3cfdc0) is a bare ret. FontManager::drawUpdate (0x3cfdc4) tail-jumps to
//     updateFontsTgtAlpha, so both receive the FontManager object. Ghidra showed drawUpdate with no argument.

#define PTR_s_instance_00bc0fd0 LIFT_DATA_AT(0xac0fd0)
#define PTR_m_time_of_current_frame_top_00bc1940 LIFT_DATA_AT(0xac1940)
#define PTR_s_fpsCalc_00bc06e0 LIFT_DATA_AT(0xac06e0)
#define DAT_00c1e2e8 LIFT_DATA_AT(0xb1e2e8)
#define PTR_s_pInstance_00bc5e48 LIFT_DATA_AT(0xac5e48)
#define PTR_singleton_00bc21c0 LIFT_DATA_AT(0xac21c0)
#define PTR_s_pInstance_00bc3e28 LIFT_DATA_AT(0xac3e28)
#define PTR_s_pInstance_00bc35b8 LIFT_DATA_AT(0xac35b8)
#define PTR_singleton_00bc3a60 LIFT_DATA_AT(0xac3a60)
#define PTR_singleton_00bc20f8 LIFT_DATA_AT(0xac20f8)
#define PTR_s_instance_00bc53c0 LIFT_DATA_AT(0xac53c0)
#define PTR_singleton_00bc2628 LIFT_DATA_AT(0xac2628)
#define DAT_00c1d698 LIFT_DATA_AT(0xb1d698)
#define PTR_singleton_00bc1d30 LIFT_DATA_AT(0xac1d30)

void pad_nav_apply_cursor();

// Last Lib_SceneManager::update call: its dt and the logic ticks it ran (VALKYRIE_TRACE_PACING in game_main.cpp).
int valkyrie_pacing_last_ticks = 0;
float valkyrie_pacing_last_dt = 0.0f;

// Fast-forward (src/game_main.cpp): this many times the logic ticks of a normal call. Only the last tick draws (the
// game's own frame skip), so the extra ones are cheap. false in valkyrie_frame_skip_allowed: the game forbids skipping
// just now (VPGlobalManager +0x6a) and game_main runs its loop faster instead.
double valkyrie_fast_forward_ticks = 1.0;
bool valkyrie_frame_skip_allowed = true;

namespace {

constexpr unsigned long kStdStringBytes = 24;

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

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(get<std::uint64_t>(obj, 0) + off);
}

// The holder is the address of a static pointer. Constructs the object on first use.
void *lazy_singleton(void **holder, unsigned long size, unsigned long ctor) {
    if (*holder == nullptr) {
        void *obj = ::operator new(size);
        lift_fcall(ctor, obj);
        *holder = obj;
    }
    return *holder;
}

// Advances the LazyFreeManager buffer: flips the active index, then frees the pointers in the new active
// buffer and clears it.
void lazy_free_flush(unsigned char *lfm) {
    std::uint32_t next = (~get<std::uint32_t>(lfm, 0x30)) & 1u;
    put<std::uint32_t>(lfm, 0x30, next);
    unsigned char *pair = lfm + next * 0x18;
    void **begin = get<void **>(pair, 0);
    void **end = get<void **>(pair, 8);
    for (void **p = begin; p != end; ++p) {
        std::free(*p);
    }
    put<void **>(pair, 8, begin);
}

}  // namespace

// True while the world map (a WldMapScene, vtable _ZTV11WldMapScene at ELF 0xa7ce70, address point +0x10) is one of
// the running scenes: set each frame by run_children_update, read by game_main's on-screen pad fade.
bool valkyrie_world_map_running = false;

namespace {

void run_children_update(void *self) {
    const void *world_vtable = &LIFT_DATA_AT(0xa7ce70 + 0x10);
    bool world = false;
    for (std::size_t i = 0;; ++i) {
        void **begin = get<void **>(self, 0x2f0);
        void **end = get<void **>(self, 0x2f8);
        if (begin == end || i >= static_cast<std::size_t>(end - begin)) {
            break;
        }
        void *child = begin[i];
        world = world || get<const void *>(child, 0) == world_vtable;
        lift_icall(vtable_slot(child, 0x18), child);
    }
    valkyrie_world_map_running = world;
}

}  // namespace

void lib_scene_manager_update(void *self, float dt) {
    static bool fileManagerReady = false;
    static bool lazyFreeReady = false;

    unsigned char *vpg = reinterpret_cast<unsigned char *>(lift_load(&PTR_s_instance_00bc0fd0, 0, 8));
    std::uint64_t nowTop = static_cast<std::uint64_t>(lift_fcall(0x3cdf04UL));
    put<std::uint64_t>(reinterpret_cast<void *>(lift_load(&PTR_m_time_of_current_frame_top_00bc1940, 0, 8)), 0,
                       nowTop);

    std::uint32_t raw = get<std::uint32_t>(vpg, 0x78);
    std::uint32_t capped = (static_cast<int>(raw) > 0x3b) ? 0x3cu : raw;
    std::uint32_t scaleBase = (static_cast<int>(raw) > 0) ? capped : 0x1eu;
    std::uint32_t perUnit = ((scaleBase & 0xff) != 0) ? 0x3cu / (scaleBase & 0xff) : 0u;
    int scaled = static_cast<int>(static_cast<float>(scaleBase) * dt + 0.5f);
    if (scaled == 0) {
        scaled = 1;
    }
    std::uint32_t frames = 0xcu;
    std::uint32_t product = static_cast<std::uint32_t>(scaled) * perUnit;
    if (0xbu < product || get<std::uint8_t>(vpg, 0x68) == 0) {
        frames = product;
    }
    if (get<std::uint8_t>(vpg, 0x6a) == 0) {
        frames = 1;
    }
    if (0xbu < frames) {
        frames = 0xcu;
    }

    valkyrie_frame_skip_allowed = get<std::uint8_t>(vpg, 0x6a) != 0;
    if (valkyrie_fast_forward_ticks > 1.0 && valkyrie_frame_skip_allowed) {
        // From one frame's ticks, not dt's: a computer that cannot keep up then falls behind instead of piling on more.
        static double owed = 0.0;
        owed += std::max(1u, perUnit) * valkyrie_fast_forward_ticks;
        frames = static_cast<std::uint32_t>(owed);
        owed -= frames;
    }

    valkyrie_pacing_last_ticks = static_cast<int>(frames);
    valkyrie_pacing_last_dt = dt;

    long delta = static_cast<long>(lift_fcall(0x3cdf04UL)) - static_cast<long>(lift_load(&DAT_00c1e2e8, 0, 8));
    std::uint32_t fps = 0;
    if (delta != 0) {
        fps = static_cast<std::uint32_t>(1000000 / delta);
    }
    unsigned char *fpsCalc = reinterpret_cast<unsigned char *>(lift_load(&PTR_s_fpsCalc_00bc06e0, 0, 8));
    std::uint32_t fpsIndex = get<std::uint32_t>(fpsCalc, 0x40);
    put<std::uint32_t>(fpsCalc, static_cast<unsigned long>(fpsIndex) * 4, fps);
    put<std::uint32_t>(fpsCalc, 0x40, (fpsIndex + 1) & 0xfu);
    lift_store(&DAT_00c1e2e8, static_cast<std::uint64_t>(lift_fcall(0x3cdf04UL)));

    lift_fcall(0x3edb58UL);
    void *charManager = reinterpret_cast<void *>(lift_fcall(0x3cd924UL));
    lift_fcall(0x3cdd74UL, charManager);

    void *fontManager = font_manager_singleton();
    for (std::uint32_t iter = 0; iter < frames; ++iter) {
        lift_fcall(0x3cfd40UL, fontManager);
        lift_fcall(0x3cfdc0UL, fontManager);

        void *save = lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_s_pInstance_00bc5e48, 0, 8)), 0x594,
                                    0x2e2f4cUL);
        std::int32_t saveFlag = get<std::int32_t>(save, 0x10);

        unsigned char *vpad = reinterpret_cast<unsigned char *>(lift_load(&PTR_singleton_00bc21c0, 0, 8));
        construct_virtual_pad_once(vpad);
        put<std::uint8_t>(vpad, 0x160, saveFlag == 1 ? 1 : 0);
        lift_fcall(0x3d6198UL, vpad);

        bool firstFrame = iter == 0;
        bool lastFrame = iter == frames - 1;
        put<std::uint8_t>(vpg, 0x7c, firstFrame ? 1 : 0);
        lift_fcall(0x3ebc04UL, firstFrame ? 1 : 0);
        lift_fcall(0x3ebbc8UL, (frames == 1 || frames - 2 == iter) ? 1 : 0);
        put<std::uint8_t>(vpg, 0x7d, lastFrame ? 1 : 0);
        lift_fcall(0x3ebbd8UL, lastFrame ? 0 : 1);
        lift_fcall(0x3edb70UL);

        run_children_update(self);

        lift_fcall(0x3edbb0UL);
        lift_fcall(0x2ecf7cUL);
        pad_nav_apply_cursor();  // keyboard/controller navigation drives touch slot 0 (lift/pad_nav_port.cpp)

        void *menu = lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_s_pInstance_00bc3e28, 0, 8)), 0x58,
                                    0x327218UL);
        lift_fcall(0x327354UL, menu, 1);

        void *ssbp = lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_s_pInstance_00bc35b8, 0, 8)), 0x2e0,
                                    0x2e3b88UL);
        lift_fcall(0x2e3f74UL, ssbp);

        lift_fcall(0x3d8d44UL);
        void *sound = reinterpret_cast<void *>(lift_fcall(0x2e09e4UL));
        lift_fcall(0x2ff614UL, sound);

        if (!fileManagerReady) {
            std::memset(reinterpret_cast<void *>(lift_load(&PTR_singleton_00bc20f8, 0, 8)), 0, kStdStringBytes);
            fileManagerReady = true;
        }
        lift_fcall(0x2f5a48UL);

        lift_fcall(0x327798UL, menu);
        lift_fcall(0x2e4190UL, ssbp);

        lift_fcall(0x3cfdc4UL, fontManager);

        void *spriteNumbers = lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_singleton_00bc3a60, 0, 8)), 0x30,
                                             0x3b0c20UL);
        lift_fcall(0x3b119cUL, spriteNumbers);

        put<std::uint64_t>(vpg, 0x38, get<std::uint64_t>(vpg, 0x38) + 1);
    }

    lift_fcall(0x3edb5cUL);

    unsigned char *lfm = reinterpret_cast<unsigned char *>(lift_load(&PTR_s_instance_00bc53c0, 0, 8));
    if (!lazyFreeReady) {
        put<std::uint64_t>(lfm, 0x0, 0);
        put<std::uint64_t>(lfm, 0x8, 0);
        put<std::uint64_t>(lfm, 0x10, 0);
        put<std::uint64_t>(lfm, 0x18, 0);
        put<std::uint64_t>(lfm, 0x20, 0);
        put<std::uint64_t>(lfm, 0x28, 0);
        put<std::uint32_t>(lfm, 0x30, 0);
        lazyFreeReady = true;
    }
    lazy_free_flush(lfm);

    // Lib_MultiInput::getInstance()'s guard byte (GOT 0xac38c0), shared with Lib_SceneManager::init, which constructs
    // the singleton first: a private flag here re-ran the ctor and wiped initMultiTouch's state.
    auto *multiInputGuard = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(0xac38c0), 0, 8));
    if ((multiInputGuard[0] & 1) == 0) {
        lift_fcall(0x2e1400UL, reinterpret_cast<void *>(lift_load(&PTR_singleton_00bc2628, 0, 8)));
        multiInputGuard[0] = 1;
    }
    unsigned char *multiInput = reinterpret_cast<unsigned char *>(lift_load(&PTR_singleton_00bc2628, 0, 8));
    // Port change: the bottom-centre "Unable to use back button" notice (BackKeyAnimManager, the Android BACK key
    // pressed where the game ignores it) is not shown; Escape / Backspace / controller Back stand in for that key.
    if ((false) && get<std::uint8_t>(multiInput, 0x104) != 0 && get<std::uint8_t>(vpg, 0x92) == 0) {
        void *backKey = lazy_singleton(reinterpret_cast<void **>(&DAT_00c1d698), 8, 0x2e1128UL);
        void *info = get<void *>(backKey, 0);
        if (info != nullptr) {
            lift_fcall(0x2e7630UL, info, 0);
            lift_fcall(0x2e4864UL, info);
            lift_fcall(0x2e74d0UL, info, 0);
        }
    }
    put<std::uint8_t>(vpg, 0x92, 0);
    put<std::uint8_t>(multiInput, 0x104, 0);

    void *frameWall = reinterpret_cast<void *>(lift_fcall(0x3cab6cUL));
    if (frameWall != nullptr) {
        if ((lift_fcall(0x3cac20UL, frameWall) & 1) != 0) {
            lift_fcall(0x3cac28UL, frameWall, 0);
            put<std::int32_t>(self, 0x308, 0x3c);
        }
        lift_fcall(0x3cac38UL, frameWall);
        std::int32_t counter = get<std::int32_t>(self, 0x308);
        put<std::int32_t>(self, 0x308, counter + 1);
        if (0x3b < counter) {
            put<std::int32_t>(self, 0x308, 0);
            int charging = static_cast<int>(lift_fcall(0x2f13b8UL) & 1);
            int batteryPow = static_cast<int>(lift_fcall(0x2f1324UL));
            lift_fcall(0x3cae78UL, frameWall, charging, batteryPow);
        }
        // Desktop port: the phone-style clock (+0x328), battery level (+0x330) and charging mark (+0x338) on the
        // frame's top bar are hidden (StInfoSSAE::SetDisp(false), ELF 0x2e7670) after the game updates them.
        for (unsigned long off : {0x328UL, 0x330UL, 0x338UL}) {
            void *ssae = get<void *>(static_cast<unsigned char *>(frameWall), off);
            if (ssae != nullptr) lift_fcall(0x2e7670UL, ssae, 0);
        }
        // The dark gradient behind them (winData/stsbar_bg.png, a cocos2d::Sprite at +0x2e8 made by
        // FrameWallNode::init, ELF 0x3caf14) goes too: Node::setVisible(false), vtable +0x160.
        if (void *bar = get<void *>(static_cast<unsigned char *>(frameWall), 0x2e8)) {
            lift_icall(vtable_slot(bar, 0x160), bar, 0UL);
        }
    }
}

static lift_fn_register lift_reg_lib_scene_manager_update(0x2e0008UL,
                                                          reinterpret_cast<void *>(&lib_scene_manager_update));
