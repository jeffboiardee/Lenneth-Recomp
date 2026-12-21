// Boot entry for the lifted libMyGame code. It loads the data image, creates an offscreen ANGLE GLES 2.0
// context, runs the hand-ported JNI_OnLoad, then drives the lifted Java_..._nativeInit and nativeRender
// entry points the way the Android renderer thread does.


#include <algorithm>
#include <mutex>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string>
#include <thread>
#include <vector>

#include <jni.h>

#include "data_image.h"
#include "fn_table.h"
#include "host_window.h"
#include "native_port/ps1/ps1_sounds.h"

// lift/virtual_pad_update_port.cpp: feeds a cocos2d::Controller::Key press/release into the PS1 pad.
void valkyrie_virtual_pad_controller_key(int key, bool pressed);
bool valkyrie_pad_nav_action(int action);
void valkyrie_pad_nav_key_up(int action);
bool valkyrie_pad_nav_has_buttons();
bool valkyrie_pad_nav_side_arrow(int side, int view_w, int view_h, float *x, float *y);
void valkyrie_scroll_wheel(float x, float y, float notches);
void valkyrie_scroll_stick(float notches);
bool valkyrie_scroll_page_press(int dir);
void valkyrie_scroll_page_release(int dir);
bool valkyrie_app_terminate_requested();
void valkyrie_scroll_frame();
void valkyrie_movie_frame();
bool valkyrie_movie_playing();
void valkyrie_pad_nav_touch();

// Hand port in native_port/lift/jni_onload.cpp.
extern "C" jint JNI_OnLoad(JavaVM* vm, void* reserved);
// Lifted FileUtilsAndroid::setassetmanager; native_port/lift/file_utils_path_port.cpp.
void lift_file_utils_set_asset_manager(void* manager);
void lift_register_initvars();
void lift_run_static_inits();

// EGL and GLES come from the prebuilt ANGLE libraries that the build links directly.
extern "C" {
typedef void* EGLDisplay;
typedef void* EGLContext;
typedef void* EGLSurface;
typedef void* EGLConfig;
typedef int32_t EGLint;
typedef unsigned int EGLBoolean;
typedef unsigned int EGLenum;
typedef intptr_t EGLAttrib;

EGLDisplay eglGetPlatformDisplay(EGLenum platform, void* native, const EGLAttrib* attribs);
EGLBoolean eglInitialize(EGLDisplay display, EGLint* major, EGLint* minor);
EGLBoolean eglChooseConfig(EGLDisplay display, const EGLint* attribs, EGLConfig* configs, EGLint size,
                           EGLint* count);
EGLBoolean eglBindAPI(EGLenum api);
EGLContext eglCreateContext(EGLDisplay display, EGLConfig config, EGLContext share, const EGLint* attribs);
EGLSurface eglCreatePbufferSurface(EGLDisplay display, EGLConfig config, const EGLint* attribs);
EGLBoolean eglMakeCurrent(EGLDisplay display, EGLSurface draw, EGLSurface read, EGLContext ctx);
EGLint eglGetError(void);
EGLSurface eglCreateWindowSurface(EGLDisplay display, EGLConfig config, void* native_window, const EGLint* attribs);
EGLBoolean eglSwapBuffers(EGLDisplay display, EGLSurface surface);
EGLBoolean eglSwapInterval(EGLDisplay display, EGLint interval);

void glViewport(int x, int y, int w, int h);
void glClearColor(float r, float g, float b, float a);
void glClear(unsigned int mask);
void glFinish(void);
void glReadPixels(int x, int y, int w, int h, unsigned int format, unsigned int type, void* pixels);
}

