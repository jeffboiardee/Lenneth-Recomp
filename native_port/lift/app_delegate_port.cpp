#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/src/vp_settings.h"

// Hand port of AppDelegate::applicationDidFinishLaunching (Ghidra 0x3ded60, vaddr 0x2ded60).
// Option B stand-ins: cricocos2d LibraryContext, and Lib_CPKManager are
// not lifted. The startup scene comes from Lib_SystemInitManager::createScene (vaddr 0x2df6c4, see
// lib_system_init_manager_port.cpp). The GLView fallback is omitted because nativeInit creates the view
// before Application::run.
void cocos2d_Director_runWithScene(Director *self, Scene *scene);

extern "C" void glViewport(int x, int y, int width, int height);

namespace {

constexpr unsigned long kSetDisplaySize = 0x300fe4UL;  // fine_lib::Lib_Display::setDisplaySize(int)

// The layout size: Lib_Display::calcFitDesignResolutionSize(1280, 720) (ELF 0x3010e8) followed by
// GLView::setDesignResolutionSize with policy 2, ShowAll (ELF 0x72d6b4 and updateDesignResolutionSize, 0x72d56c).
// The surface keeps its shape and 1280x720 is extended in one direction to match it; GLView scales layout units to
// surface pixels.
void fit_design_resolution(unsigned char *director) {
    auto *view = *reinterpret_cast<unsigned char **>(director + 0xf0);
    if (view == nullptr) return;
    const float *frame = reinterpret_cast<float *>(view + 0xc);
    if (!(frame[0] > 0.0f) || !(frame[1] > 0.0f)) return;
    float width = 1280.0f, height = 720.0f;
    if (frame[0] / frame[1] > width / height) {
        width = std::floor(frame[0] * height / frame[1]);
    } else {
        height = std::floor(frame[1] * width / frame[0]);
    }
    float *design = reinterpret_cast<float *>(view + 0x14);
    float *viewport = reinterpret_cast<float *>(view + 0x1c);
    float *scale = reinterpret_cast<float *>(view + 0x48);
    design[0] = width;
    design[1] = height;
    *reinterpret_cast<int *>(view + 0x50) = 2;
    scale[0] = scale[1] = std::min(frame[0] / width, frame[1] / height);
    viewport[0] = (frame[0] - width * scale[0]) * 0.5f;
    viewport[1] = (frame[1] - height * scale[1]) * 0.5f;
    viewport[2] = width * scale[0];
    viewport[3] = height * scale[1];
    std::memcpy(director + 0x180, design, 2 * sizeof(float));  // Director's window size in layout units
    director[0x1a8] = 1;
    cocos2d_Director_setProjection(reinterpret_cast<Director *>(director), *reinterpret_cast<int *>(director + 0x17c));
    glViewport(0, 0, static_cast<int>(frame[0]), static_cast<int>(frame[1]));
}

long app_delegate_did_finish_launching(void *self) {
    (void)self;
    long director = reinterpret_cast<long>(cocos2d_Director_getInstance());
    unsigned char *d = reinterpret_cast<unsigned char *>(director);

    d[0x109] = 0;

    char *config = reinterpret_cast<char *>(lift_load(&LIFT_DATA_AT(0xac0fd0), 0, 8));
    // vp-settings.ini display.target_fps: the game's frame rate setting (Lib_SceneManager::update runs 60 / fps
    // logic ticks per frame, so the game's speed stays the same): 15, 20, 30 (the game's own) or 60. Without the
    // setting the frame rate is 60; headless runs (VALKYRIE_FRAMES, whose frame numbers count the game's own 30 fps
    // frames) keep the game's 30.
    int target = std::getenv("VALKYRIE_FRAMES") != nullptr ? 0 : 60;
    vp_settings_int("display.target_fps", &target);
    if (target != 0) {
        if (target == 15 || target == 20 || target == 30 || target == 60) {
            *reinterpret_cast<int *>(config + 0x78) = target;
        } else {
            std::fprintf(stderr, "settings: display.target_fps %d not supported (15, 20, 30 or 60); ignored\n", target);
        }
    }
    int fps = *reinterpret_cast<int *>(config + 0x78);
    if (fps > 60) {
        fps = 60;
    }
    if (fps <= 0) {
        fps = 30;
    }
    float interval = 1.0f / static_cast<float>(fps);
    unsigned long vtable = *reinterpret_cast<unsigned long *>(director);
    lift_icall(reinterpret_cast<void *>(vtable + 0x18), interval, director);

    void *display = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac03a0), 0, 8));
    lift_fcall(kSetDisplaySize, display, 0);  // surface pixels
    fit_design_resolution(d);
    lift_fcall(kSetDisplaySize, display, 1);  // layout units

    cocos2d_Director_runWithScene(reinterpret_cast<Director *>(director),
                                  reinterpret_cast<Scene *>(lift_fcall(0x2df6c4UL)));
    return 1;
}

static lift_fn_register lift_reg_app_delegate_did_finish_launching(0x2ded60UL,
                                                                   reinterpret_cast<void *>(&app_delegate_did_finish_launching));

}  // namespace

// For lift/camp_settings_menu_port.cpp: the frame rate changed in game (15, 20, 30 or 60), applied as at launch.
int valkyrie_target_fps() {
    char *config = reinterpret_cast<char *>(lift_load(&LIFT_DATA_AT(0xac0fd0), 0, 8));
    return config != nullptr ? *reinterpret_cast<int *>(config + 0x78) : 30;
}
void valkyrie_set_target_fps(int fps) {
    if (fps != 15 && fps != 20 && fps != 30 && fps != 60) return;
    char *config = reinterpret_cast<char *>(lift_load(&LIFT_DATA_AT(0xac0fd0), 0, 8));
    if (config == nullptr) return;
    *reinterpret_cast<int *>(config + 0x78) = fps;
    long director = reinterpret_cast<long>(cocos2d_Director_getInstance());
    unsigned long vtable = *reinterpret_cast<unsigned long *>(director);
    lift_icall(reinterpret_cast<void *>(vtable + 0x18), 1.0f / static_cast<float>(fps), director);
}