namespace {

constexpr EGLenum kEglPlatformAngle = 0x3202;
constexpr EGLAttrib kEglPlatformAngleType = 0x3203;
constexpr EGLAttrib kEglPlatformAngleTypeMetal = 0x3489;
constexpr EGLAttrib kEglPlatformAngleDeviceType = 0x3209;
constexpr EGLAttrib kEglPlatformAngleDeviceTypeHardware = 0x320A;
constexpr EGLint kEglNone = 0x3038;
constexpr EGLint kEglSurfaceType = 0x3033;
constexpr EGLint kEglPbufferBit = 0x0001;
constexpr EGLint kEglWindowBit = 0x0004;
constexpr EGLint kEglRenderableType = 0x3040;
constexpr EGLint kEglOpenGlEs2Bit = 0x0004;
constexpr EGLint kEglRedSize = 0x3024;
constexpr EGLint kEglGreenSize = 0x3023;
constexpr EGLint kEglBlueSize = 0x3022;
constexpr EGLint kEglAlphaSize = 0x3021;
constexpr EGLint kEglWidth = 0x3057;
constexpr EGLint kEglHeight = 0x3056;
constexpr EGLint kEglContextClientVersion = 0x3098;
constexpr EGLenum kEglOpenGlEsApi = 0x30A0;
constexpr unsigned int kGlColorBufferBit = 0x4000;
constexpr unsigned int kGlRgba = 0x1908;
constexpr unsigned int kGlUnsignedByte = 0x1401;

// Registration keys are ELF vaddrs (Ghidra address minus 0x100000).
// Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit, Ghidra 0x6f557c.
constexpr unsigned long kNativeInitVaddr = 0x5f557cUL;
// Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender, Ghidra 0x6f685c. It calls Director's mainLoop slot.
constexpr unsigned long kNativeRenderVaddr = 0x5f685cUL;
// Surface size in pixels, set once at start from the aspect ratio and resolution choices (host_view_size). The game lays
// itself out for its shape: the original (AppDelegate::applicationDidFinishLaunching,
// Lib_Display::calcFitDesignResolutionSize) extends its 1280x720 design to the screen's shape and scales that to the
// surface. g_view_scale is surface pixels per design unit.
int g_view_width = 1280;
int g_view_height = 720;
float g_view_scale = 1.0f;
// Default frame count; VALKYRIE_FRAMES overrides it. Frames are paced at ~60 Hz so time-based animations advance.
constexpr int kDefaultFrameCount = 3;
constexpr int kFrameIntervalMs = 16;

int frame_count_from_env() {
    const char* value = std::getenv("VALKYRIE_FRAMES");
    if (value == nullptr || *value == '\0') {
        return kDefaultFrameCount;
    }
    const long parsed = std::strtol(value, nullptr, 10);
    return parsed > 0 ? static_cast<int>(parsed) : kDefaultFrameCount;
}

// Looks up a lifted body by its vaddr. A missing body is a fatal boot error.
template <typename Fn>
Fn lifted_body(unsigned long vaddr) {
    auto it = lift_fn_table().find(vaddr);
    if (it == lift_fn_table().end()) {
        std::fprintf(stderr, "no lifted body registered at vaddr 0x%lx\n", vaddr);
        std::exit(3);
    }
    return reinterpret_cast<Fn>(it->second);
}

// Set by create_context; used by the frame loop to present in windowed mode.
EGLDisplay g_display = nullptr;
EGLSurface g_surface = nullptr;

// Creates the ANGLE GLES 2.0 context on a pbuffer (headless) or on the window's native handle.
bool create_context(void* native_window) {
    const EGLAttrib display_attribs[] = {
        kEglPlatformAngleType, kEglPlatformAngleTypeMetal,
        kEglPlatformAngleDeviceType, kEglPlatformAngleDeviceTypeHardware,
        kEglNone,
    };
    EGLDisplay display = eglGetPlatformDisplay(kEglPlatformAngle, nullptr, display_attribs);
    if (display == nullptr) {
        std::fprintf(stderr, "eglGetPlatformDisplay failed: 0x%x\n", eglGetError());
        return false;
    }
    EGLint major = 0;
    EGLint minor = 0;
    if (!eglInitialize(display, &major, &minor)) {
        std::fprintf(stderr, "eglInitialize failed: 0x%x\n", eglGetError());
        return false;
    }

    const EGLint config_attribs[] = {
        kEglSurfaceType, native_window != nullptr ? kEglWindowBit : kEglPbufferBit,
        kEglRenderableType, kEglOpenGlEs2Bit,
        kEglRedSize, 8, kEglGreenSize, 8, kEglBlueSize, 8, kEglAlphaSize, 8,
        kEglNone,
    };
    EGLConfig config = nullptr;
    EGLint config_count = 0;
    if (!eglChooseConfig(display, config_attribs, &config, 1, &config_count) || config_count < 1) {
        std::fprintf(stderr, "eglChooseConfig failed: 0x%x\n", eglGetError());
        return false;
    }
    eglBindAPI(kEglOpenGlEsApi);

    const EGLint ctx_attribs[] = {kEglContextClientVersion, 2, kEglNone};
    EGLContext ctx = eglCreateContext(display, config, nullptr, ctx_attribs);
    if (ctx == nullptr) {
        std::fprintf(stderr, "eglCreateContext failed: 0x%x\n", eglGetError());
        return false;
    }

    const EGLint pbuffer_attribs[] = {kEglWidth, g_view_width, kEglHeight, g_view_height, kEglNone};
    EGLSurface surface = native_window != nullptr ? eglCreateWindowSurface(display, config, native_window, nullptr)
                                                  : eglCreatePbufferSurface(display, config, pbuffer_attribs);
    if (surface == nullptr || !eglMakeCurrent(display, surface, surface, ctx)) {
        std::fprintf(stderr, "pbuffer/MakeCurrent failed: 0x%x\n", eglGetError());
        return false;
    }

    // A clear and readback proves that the lifted GL imports will reach a live context.
    glViewport(0, 0, 16, 16);
    glClearColor(0.f, 0.f, 1.f, 1.f);
    glClear(kGlColorBufferBit);
    glFinish();
    unsigned char pixel[4] = {0, 0, 0, 0};
    glReadPixels(8, 8, 1, 1, kGlRgba, kGlUnsignedByte, pixel);
    if (pixel[2] < 200) {
        std::fprintf(stderr, "GL clear readback failed: %u %u %u %u\n", pixel[0], pixel[1], pixel[2], pixel[3]);
        return false;
    }
    g_display = display;
    g_surface = surface;
    if (native_window != nullptr) {
        eglSwapInterval(display, 1);
    }
    std::fprintf(stderr, "ANGLE GLES 2.0 context ready (EGL %d.%d, %s)\n", major, minor,
                 native_window != nullptr ? "window" : "pbuffer");
    return true;
}

// Reads the whole default framebuffer after the frame loop and reports its distinct colors. The pbuffer is sized to
// the game view, so this shows whether the frames drew anything at the real layout.
void report_frame_pixels() {
    const size_t count = static_cast<size_t>(g_view_width) * g_view_height;
    std::vector<unsigned char> pixels(count * 4, 0);
    glFinish();
    glReadPixels(0, 0, g_view_width, g_view_height, kGlRgba, kGlUnsignedByte, pixels.data());
    std::vector<unsigned int> colors(count);
    for (size_t i = 0; i < count; ++i) {
        colors[i] = pixels[i * 4] | (pixels[i * 4 + 1] << 8) | (pixels[i * 4 + 2] << 16) |
                    (static_cast<unsigned int>(pixels[i * 4 + 3]) << 24);
    }
    std::sort(colors.begin(), colors.end());
    const size_t distinct = static_cast<size_t>(std::unique(colors.begin(), colors.end()) - colors.begin());
    std::fprintf(stderr, "framebuffer readback: %zu distinct color(s), first pixel rgba=%u %u %u %u\n", distinct,
                 pixels[0], pixels[1], pixels[2], pixels[3]);

    // Optional image dump for visual inspection. GL rows are bottom-up, so they are written top-down.
    if (const char* ppm_path = std::getenv("VALKYRIE_DUMP_PPM"); ppm_path != nullptr && *ppm_path != '\0') {
        if (FILE* f = std::fopen(ppm_path, "wb"); f != nullptr) {
            std::fprintf(f, "P6\n%d %d\n255\n", g_view_width, g_view_height);
            for (int y = g_view_height - 1; y >= 0; --y) {
                for (int x = 0; x < g_view_width; ++x) {
                    std::fwrite(&pixels[(static_cast<size_t>(y) * g_view_width + x) * 4], 1, 3, f);
                }
            }
            std::fclose(f);
            std::fprintf(stderr, "framebuffer written to %s\n", ppm_path);
        }
    }
}

// VALKYRIE_DUMP_EVERY=N with VALKYRIE_DUMP_DIR=<dir> writes every Nth frame there as frame_<n>.ppm, at half size,
// so one headless run shows a whole scene sequence.
extern "C" void valkyrie_dump_vram(const char *path);
// VALKYRIE_DUMP_VRAM=1 also writes the emulated PS1 VRAM as vram_<n>.ppm at each of those frames.
void dump_periodic_frame(int frame) {
    static const int every = std::getenv("VALKYRIE_DUMP_EVERY") ? std::atoi(std::getenv("VALKYRIE_DUMP_EVERY")) : 0;
    static const char* dir = std::getenv("VALKYRIE_DUMP_DIR");
    if (every <= 0 || dir == nullptr || frame % every != 0) {
        return;
    }
    std::vector<unsigned char> pixels(static_cast<size_t>(g_view_width) * g_view_height * 4, 0);
    glReadPixels(0, 0, g_view_width, g_view_height, kGlRgba, kGlUnsignedByte, pixels.data());
    char path[1024];
    if (std::getenv("VALKYRIE_DUMP_VRAM") != nullptr) {
        std::snprintf(path, sizeof path, "%s/vram_%06d.ppm", dir, frame);
        valkyrie_dump_vram(path);
    }
    std::snprintf(path, sizeof path, "%s/frame_%06d.ppm", dir, frame);
    if (FILE* f = std::fopen(path, "wb"); f != nullptr) {
        const int w = g_view_width / 2, h = g_view_height / 2;
        std::fprintf(f, "P6\n%d %d\n255\n", w, h);
        for (int y = h - 1; y >= 0; --y) {
            for (int x = 0; x < w; ++x) {
                std::fwrite(&pixels[(static_cast<size_t>(y * 2) * g_view_width + x * 2) * 4], 1, 3, f);
            }
        }
        std::fclose(f);
    }
}

// Director::getInstance (ELF 0x73b614); the GLView is at +0xf0 and the EventDispatcher at +0xb0.
constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kEventKeyboardCtor = 0x749f24UL;
constexpr unsigned long kEventDispatcherDispatch = 0x743154UL;

unsigned char* director() {
    return reinterpret_cast<unsigned char* (*)()>(lift_resolve(kDirectorGetInstance))();
}

// Touches go to GLView::handleTouchesBegin/Move/End/Cancel (vtable +0xe0/+0xe8/+0xf8/+0x100), as the
// Cocos2dxRenderer.nativeTouches* JNI entry points do. Coordinates are surface pixels, origin top-left.
void dispatch_touch(int phase, int id, float x, float y) {
    if (phase == 0) valkyrie_pad_nav_touch();  // a real touch hands the menus back to touch input
    // VALKYRIE_TRACE_INPUT=1 logs touch begin/end positions (surface pixels, origin top-left).
    static const bool trace_input = std::getenv("VALKYRIE_TRACE_INPUT") != nullptr;
    if (trace_input && phase != 1) {
        std::fprintf(stderr, "input: touch %s id=%d at (%.0f, %.0f)\n", phase == 0 ? "down" : "up", id, x, y);
    }
    unsigned char* dir = director();
    void* glview = dir != nullptr ? *reinterpret_cast<void**>(dir + 0xf0) : nullptr;
    if (glview == nullptr) {
        return;
    }
    static const unsigned long kSlots[] = {0xe0, 0xe8, 0xf8, 0x100};
    long ids[1] = {id};
    float xs[1] = {x};
    float ys[1] = {y};
    void* slot = reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(glview) + kSlots[phase & 3]);
    using TouchFn = void (*)(void*, int, long*, float*, float*);
    reinterpret_cast<TouchFn>(lift_resolve(*reinterpret_cast<unsigned long*>(slot)))(glview, 1, ids, xs, ys);
}

// Desktop key (cocos2d::EventKeyboard::KeyCode) -> cocos2d::Controller::Key for the PS1 pad, or 0. The Android build
// drives the pad only from touch buttons and game controllers (getKeyboardMask, ELF 0x3d4f24, has no callers), so the
// keyboard goes through the controller path, laid out like getKeyboardMask: arrows / digits 2 4 6 8 = D-pad,
// x z a s = controller A B X Y (A = cross, the default confirm), Return = A, Shift / right Shift = L1 / R1,
// Ctrl / right Ctrl = L2 / R2. The host maps gamepad buttons to these keys (host_window.cpp).
int controller_key_for(int key) {
    switch (key) {
        case 28: case 84: return 1010;   // Up, 8: DPAD_UP
        case 29: case 78: return 1011;   // Down, 2: DPAD_DOWN
        case 26: case 80: return 1012;   // Left, 4: DPAD_LEFT
        case 27: case 82: return 1013;   // Right, 6: DPAD_RIGHT
        case 147: case 10: return 1004;  // x, Return: BUTTON_A
        case 149: return 1005;           // z: BUTTON_B
        case 124: return 1007;           // a: BUTTON_X
        case 142: return 1008;           // s: BUTTON_Y
        case 12: return 1015;            // Shift: LEFT_SHOULDER
        case 13: return 1016;            // right Shift: RIGHT_SHOULDER
        case 22: return 1015;            // PageUp (controller L1 / LB): LEFT_SHOULDER
        case 25: return 1016;            // PageDown (controller R1 / RB): RIGHT_SHOULDER
        case 14: return 1017;            // Ctrl: LEFT_TRIGGER
        case 15: return 1018;            // right Ctrl: RIGHT_TRIGGER
        default: return 0;
    }
}

// Keys are dispatched as cocos2d::EventKeyboard through the Director's EventDispatcher, as GLViewImpl does on
// desktop cocos2d-x (Lib_MultiInput's listener handles BACK), and pad keys also go to VirtualPad's controller path.
// Keyboard/controller navigation of the touch menus (lift/pad_nav_port.cpp): arrows and the left stick move the focus,
// Return / x / controller A confirm, Tab and Shift+Tab step through the buttons in screen order. Returns the
// navigation action for a key, or 0.
int nav_action_for(int key) {
    switch (key) {
        case 28: return 1;            // Up
        case 29: return 2;            // Down
        case 26: return 3;            // Left
        case 27: return 4;            // Right
        case 10: case 147: return 5;  // Return, x (controller A)
        case 8: return 6;             // Tab (Shift+Tab: see dispatch_key)
        case 9: return 7;             // Back tab
        default: return 0;
    }
}

// A tap on a page arrow, released after kArrowTapFrames whatever the button does: the game turns another page every 5
// updates (about 80 ms) while the arrow is touched (CMenuLibVoicePlay::Action, +0xc0 / +0xc8), so touching it for as
// long as L1 / R1 was held turned two pages per press.
constexpr int kArrowTapFrames = 3;
struct ArrowTap { int frames; float x, y; } g_arrow_tap = {};

void begin_arrow_tap(float x, float y) {
    if (g_arrow_tap.frames > 0) return;  // the last tap is still down
    g_arrow_tap = {kArrowTapFrames, x, y};
    dispatch_touch(0, 0, x, y);
}

// Once per frame, before input.
void update_arrow_tap() {
    if (g_arrow_tap.frames > 0 && --g_arrow_tap.frames == 0) dispatch_touch(2, 0, g_arrow_tap.x, g_arrow_tap.y);
}

// True while the field (and battles started from it), the world map or the minimap runs: VirtualPad's pad-control
// flag (+0x15d, VirtualPad::setEnablePadCtrl(0, on), ELF 0x3d7fb8) is set by FieldScene, WldMapScene and MiniMapScene
// init and cleared by the title, camp menu, staff roll, download and logo screens. Those pad scenes take game
// controllers natively on Android (VirtualPad::GameControllerEventStateSend), so their buttons go straight to the pad.
// Menu navigation (focus moving, B as BACK, page arrows) applies only on the other screens.
bool pad_scene_active() {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return false;  // VirtualPad not constructed yet
    return LIFT_DATA_AT(0xb1d4f8 + 0x15d) != 0;
}

void dispatch_key(int key, bool pressed) {
    // Entering a pad scene ends any menu navigation in progress, so no stale focus keeps pressing a touch button.
    static bool was_pad_scene = false;
    const bool pad_scene = pad_scene_active();
    if (pad_scene && !was_pad_scene) valkyrie_pad_nav_touch();
    was_pad_scene = pad_scene;
    // Return / controller Start while a movie plays: a tap in the middle of the screen, as on the phone (it skips
    // movies that can be skipped). The release goes to the same place.
    if (key == 10 || key == 59) {
        static bool as_tap[256] = {};
        if (pressed && valkyrie_movie_playing() && !valkyrie_pad_nav_has_buttons()) {
            as_tap[key] = true;
            dispatch_touch(0, 0, g_view_width / 2.0f, g_view_height / 2.0f);
            return;
        }
        if (!pressed && as_tap[key]) {
            as_tap[key] = false;
            dispatch_touch(2, 0, g_view_width / 2.0f, g_view_height / 2.0f);
            return;
        }
    }
    // Back (controller B / z, Escape / Backspace) while a movie plays: a tap in the middle of the screen too, so it
    // does what a tap does (the Movie Gallery's movies end on a tap) instead of reaching the menu underneath.
    if (key == 149 || key == 6) {
        static bool as_tap[256] = {};
        if (pressed && valkyrie_movie_playing()) {
            as_tap[key] = true;
            dispatch_touch(0, 0, g_view_width / 2.0f, g_view_height / 2.0f);
            return;
        }
        if (!pressed && as_tap[key]) {
            as_tap[key] = false;
            dispatch_touch(2, 0, g_view_width / 2.0f, g_view_height / 2.0f);
            return;
        }
    }
    // PageUp / PageDown (controller L1 / R1) on a screen with floating previous / next page arrows at its sides (the
    // Voice Collection play page): one short tap on the arrow, however long the button is held. Elsewhere they are the
    // pad's L1 / R1.
    if (key == 22 || key == 25) {
        static bool tapped[2] = {};
        const int i = key == 25;
        float x = 0, y = 0;
        if (pressed && !pad_scene && valkyrie_pad_nav_side_arrow(i ? 1 : -1, 1280, 720, &x, &y)) {
            // The arrow is placed in the 1280x720 game area, which sits at gameViewOffsetX / gameViewOffsetYForRev
            // (from the top) of the layout: to surface pixels.
            const auto f32 = [](unsigned long vaddr) { return *reinterpret_cast<const float*>(&LIFT_DATA_AT(vaddr)); };
            tapped[i] = true;
            begin_arrow_tap((x + f32(0xb1bfb8)) * g_view_scale, (y + f32(0xb1bfc0)) * g_view_scale);
            return;
        }
        if (!pressed && tapped[i]) {
            tapped[i] = false;
            return;
        }
    }
    // Controller B (the east button: Xbox B, PlayStation circle, Nintendo A) and z cancel in the touch menus: sent as
    // BACK, like Escape / Backspace. In pad scenes (field, battle) and screens without touch buttons they stay the pad's
    // B button.
    if (key == 149) {
        static bool as_back = false;
        if (pressed) as_back = !pad_scene && valkyrie_pad_nav_has_buttons();
        if (as_back) {
            if (!pressed) as_back = false;
            dispatch_key(6, pressed);
            return;
        }
    }
    static bool shift_down = false;
    if (key == 12 || key == 13) shift_down = pressed;
    if (const int nav = nav_action_for(key)) {
        // While the screen has touchable buttons, navigation keys move the focus instead of reaching the pad.
        const int action = (key == 8 && shift_down) ? 7 : nav;
        static bool consumed[256] = {};
        // Up / Down (arrow keys, D-pad, left stick) scroll a page of pictures such as a Tips page.
        if (nav == 1 || nav == 2) {
            static bool scrolling[3] = {};
            const int dir = nav == 1 ? -1 : 1;
            if (pressed && !pad_scene && valkyrie_scroll_page_press(dir)) {
                scrolling[nav] = true;
                return;
            }
            if (!pressed && scrolling[nav]) {
                scrolling[nav] = false;
                valkyrie_scroll_page_release(dir);
                return;
            }
        }
        if (pressed && !pad_scene && valkyrie_pad_nav_action(action)) {
            consumed[key & 0xff] = true;
            return;
        }
        if (!pressed && consumed[key & 0xff]) {
            consumed[key & 0xff] = false;
            valkyrie_pad_nav_key_up(action);
            return;
        }
    }
    if (const int controller_key = controller_key_for(key)) {
        valkyrie_virtual_pad_controller_key(controller_key, pressed);
    }
    unsigned char* dir = director();
    void* dispatcher = dir != nullptr ? *reinterpret_cast<void**>(dir + 0xb0) : nullptr;
    if (dispatcher == nullptr) {
        return;
    }
    alignas(16) unsigned char event[0x40] = {};
    reinterpret_cast<void (*)(void*, int, bool)>(lift_resolve(kEventKeyboardCtor))(event, key, pressed);
    reinterpret_cast<void (*)(void*, void*)>(lift_resolve(kEventDispatcherDispatch))(dispatcher, event);
}

// Scripted input for headless testing: VALKYRIE_INPUT="<frame>:tap:<x>,<y>;<frame>:key:<keycode>;...". A tap begins at
// <frame> and ends 6 frames later at the same point; a key is pressed at <frame> and released 6 frames later.
struct ScriptedInput {
    int frame;
    bool is_key;
    bool is_wheel;  // <frame>:wheel:<notches>,<y>: the mouse wheel turned at mid-screen, height y, positive = down
    bool is_stick;  // <frame>:stick:<notches>,<frames>: the right stick held, giving <notches> each frame for <frames>
    int key;
    float x, y;
};

std::vector<ScriptedInput> scripted_input_from_env() {
    std::vector<ScriptedInput> out;
    const char* env = std::getenv("VALKYRIE_INPUT");
    if (env == nullptr) {
        return out;
    }
    std::string spec(env);
    size_t pos = 0;
    while (pos < spec.size()) {
        size_t end = spec.find(';', pos);
        if (end == std::string::npos) {
            end = spec.size();
        }
        const std::string item = spec.substr(pos, end - pos);
        ScriptedInput in{};
        char kind[8] = {};
        if (std::sscanf(item.c_str(), "%d:%7[a-z]:%f,%f", &in.frame, kind, &in.x, &in.y) >= 3) {
            in.is_key = std::string(kind) == "key";
            in.is_wheel = std::string(kind) == "wheel";
            in.is_stick = std::string(kind) == "stick";
            in.key = static_cast<int>(in.x);
            out.push_back(in);
        } else {
            std::fprintf(stderr, "VALKYRIE_INPUT: cannot parse '%s'\n", item.c_str());
        }
        pos = end + 1;
    }
    return out;
}

// Debug: VALKYRIE_DUMP_SCENE=<frame> prints the running scene's node tree at that frame: depth, vtable vaddr (resolve
// with analysis/elf_symbols.txt; it is the address point, vtable symbol + 0x10), local / global z-order, isVisible,
// getPosition, opacity / displayed opacity (+0x1f1 / +0x1f0), and child count. Node virtuals: getLocalZOrder +0x30, getGlobalZOrder +0x48, getPosition +0xa8,
// isVisible +0x168, getChildren +0x230.
void dump_node(unsigned char* node, int depth) {
    if (node == nullptr || depth > 12) {
        return;
    }
    const unsigned long vptr = *reinterpret_cast<unsigned long*>(node);
    auto slot = [&](unsigned long off) { return lift_resolve(*reinterpret_cast<unsigned long*>(vptr + off)); };
    const int z = reinterpret_cast<int (*)(void*)>(slot(0x30))(node);
    const float gz = reinterpret_cast<float (*)(void*)>(slot(0x48))(node);
    const float* pos = reinterpret_cast<const float* (*)(void*)>(slot(0xa8))(node);
    const bool visible = (reinterpret_cast<long (*)(void*)>(slot(0x168))(node) & 1) != 0;
    auto* children = reinterpret_cast<unsigned char***>(reinterpret_cast<void* (*)(void*)>(slot(0x230))(node));
    const long count = (children[1] - children[0]);
    const unsigned long vtable = vptr - reinterpret_cast<unsigned long>(lift_data_base) + 0x2d8820UL;
    std::fprintf(stderr, "scene: %*s%p vt=0x%lx z=%d gz=%.1f vis=%d pos=(%.1f,%.1f) opacity=%d/%d children=%ld\n",
                 depth * 2, "", static_cast<void*>(node), vtable, z, gz, visible, pos[0], pos[1], node[0x1f1], node[0x1f0],
                 count);
    if (vtable == 0xa7ac58UL) {  // ss::CustomSprite: shader flag +0x4e0, u_alpha +0x4e4
        std::fprintf(stderr, "scene: %*s  ss shader=%d u_alpha=%.3f\n", depth * 2, "", node[0x4e0],
                     *reinterpret_cast<float*>(node + 0x4e4));
    }
    for (long i = 0; i < count; ++i) {
        dump_node(children[0][i], depth + 1);
    }
}

void run_scripted_input(const std::vector<ScriptedInput>& script, int frame) {
    constexpr int kHoldFrames = 6;
    for (const ScriptedInput& in : script) {
        if (in.is_stick) {
            if (frame >= in.frame && frame < in.frame + static_cast<int>(in.y)) valkyrie_scroll_stick(in.x);
            continue;
        }
        const int hold = in.is_key && in.y > 0 ? static_cast<int>(in.y) : kHoldFrames;  // <frame>:key:<code>,<frames>
        const bool down = frame == in.frame;
        const bool up = frame == in.frame + hold;
        if (!down && !up) {
            continue;
        }
        std::fprintf(stderr, "scripted input: frame %d %s %s\n", frame + 1, in.is_key ? "key" : "tap",
                     down ? "down" : "up");
        if (in.is_wheel) {
            if (down) valkyrie_scroll_wheel(0.5f, in.y * g_view_scale / g_view_height, in.x);
        } else if (in.is_key) {
            dispatch_key(in.key, down);
        } else {
            dispatch_touch(down ? 0 : 2, 0, in.x * g_view_scale, in.y * g_view_scale);  // script: design units
        }
    }
}

bool windowed_from_args(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--window") {
            return true;
        }
    }
    const char* env = std::getenv("VALKYRIE_WINDOW");
    return env != nullptr && *env != '\0' && *env != '0';
}

}  // namespace

// TEMP-DEBUG: backtrace on crash while bringing up the input layer. Remove before finishing.
#include <execinfo.h>
#include <csignal>
#include <unistd.h>
#include <dlfcn.h>
#include <sys/ucontext.h>
static void temp_debug_crash(int sig, siginfo_t* info, void* ctx) {
    auto* uc = static_cast<ucontext_t*>(ctx);
    std::fprintf(stderr, "TEMP crash: sig=%d addr=%p pc=%p lr=%p\n", sig, info->si_addr,
                 (void*)uc->uc_mcontext->__ss.__pc, (void*)uc->uc_mcontext->__ss.__lr);
    for (int i = 0; i < 29; ++i) std::fprintf(stderr, "  x%d=%#llx%s", i, uc->uc_mcontext->__ss.__x[i], (i % 4 == 3) ? "\n" : "");
    std::fprintf(stderr, "\n");
    Dl_info di;
    if (dladdr((void*)uc->uc_mcontext->__ss.__pc, &di) && di.dli_sname)
        std::fprintf(stderr, "  pc sym=%s + %ld\n", di.dli_sname, (long)((char*)uc->uc_mcontext->__ss.__pc - (char*)di.dli_saddr));
    if (dladdr((void*)uc->uc_mcontext->__ss.__lr, &di) && di.dli_sname)
        std::fprintf(stderr, "  lr sym=%s + %ld\n", di.dli_sname, (long)((char*)uc->uc_mcontext->__ss.__lr - (char*)di.dli_saddr));
    void* frames[64];
    int n = backtrace(frames, 64);
    backtrace_symbols_fd(frames, n, STDERR_FILENO);
    _exit(128 + sig);
}

// Disc images dropped on the window: the PS1 sound import runs on a worker thread (it takes about a minute) and the
// window title reports it; the sounds are used as soon as it ends.
std::mutex g_ps1_mu;
std::string g_ps1_status;      // title suffix to show, set by the worker
bool g_ps1_status_new = false;
std::atomic<bool> g_ps1_running{false};

void set_ps1_status(const std::string& status) {
    std::lock_guard<std::mutex> lock(g_ps1_mu);
    g_ps1_status = status;
    g_ps1_status_new = true;
}

void on_files_dropped(const std::vector<std::string>& paths) {
    if (g_ps1_running.exchange(true)) return;  // one import at a time
    set_ps1_status("importing PS1 sound effects...");
    std::thread([paths] {
        const std::string cache = valkyrie::ps1::default_cache_path();
        const valkyrie::ps1::ImportStats st = valkyrie::ps1::import_sounds(
            paths, std::string(VALKYRIE_ASSET_ROOT) + "/soundData.cpk", cache,
            [](const std::string& line) { std::fprintf(stderr, "[ps1] %s\n", line.c_str()); });
        if (!st.error.empty()) {
            std::fprintf(stderr, "[ps1] import failed: %s\n", st.error.c_str());
            set_ps1_status("PS1 sound import failed: " + st.error);
        } else {
            valkyrie::ps1::load_cache(cache);
            std::fprintf(stderr, "[ps1] %d imported, %d left as they are\n", st.replaced, st.rejected);
            set_ps1_status(std::to_string(st.replaced) + " PS1 sound effects imported");
        }
        g_ps1_running = false;
    }).detach();
}

// F9: PS1 sound effects on / off, to compare with the Android ones.
void on_toggle_ps1_sounds() {
    if (valkyrie::ps1::cached_count() == 0) {
        set_ps1_status("no PS1 sound effects imported (drop your PS1 disc images on this window)");
        return;
    }
    set_ps1_status(valkyrie::ps1::toggle_enabled() ? "PS1 sound effects on" : "PS1 sound effects off (Android ones)");
}

// Shows the import's status in the window title for a while (main thread, once per frame).
void update_ps1_title(bool windowed) {
    static int clear_in = 0;
    std::string status;
    {
        std::lock_guard<std::mutex> lock(g_ps1_mu);
        if (g_ps1_status_new) {
            status = g_ps1_status;
            g_ps1_status_new = false;
        }
    }
    if (!windowed) return;
    if (!status.empty()) {
        host_window_set_title(("Valkyrie Profile: Lenneth - " + status).c_str());
        clear_in = g_ps1_running ? 0 : 60 * 8;
    } else if (clear_in > 0 && --clear_in == 0) {
        host_window_set_title("Valkyrie Profile: Lenneth");
    }
}

// --import-ps1 <disc image>...: reads the sound effects from the player's own PS1 discs (.cue / .bin / .iso, one or
// both discs) into the save folder's cache, which the mixer then plays in place of the Android release's HCA files
// (ps1/ps1_sounds.h). Prints a summary; returns the process exit code.
int run_ps1_import(const std::vector<std::string>& images) {
    if (images.empty()) {
        std::fprintf(stderr, "usage: valkyrie_game --import-ps1 <disc 1 image> [<disc 2 image>]\n"
                             "  images: .cue (with its .bin), .bin or .iso of Valkyrie Profile (PS1)\n");
        return 2;
    }
    const std::string cache = valkyrie::ps1::default_cache_path();
    const valkyrie::ps1::ImportStats st = valkyrie::ps1::import_sounds(
        images, std::string(VALKYRIE_ASSET_ROOT) + "/soundData.cpk", cache,
        [](const std::string& line) { std::fprintf(stderr, "[ps1] %s\n", line.c_str()); });
    if (!st.error.empty()) {
        std::fprintf(stderr, "[ps1] import failed: %s\n", st.error.c_str());
        return 1;
    }
    std::fprintf(stderr,
                 "[ps1] %d sounds come from PS1 files; %d found on these discs; %d imported, %d left as they are "
                 "(they differ from the PS1 original)\n[ps1] saved to %s\n",
                 st.pairs, st.found, st.replaced, st.rejected, cache.c_str());
    return 0;
}

int main(int argc, char** argv) {
    // Run the crash handler on its own stack so a stack overflow (runaway recursion in lifted code) still reports.
    static unsigned char crash_stack[1 << 18];
    stack_t alt{};
    alt.ss_sp = crash_stack;
    alt.ss_size = sizeof(crash_stack);
    sigaltstack(&alt, nullptr);
    struct sigaction sa{};
    sa.sa_sigaction = temp_debug_crash;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, nullptr);
    sigaction(SIGBUS, &sa, nullptr);
    sigaction(SIGILL, &sa, nullptr);
    sigaction(SIGTRAP, &sa, nullptr);
    sigaction(SIGABRT, &sa, nullptr);

    // host_symbols.cpp (auto-generated by lift_boot.py's PLT-import scan) mis-binds vaddr 0x3214d4
    // to the host libc exit() function: the generator matched by the short demangled name "exit",
    // but that address is actually the real, defined DownloadScene::exit() (a trivial no-op; see
    // analysis/cpk_decomp/0x4214d4.c), not an external import. Left as-is, the scene-manager's
    // "scene end" virtual call would invoke host exit() with a garbage status code instead of
    // returning. Overriding here (after all static initializers, including host_symbols.cpp's,
    // have run) guarantees this wins regardless of translation-unit init order.
    lift_fn_table()[0x3214d4UL] = reinterpret_cast<void*>(+[](void*) {});
    // Same mis-binding for bootpspScene::exit() at 0x31933c (analysis/t9_decomp/0x41933c.c is just `return;`). Without
    // this the scene switch from the logo scene to the title scene called exit() with a garbage status (rc=48).
    lift_fn_table()[0x31933cUL] = reinterpret_cast<void*>(+[](void*) {});

    const bool windowed = windowed_from_args(argc, argv);
    const char* image_path = LIFT_DATA_IMAGE_PATH;
    std::vector<std::string> ps1_images;  // --import-ps1 <disc image>...: import the PS1 sound effects, then exit
    bool import_ps1 = false;
    std::string aspect;      // --aspect <auto|W:H>: this run only; empty = the saved choice
    std::string resolution;  // --resolution <height>: likewise
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (import_ps1) {
            ps1_images.push_back(arg);
        } else if (arg == "--import-ps1") {
            import_ps1 = true;
        } else if (arg == "--aspect" && i + 1 < argc) {
            aspect = argv[++i];
        } else if (arg.rfind("--aspect=", 0) == 0) {
            aspect = arg.substr(9);
        } else if (arg == "--resolution" && i + 1 < argc) {
            resolution = argv[++i];
        } else if (arg.rfind("--resolution=", 0) == 0) {
            resolution = arg.substr(13);
        } else if (arg != "--window") {
            image_path = argv[i];
        }
    }
    HostViewSize view;
    if (!host_view_size(aspect, resolution, windowed, &view)) {
        return 2;
    }
    g_view_width = view.surface_w;
    g_view_height = view.surface_h;
    g_view_scale = static_cast<float>(view.surface_h) / view.layout_h;
    if (lift_data_load(image_path) != 0) {
        std::fprintf(stderr, "failed to load data image: %s\n", image_path);
        return 1;
    }
    std::fprintf(stderr, "data image loaded: %s\n", image_path);
    if (import_ps1) {
        return run_ps1_import(ps1_images);
    }

    void* native_window = nullptr;
    if (windowed && !host_window_open("Valkyrie Profile: Lenneth", view, &native_window)) {
        return 1;
    }
    if (!create_context(native_window)) {
        return 1;
    }

    // Stands in for the loader running .init_array's InitVarsMgr registrations (lift/initvars_registry_port.cpp).
    // The loader's .init_array: the static initialisers (strings, maps, engine constants), then the InitVars modules.
    lift_run_static_inits();
    lift_register_initvars();

    JavaVM vm{};
    std::fprintf(stderr, "running JNI_OnLoad\n");
    JNI_OnLoad(&vm, nullptr);
    std::fprintf(stderr, "JNI_OnLoad returned\n");

    // Stands in for Java_..._nativeSetContext, which needs a JNIEnv this host does not have. The
    // asset shim ignores the manager pointer and reads files from VALKYRIE_ASSET_ROOT.
    static char asset_manager_placeholder;
    lift_file_utils_set_asset_manager(&asset_manager_placeholder);

    using NativeInitFn = void (*)(void*, void*, int, int);
    using NativeRenderFn = void (*)();
    lifted_body<NativeInitFn>(kNativeInitVaddr)(nullptr, nullptr, g_view_width, g_view_height);
    std::fprintf(stderr, "nativeInit returned\n");

    auto native_render = lifted_body<NativeRenderFn>(kNativeRenderVaddr);
    std::set_terminate([]() {
        if (auto ex = std::current_exception()) {
            try { std::rethrow_exception(ex); }
            catch (const std::exception& e) { std::fprintf(stderr, "TERMINATE: %s\n", e.what()); }
            catch (...) { std::fprintf(stderr, "TERMINATE: non-std exception\n"); }
        }
        void* bt[64];
        int n = backtrace(bt, 64);
        backtrace_symbols_fd(bt, n, 2);
        std::abort();
    });
    // Headless runs VALKYRIE_FRAMES frames and reports the framebuffer. Windowed runs until the window closes (or
    // VALKYRIE_FRAMES, if set), presenting each frame. Both are paced to 60 Hz: the game logic is frame-based.
    const char* frames_env = std::getenv("VALKYRIE_FRAMES");
    const int frame_count = windowed && (frames_env == nullptr || *frames_env == '\0') ? -1 : frame_count_from_env();
    const HostInputSink sink{dispatch_touch, dispatch_key, valkyrie_scroll_wheel, valkyrie_scroll_stick, on_files_dropped,
                            on_toggle_ps1_sounds};
    const std::vector<ScriptedInput> script = scripted_input_from_env();
    using Clock = std::chrono::steady_clock;
    auto next_frame = Clock::now();
    for (int frame = 0; frame_count < 0 || frame < frame_count; ++frame) {
        update_arrow_tap();
        if (windowed && !host_window_pump(sink)) {
            break;
        }
        run_scripted_input(script, frame);
        update_ps1_title(windowed);
        if (const char* dump = std::getenv("VALKYRIE_DUMP_SCENE"); dump != nullptr && std::atoi(dump) == frame + 1) {
            unsigned char* dir = director();
            dump_node(dir != nullptr ? *reinterpret_cast<unsigned char**>(dir + 0x140) : nullptr, 0);
        }
        native_render();
        dump_periodic_frame(frame + 1);
        valkyrie_scroll_frame();
        valkyrie_movie_frame();
        if (valkyrie_app_terminate_requested()) {
            break;  // "Close the app?" -> Yes (lift/app_terminate_port.cpp)
        }
        if (windowed) {
            eglSwapBuffers(g_display, g_surface);
        } else {
            std::fprintf(stderr, "frame %d rendered\n", frame + 1);
        }
        next_frame += std::chrono::microseconds(1000000 / 60);
        const auto now = Clock::now();
        if (next_frame > now) {
            std::this_thread::sleep_until(next_frame);
        } else if (now - next_frame > std::chrono::milliseconds(100)) {
            next_frame = now;  // fell behind (breakpoint, load stall): do not try to catch up
        }
    }
    if (windowed) {
        host_window_close();
    } else {
        report_frame_pixels();
    }
    return 0;
}
