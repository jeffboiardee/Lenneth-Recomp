// Boot entry for the lifted libMyGame code. It loads the data image, creates an offscreen ANGLE GLES 2.0
// context, runs the hand-ported JNI_OnLoad, then drives the lifted Java_..._nativeInit and nativeRender
// entry points the way the Android renderer thread does.


#include <algorithm>
#include <cstring>
#include <cmath>
#include <mutex>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <cstdlib>
#include <exception>
#include <string>
#include <thread>
#include <vector>
#include <sys/stat.h>

#include <jni.h>

#include "data_image.h"
#include "fn_table.h"
#include "frame_pacer.h"
#include "game_data.h"
#include "host_window.h"
#include "native_port/movie/video_import.h"
#include "native_port/ps1/ps1_import.h"
#include "native_port/ps1/ps1_sounds.h"
#include "native_port/ps1/vp_disc.h"
#include "user_paths.h"
#include "native_port/audio/custom_ost.h"
#include "native_port/audio/sound_mixer.h"
#include "native_port/src/ff_icon.h"
#include "native_port/lift/cpk_archive.h"
#include "native_port/movie/movie_audio.h"
#ifdef __APPLE__
#include <mach/mach.h>
#include <malloc/malloc.h>
// Objective-C autorelease pools from C++: Metal (under ANGLE) and Cocoa autorelease per-frame objects (drawables,
// command buffers); without a pool drained each frame on this thread they would pile up for the whole session.
extern "C" void* objc_autoreleasePoolPush(void);
extern "C" void objc_autoreleasePoolPop(void* pool);
struct FrameAutoreleasePool {
    void* pool = objc_autoreleasePoolPush();
    ~FrameAutoreleasePool() { objc_autoreleasePoolPop(pool); }
};
#endif

// lift/virtual_pad_update_port.cpp: feeds a cocos2d::Controller::Key press/release into the PS1 pad.
void valkyrie_virtual_pad_controller_key(int key, bool pressed);
void valkyrie_virtual_pad_axis(int axis, float value);
bool valkyrie_pad_nav_action(int action);
void valkyrie_pad_nav_key_up(int action);
bool valkyrie_pad_nav_has_buttons();
void valkyrie_pad_nav_set_controller(bool on);
void valkyrie_pad_nav_set_auto_focus(bool on);
bool valkyrie_pad_nav_long_tap();
void valkyrie_pad_nav_input_from_controller(bool controller);
void valkyrie_pad_nav_set_onscreen_only(bool on);
bool valkyrie_pad_nav_side_arrow(int side, int view_w, int view_h, float *x, float *y);
bool valkyrie_pad_nav_tab(int side, int view_w, float *x, float *y);
bool valkyrie_pad_nav_sound_arrow(int side, float *x, float *y);  // lift/pad_nav_port.cpp: Sound Mode track arrows
bool valkyrie_pad_nav_corner_button(int view_w, int view_h, float* x, float* y);
void valkyrie_scroll_wheel(float x, float y, float notches);
void valkyrie_scroll_stick(float notches);
bool valkyrie_scroll_page_press(int dir);
void valkyrie_scroll_page_release(int dir);
bool valkyrie_app_terminate_requested();
void valkyrie_scroll_frame();
void valkyrie_movie_frame(int ticks);
bool valkyrie_movie_playing();
void valkyrie_pad_nav_touch();
void valkyrie_pad_nav_menu_opened();
void valkyrie_field_select_new_frame();
void valkyrie_speed_notice(int level);  // lift/achievement_notice_port.cpp
void valkyrie_settings_frame();  // lift/vp_settings_game_port.cpp: vp-settings.ini write-back
bool vp_settings_bool(const char* path, bool* out);  // src/vp_settings.h
bool vp_settings_int(const char* path, int* out);
bool valkyrie_cheat_win_battle();  // lift/vp_settings_game_port.cpp: the win button (cheats.win_battle), in a battle
bool valkyrie_settings_pages_turn(int dir);  // lift/camp_settings_menu_port.cpp: false when no settings page is open
bool valkyrie_save_pages_turn(int dir);  // lift/save_pages_port.cpp: false when no Load / Save screen is open
bool valkyrie_item_sort_cycle();         // lift/item_sort_port.cpp: false when Use Item is not open
bool valkyrie_field_select_open();

// Hand port in native_port/lift/jni_onload.cpp.
extern "C" jint JNI_OnLoad(JavaVM* vm, void* reserved);
// Lifted FileUtilsAndroid::setassetmanager; native_port/lift/file_utils_path_port.cpp.
void lift_file_utils_set_asset_manager(void* manager);
void lift_register_initvars();
void lift_run_static_inits();
void lift_run_mixed_static_inits();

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
EGLDisplay eglGetDisplay(void* native);
EGLDisplay eglGetCurrentDisplay(void);
EGLSurface eglGetCurrentSurface(EGLint which);

void glViewport(int x, int y, int w, int h);
void glClearColor(float r, float g, float b, float a);
void glClear(unsigned int mask);
void glFinish(void);
void glReadPixels(int x, int y, int w, int h, unsigned int format, unsigned int type, void* pixels);
}

bool valkyrie_tap_to_run();  // lift/settings_menu_port.cpp: options.tap_to_run

namespace {

constexpr EGLenum kEglPlatformAngle = 0x3202;
constexpr EGLAttrib kEglPlatformAngleType = 0x3203;
constexpr EGLAttrib kEglPlatformAngleTypeMetal = 0x3489;
constexpr EGLAttrib kEglPlatformAngleTypeD3D11 = 0x3208;
constexpr EGLint kEglFixedSizeAngle = 0x3201;
constexpr EGLint kEglTrue = 1;
#if defined(_WIN32)
constexpr EGLAttrib kEglPlatformType = kEglPlatformAngleTypeD3D11;
#else
constexpr EGLAttrib kEglPlatformType = kEglPlatformAngleTypeMetal;
#endif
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

// Creates the ANGLE GLES 2.0 context on a pbuffer (headless) or on the window's native handle. Linux uses the system
// EGL (Mesa or the GPU vendor's): SDL makes the window's context (host_window_open), headless runs a pbuffer on Mesa's
// surfaceless display.
bool create_context(void* native_window) {
#if defined(__linux__)
    if (native_window != nullptr) {
        constexpr EGLint kEglDraw = 0x3059;
        EGLDisplay current = eglGetCurrentDisplay();
        EGLSurface current_surface = eglGetCurrentSurface(kEglDraw);
        if (current == nullptr || current_surface == nullptr) {
            std::fprintf(stderr, "no current EGL context from SDL\n");
            return false;
        }
        g_display = current;
        g_surface = current_surface;
        eglSwapInterval(current, 1);
        std::fprintf(stderr, "GLES 2.0 context ready (system EGL, window)\n");
        return true;
    }
    constexpr EGLenum kEglPlatformSurfacelessMesa = 0x31DD;
    EGLDisplay display = eglGetPlatformDisplay(kEglPlatformSurfacelessMesa, nullptr, nullptr);
    if (display == nullptr) display = eglGetDisplay(nullptr);
#else
    const EGLAttrib display_attribs[] = {
        kEglPlatformAngleType, kEglPlatformType,
        kEglPlatformAngleDeviceType, kEglPlatformAngleDeviceTypeHardware,
        kEglNone,
    };
    EGLDisplay display = eglGetPlatformDisplay(kEglPlatformAngle, nullptr, display_attribs);
#endif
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
#if defined(_WIN32)
    // The surface keeps the internal resolution; the picture window stretches it (fit_picture in src/host_window.cpp).
    const EGLint window_attribs[] = {kEglFixedSizeAngle, kEglTrue, kEglWidth, g_view_width, kEglHeight, g_view_height,
                                     kEglNone};
#else
    const EGLint* window_attribs = nullptr;
#endif
    EGLSurface surface = native_window != nullptr ? eglCreateWindowSurface(display, config, native_window, window_attribs)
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
// so one headless run shows a whole scene sequence. VALKYRIE_DUMP_FROM=<frame>: none before that frame.
// VALKYRIE_DUMP_FULL=1 writes them at full size instead (screenshots, filter comparisons).
extern "C" void valkyrie_dump_vram(const char *path);
// VALKYRIE_DUMP_VRAM=1 also writes the emulated PS1 VRAM as vram_<n>.ppm at each of those frames.
void dump_periodic_frame(int frame) {
    static const int every = std::getenv("VALKYRIE_DUMP_EVERY") ? std::atoi(std::getenv("VALKYRIE_DUMP_EVERY")) : 0;
    static const char* dir = std::getenv("VALKYRIE_DUMP_DIR");
    static const int from = std::getenv("VALKYRIE_DUMP_FROM") ? std::atoi(std::getenv("VALKYRIE_DUMP_FROM")) : 0;
    if (every <= 0 || dir == nullptr || frame % every != 0 || frame < from) {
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
        static const int step = std::getenv("VALKYRIE_DUMP_FULL") != nullptr ? 1 : 2;
        const int w = g_view_width / step, h = g_view_height / step;
        std::fprintf(f, "P6\n%d %d\n255\n", w, h);
        for (int y = h - 1; y >= 0; --y) {
            for (int x = 0; x < w; ++x) {
                std::fwrite(&pixels[(static_cast<size_t>(y * step) * g_view_width + x * step) * 4], 1, 3, f);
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
bool fast_forward_icon_touch(int phase, int id, float x, float y);  // below, with fast-forward

void dispatch_touch(int phase, int id, float x, float y) {
    if (fast_forward_icon_touch(phase, id, x, y)) return;  // the game never sees it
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

// VirtualPad pad mode (+0x150, VirtualPad::setPadMode / GControlPad::_setMode): 4 / 5 while walking in a town,
// dungeon or field, 9 / 11 on the world map (WldMap::SeqStartButtonWait / MainSeq), 8 on the map screen
// (MiniMapScene), 0 in battle and cutscenes, 1 during field messages. World map free movement was also seen in mode 3
// (2026-12-24), so the world map is told by its scene (valkyrie_world_map_running), not by the mode.
int pad_mode() {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return -1;
    return *reinterpret_cast<int*>(&LIFT_DATA_AT(0xb1d4f8 + 0x150));
}

}  // namespace
void valkyrie_ps1_texture_filter_install();  // lift/ps1_texture_filter_port.cpp
extern int valkyrie_pacing_last_ticks;   // lift/lib_scene_manager_update_port.cpp
extern bool valkyrie_world_map_running;  // lift/lib_scene_manager_update_port.cpp
extern float valkyrie_pacing_last_dt;
extern double valkyrie_fast_forward_ticks;  // lift/lib_scene_manager_update_port.cpp
extern bool valkyrie_frame_skip_allowed;
namespace {

// xpLibgpu::VSync(-1)'s counter (VPGlobalManager +0x38), which PS1 code reads to time itself.
unsigned vpg_vsync_counter() {
    const auto* vpg = *reinterpret_cast<const unsigned char* const*>(&LIFT_DATA_AT(0xac0fd0));
    return vpg != nullptr ? *reinterpret_cast<const unsigned*>(vpg + 0x38) : 0u;
}

// VALKYRIE_TRACE_PACING=1: one line per loop iteration on stderr: the frame's start time, its work (update + draw)
// and swap times, the director's animation interval, the logic ticks Lib_SceneManager::update ran and its dt, the
// sleep asked for and the time actually slept, the pad mode (-1 outside pad scenes; 1-7 field, 9 / 11 world map), the
// PS1 vsync counter, and in a window the display refreshes per frame the pacer locked to (0 = not locked).
void trace_pacing(int frame, std::chrono::steady_clock::time_point start, std::chrono::steady_clock::time_point before_swap,
                  std::chrono::steady_clock::time_point after_swap, std::chrono::steady_clock::time_point sleep_from,
                  std::chrono::steady_clock::time_point sleep_target, long period_us, int refreshes) {
    static const bool on = std::getenv("VALKYRIE_TRACE_PACING") != nullptr;
    if (!on) return;
    using us = std::chrono::microseconds;
    static const auto t0 = start;
    const auto now = std::chrono::steady_clock::now();
    const auto d = [](auto a, auto b) { return static_cast<long>(std::chrono::duration_cast<us>(a - b).count()); };
    const unsigned char* dir = director();
    const float interval = dir != nullptr ? *reinterpret_cast<const float*>(dir + 0x100) : 0.0f;
    std::fprintf(stderr,
                 "pacing f=%d t=%ld work=%ld swap=%ld interval=%ld period=%ld ticks=%d dt=%ld sleep_req=%ld sleep_act=%ld "
                 "mode=%d vsync=%u refreshes=%d\n",
                 frame, d(start, t0), d(before_swap, start), d(after_swap, before_swap),
                 static_cast<long>(interval * 1e6f), period_us, valkyrie_pacing_last_ticks,
                 static_cast<long>(valkyrie_pacing_last_dt * 1e6f), std::max(0L, d(sleep_target, sleep_from)),
                 d(now, sleep_from), pad_scene_active() ? pad_mode() : -1, vpg_vsync_counter(), refreshes);
}

// True in the field (towns, dungeons) and on the world map, where R1 opens the camp menu: every pad scene but battles
// and cutscenes (pad mode 0) and the map screen (8). Field modes seen: 1, 4, 5; world map: 9, 11.
bool camp_toggle_mode() {
    if (!pad_scene_active()) return false;
    const int mode = pad_mode();
    return mode > 0 && mode != 8;
}

// Keyboard / controller activity, for fading out the on-screen pad buttons (update_pad_button_fade).
int g_frame_no = 0;
int g_pad_input_frame = -100000;
int g_any_input_frame = 0;  // any key, stick or touch / click (update_top_button_fade)
bool g_pad_touch_override = false;  // a touch / click shows the pad buttons until the next key or stick input
// The last input came from a game controller (button or stick), not the keyboard or mouse: the field's on-screen
// buttons then stay hidden (update_top_button_fade, update_pad_button_fade). VALKYRIE_FAKE_CONTROLLER=1 starts so.
bool g_controller_mode = std::getenv("VALKYRIE_FAKE_CONTROLLER") != nullptr;

// Skip button (the VirtualPad button at the top right of the field, shown when a scene can be skipped): its centre in
// 1280x720 game coordinates while it is displayed. PAD_BUTTONs (vector at VirtualPad +0xd8/+0xe0) start with their
// StInfoSSAE: +0x3c / +0x40 position (y from the top), +0xa1 displayed. Camp sits below it at y 134.
bool skip_button_pos(float* x, float* y) {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return false;
    unsigned char** b = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xd8));
    unsigned char** e = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xe0));
    for (; b != nullptr && b < e; ++b) {
        unsigned char* ssae = *b != nullptr ? *reinterpret_cast<unsigned char**>(*b) : nullptr;
        if (ssae == nullptr) continue;  // its +0xa1 display flag stays 0: the label is drawn separately
        const float px = *reinterpret_cast<float*>(ssae + 0x3c), py = *reinterpret_cast<float*>(ssae + 0x40);
        if (px > 1100.0f && py < 100.0f) {
            *x = px;
            *y = py;
            return true;
        }
    }
    return false;
}

// CVPDataBase (s_pInstance at 0xb23d48): +0xa1c asks CBackConsol::BackMessageMain to close the text log (what its
// return button does); +0xa1a is set while the Log button can be used.
unsigned char* vp_database() {
    return *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xb23d48));
}
// The text log is open while Field::pBackConsol (0xc48d88) exists in state 1 (+0xbf4: 0 opening, 1 shown, 2 closing).
bool text_log_open() {
    unsigned char* bc = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xc48d88));
    return vp_database() != nullptr && pad_scene_active() && bc != nullptr && *reinterpret_cast<int*>(bc + 0xbf4) == 1;
}

// Battle UI (CMenuBattleMain, CMenuManager::s_pInstance at 0xb23fa0, +0x10 while a battle runs; +0x34 set in battle).
// Its command buttons already answer the pad on Android (CMenuBattleMain::control, ELF 0x350c04: CJoyPad::IsTrig
// 8 = L1 change target, 9 = R1 menu, 11 = R2 auto). The Classic / Simple switch (+0xb8) has no pad binding: a touch
// flips +0x1f4 and copies it into the four attack buttons and itself (+0x184, CMenuBattleMain::controlUI). The battle
// menu (Tactics, Items, ...) is open while +0x70 is set.
unsigned char* battle_main() {
    unsigned char* mgr = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xb23fa0));
    if (mgr == nullptr || mgr[0x34] == 0) return nullptr;
    return *reinterpret_cast<unsigned char**>(mgr + 0x10);
}
// The title screen and its menus (CMenuManager::IsTitleMenu, ELF 0x3279cc: the title menu at +0x0 is set).
bool title_menu_active();
bool g_title_seen = false;  // the title screen has appeared since the start (the main loop sets it)
bool title_menu_active() {
    unsigned char* mgr = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xb23fa0));
    return mgr != nullptr && *reinterpret_cast<void**>(mgr) != nullptr;
}
bool battle_menu_open() {
    unsigned char* m = battle_main();
    return m != nullptr && *reinterpret_cast<void**>(m + 0x70) != nullptr;
}
// The first battle's tutorial pages (CMenuBattleMain::Action takes the updateTutorial path while +0x201 is set) are
// touch buttons too.
bool battle_tutorial_open() {
    unsigned char* m = battle_main();
    return m != nullptr && m[0x201] != 0;
}
// While a battle is being fought (no battle menu, victory screen (+0x78, CMenuBattleMain::OpenWinMenu) or tutorial
// page open), the four face buttons are the four characters' attacks, as on the PS1: CMenuBattleMain::IsAttackCommand
// (ELF 0x351ba0) reads CJoyPad 7 / 6 / 4 / 5 (square / cross / triangle / circle) for characters 0..3, and
// IsSpecialAttackCommand / IsReAttackCommand (Technical Arts, chance time) go through it too. VirtualPad's pad-control
// flag is not set in battles started by events, so without this A / B would be taken by menu navigation (A pressing
// the focused Auto / Menu button, B sent as BACK).
bool battle_attack_input() {
    unsigned char* m = battle_main();
    return m != nullptr && *reinterpret_cast<void**>(m + 0x70) == nullptr && *reinterpret_cast<void**>(m + 0x78) == nullptr &&
           m[0x201] == 0;
}
bool is_face_key(int key) { return key == 147 || key == 10 || key == 149 || key == 124 || key == 142; }

bool battle_toggle_classic() {
    unsigned char* m = battle_main();
    if (m == nullptr || *reinterpret_cast<unsigned char**>(m + 0xb8) == nullptr) return false;
    const int v = 1 - *reinterpret_cast<int*>(m + 0x1f4);
    *reinterpret_cast<int*>(m + 0x1f4) = v;
    for (const int off : {0x80, 0x88, 0x90, 0x98, 0xb8}) {
        unsigned char* b = *reinterpret_cast<unsigned char**>(m + off);
        if (b != nullptr) *reinterpret_cast<int*>(b + 0x184) = v;
    }
    return true;
}

// Map screen (MiniMapScene, pad mode 8) camera on the controller. MiniMap::ControlMinimap (ELF 0x4c4a54) turns the
// camera by MiniMap::AngleXAdd / AngleZAdd (0xc50682 / 0xc50684, shorts, +-0x20 at most, decaying by 2 a frame) into
// MiniMap::Angle (0xc50620: x tilt -0x400..-0x100, z turn -0x300..0x300) and eases the zoom towards
// CVPDataBase::getMiniMapScale (+0xa14, 768..2000, 1144 when the screen opens; smaller is closer).
//   right stick: turn (x) and tilt (y), both inverted, faster the further it is pushed;
//   L2 / R2: zoom out / in while held;   L3: back to the camera as it was when the screen opened;
//   R3: the layer button (which floors are shown).
struct MapCamera {
    int frames_in_map = 0;
    bool have_home = false;
    unsigned char home[0x20] = {};  // MiniMap::Point .. Angle (0xc50608..0xc50628)
    float rx = 0, ry = 0;
    bool zoom_out = false, zoom_in = false;
} g_map_cam;
constexpr int kMapHomeFrame = 30;      // frames after the map opens when its camera is captured
constexpr int kMapDefaultScale = 1144;  // MiniMapScene::init
constexpr int kMapZoomStep = 32;        // per 60 Hz frame (scaled by g_host_frame_ticks)
// 60 Hz frames one host loop iteration stands for: 2 when the windowed loop runs at the game's 1/30 s interval.
int g_host_frame_ticks = 1;

bool map_screen_active() { return pad_scene_active() && pad_mode() == 8; }

void map_camera_recenter() {
    if (!g_map_cam.have_home) return;
    std::memcpy(&LIFT_DATA_AT(0xc50608), g_map_cam.home, sizeof g_map_cam.home);
    *reinterpret_cast<short*>(&LIFT_DATA_AT(0xc50682)) = 0;
    *reinterpret_cast<short*>(&LIFT_DATA_AT(0xc50684)) = 0;
    if (unsigned char* db = vp_database()) *reinterpret_cast<int*>(db + 0xa14) = kMapDefaultScale;
}

// Once per frame, before the game's update.
void update_map_camera() {
    if (!map_screen_active()) {
        g_map_cam.frames_in_map = 0;
        g_map_cam.have_home = false;
        return;
    }
    if (++g_map_cam.frames_in_map == kMapHomeFrame) {
        std::memcpy(g_map_cam.home, &LIFT_DATA_AT(0xc50608), sizeof g_map_cam.home);
        g_map_cam.have_home = true;
    }
    // A curved response: past the dead zone the turn speed grows with the square of the tilt, so a slight push turns
    // the camera slowly enough to aim it and a full push is as fast as before (0x20 a frame, the game's maximum).
    constexpr float kDead = 0.15f;
    const auto speed = [](float v) {
        const float m = std::min(1.0f, (std::fabs(v) - kDead) / (1.0f - kDead));
        return static_cast<short>((v < 0 ? -1 : 1) * std::max(1L, std::lround(m * m * 0x20)));
    };
    if (std::fabs(g_map_cam.rx) > kDead) *reinterpret_cast<short*>(&LIFT_DATA_AT(0xc50684)) = speed(-g_map_cam.rx);
    if (std::fabs(g_map_cam.ry) > kDead) *reinterpret_cast<short*>(&LIFT_DATA_AT(0xc50682)) = speed(g_map_cam.ry);
    if (g_map_cam.zoom_out != g_map_cam.zoom_in) {
        if (unsigned char* db = vp_database()) {
            int& scale = *reinterpret_cast<int*>(db + 0xa14);
            scale = std::max(768, std::min(2000, scale + (g_map_cam.zoom_out ? 1 : -1) * kMapZoomStep * g_host_frame_ticks));
        }
    }
    // No easing: MiniMap::ControlMinimap eases its zoom towards the scale (an ease record behind GOT 0xabfdb0: +12
    // current, +28 target, both << 8, +44 / +60 speed and its decrease, +64 bit 1 easing; the zoom shown is the short at
    // +4 of the camera behind GOT 0xac3890) and restarts that ease whenever the target moves, so a held zoom went in
    // jerks. The zoom is set to the scale itself each frame.
    if (unsigned char* db = vp_database()) {
        const int scale = *reinterpret_cast<int*>(db + 0xa14);
        auto* ease = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xabfdb0));
        auto* cam = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xac3890));
        if (ease != nullptr && cam != nullptr && scale >= 768 && scale <= 2000) {
            const std::int32_t fixed = scale << 8, zero = 0;
            std::memcpy(ease + 12, &fixed, 4);
            std::memcpy(ease + 28, &fixed, 4);
            std::memcpy(ease + 44, &zero, 4);
            std::memcpy(ease + 60, &zero, 4);
            ease[64] = static_cast<unsigned char>(ease[64] & ~0x2);
            const std::int16_t shown = static_cast<std::int16_t>(scale);
            std::memcpy(cam + 4, &shown, 2);
        }
    }
}

// World map free movement (WldMap::MainSeq, pad mode 11): the right stick moves like the left one, and L2 / R2 are
// the south button (dispatch_key).
bool world_map_nav() { return pad_scene_active() && pad_mode() == 11; }

// The analog stick as last sent to the game (on_left_stick, and on_right_stick on the world map).
float g_axis_sent[2] = {0, 0};
float g_left_stick[2] = {0, 0};
void send_stick(const float v[2]) {
    for (int i = 0; i < 2; ++i) {
        if (std::fabs(v[i] - g_axis_sent[i]) > 0.01f) {
            g_axis_sent[i] = v[i];
            valkyrie_virtual_pad_axis(i, v[i]);
        }
    }
}

// The right stick from the host: taken (no list scrolling) on the map screen, and on the world map, where it moves
// like the left stick (whichever is pushed further).
bool on_right_stick(float x, float y) {
    g_map_cam.rx = x;
    g_map_cam.ry = y;
    if (std::fabs(x) > 0.2f || std::fabs(y) > 0.2f) {
        g_pad_input_frame = g_frame_no;
        g_pad_touch_override = false;
        g_controller_mode = true;
    }
    if (world_map_nav()) {
        const bool right = x * x + y * y > g_left_stick[0] * g_left_stick[0] + g_left_stick[1] * g_left_stick[1];
        const float v[2] = {right ? x : g_left_stick[0], right ? y : g_left_stick[1]};
        send_stick(v);
        return true;
    }
    return map_screen_active();
}

// Set when a key pressed the Skip button: menu navigation then also works inside the pad scene, for the "Skip?"
// confirmation and any prompt after it. The prompt takes the pad out of free movement (pad mode 4 / 5 -> 0); once the
// field is back in free movement (after kPromptNavMinFrames, so the switch to the prompt is not missed) it ends.
bool g_prompt_nav = false;
int g_prompt_nav_frames = 0;
constexpr int kPromptNavMinFrames = 30;

void update_prompt_nav() {
    if (!g_prompt_nav) return;
    ++g_prompt_nav_frames;
    const int mode = pad_mode();
    if (!pad_scene_active() || (g_prompt_nav_frames > kPromptNavMinFrames && mode > 0 && mode != 8)) g_prompt_nav = false;
}

bool log_button_pos(float* x, float* y);

// A key as the game sees it: the pad's controller path, and a cocos2d::EventKeyboard through the Director.
void send_key_to_game(int key, bool pressed) {
    if (int controller_key = controller_key_for(key)) {
        // A field choice list (lift/button_data_mgr_pad_port.cpp) confirms on circle (the controller's B) and cancels
        // on cross: A and B are swapped while one is up, so A confirms and B cancels as in the other menus. A press
        // keeps its swap until its release.
        static bool swapped[2] = {};
        if (controller_key == 1004 || controller_key == 1005) {
            const int i = controller_key == 1005;
            if (pressed) swapped[i] = valkyrie_field_select_open();
            if (swapped[i]) controller_key = i ? 1004 : 1005;
            if (!pressed) swapped[i] = false;
        }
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

// Field (towns and dungeons: pad modes 1 to 7; Field::CampCheck sets 1 or 2, and 4 / 5 are seen while walking; 8 is
// the map screen, 9 / 11 the world map): the D-pad / arrow keys walk, through the game's analog path at a walk tilt
// (it sets the same direction bits, so message choices still move). Left / Right run (full tilt) when pressed again
// within kDoubleTapFrames of letting go, or after a direction has been held kHoldRunFrames; until every direction is
// let go. Up / Down always run. With Tap to run off (lift/settings_menu_port.cpp) every direction runs at once.
// Directions pressed elsewhere keep their press and release on the usual path.

struct DpadWalk {
    bool held[4] = {};   // left, right, up, down
    bool taken[4] = {};  // the press went to the walk path, so its release does too
    int released_at[4] = {-1000, -1000, -1000, -1000};
    int held_since = 0;  // frame the current hold began (some direction down throughout)
    bool running = false;
} g_dpad;
constexpr int kDoubleTapFrames = 18;  // 0.3 s
constexpr int kHoldRunFrames = 180;   // 3 s
constexpr float kWalkTilt = 0.45f;    // inside the walk band (virtual_pad_update_port.cpp, 0.3 .. 0.6)

bool dpad_walk_mode() {
    const int mode = pad_mode();
    return mode >= 1 && mode <= 7;
}

void dpad_walk_send() {
    const float tilt = g_dpad.running ? 1.0f : kWalkTilt;
    valkyrie_virtual_pad_axis(0, ((g_dpad.held[1] ? 1.0f : 0.0f) - (g_dpad.held[0] ? 1.0f : 0.0f)) * tilt);
    valkyrie_virtual_pad_axis(1, (g_dpad.held[3] ? 1.0f : 0.0f) - (g_dpad.held[2] ? 1.0f : 0.0f));  // always a run
}

bool dpad_any_held() { return g_dpad.held[0] || g_dpad.held[1] || g_dpad.held[2] || g_dpad.held[3]; }

// A direction key (0 left, 1 right, 2 up, 3 down): true when the walk path took it.
bool dpad_walk_key(int d, bool pressed, bool pad_scene) {
    if (pressed) g_dpad.taken[d] = pad_scene && dpad_walk_mode();
    if (!g_dpad.taken[d]) return false;
    if (pressed) {
        // Tap to run off (Settings; options.tap_to_run): every press runs.
        if (!valkyrie_tap_to_run()) g_dpad.running = true;
        if (!g_dpad.held[d] && g_frame_no - g_dpad.released_at[d] <= kDoubleTapFrames) g_dpad.running = true;
        if (!dpad_any_held()) g_dpad.held_since = g_frame_no;
        g_dpad.held[d] = true;
    } else {
        g_dpad.held[d] = false;
        g_dpad.taken[d] = false;
        g_dpad.released_at[d] = g_frame_no;
        if (!dpad_any_held()) g_dpad.running = false;
    }
    dpad_walk_send();
    return true;
}

// Every frame: a hold past kHoldRunFrames turns the walk into a run.
void update_dpad_walk() {
    if (!g_dpad.running && dpad_any_held() && g_frame_no - g_dpad.held_since >= kHoldRunFrames) {
        g_dpad.running = true;
        dpad_walk_send();
    }
}

// Fast-forward (toggled): the loop runs several game frames for each one shown. Held off while a movie plays, whose
// pictures follow the game's frames and whose sound does not.
int g_fast_forward = 0;  // level 0 (off) to 3; in memory only, so every start is at normal speed

// input.fast_forward_toggle (vp-settings.ini, the launcher, Options > Display & Voices): off, the button does nothing.
bool fast_forward_enabled() {
    bool on = true;
    vp_settings_bool("input.fast_forward_toggle", &on);
    return on;
}

// Fast-forward works in the game only: the field, battles and the world map (the pad scenes), not the title, camp menu
// or galleries (not pad scenes), nor the map screen, the battle menu or the text log.
bool fast_forward_allowed() {
    return pad_scene_active() && !title_menu_active() && !map_screen_active() && !battle_menu_open() && !text_log_open();
}

// The level is kept while a menu is up; its speed applies again back in the game.
void toggle_fast_forward() {
    if (!fast_forward_enabled() || !fast_forward_allowed()) return;
    g_fast_forward = (g_fast_forward + 1) % 4;
    std::fprintf(stderr, "fast-forward level %d\n", g_fast_forward);
    valkyrie_speed_notice(g_fast_forward);
}

// A click or tap on the sign on screen changes the speed, as the button does.
bool fast_forward_icon_touch(int phase, int id, float x, float y) {
    static int held = -1;  // the finger that went down on the sign
    if (phase == 0) {
        if (g_fast_forward <= 0 || !fast_forward_enabled() || !fast_forward_allowed() ||
            !valkyrie_fast_forward_icon_hit(g_view_width, g_view_height, x, y)) {
            return false;
        }
        held = id;
        toggle_fast_forward();
        return true;
    }
    if (id != held) return false;
    if (phase != 1) held = -1;
    return true;
}

void dispatch_key(int key, bool pressed) {
    if (key == kHostFastForwardKey) {
        if (pressed) toggle_fast_forward();
        return;
    }
    g_pad_input_frame = g_frame_no;
    g_any_input_frame = g_frame_no;
    g_pad_touch_override = false;
    g_controller_mode = host_window_key_from_pad;
    valkyrie_pad_nav_input_from_controller(host_window_key_from_pad);
    // Entering a pad scene ends any menu navigation in progress, so no stale focus keeps pressing a touch button.
    static bool was_pad_scene = false;
    const bool pad_scene = pad_scene_active();
    if (pad_scene && !was_pad_scene) valkyrie_pad_nav_touch();
    was_pad_scene = pad_scene;
    static const bool key_trace = std::getenv("VALKYRIE_KEY_TRACE") != nullptr;
    if (key_trace) {
        unsigned char* bm = battle_main();
        std::fprintf(stderr, "keytrace: frame %d key %d %s pad_scene %d mode %d battle %d menu %d tut %d nav_buttons %d\n",
                     g_frame_no, key, pressed ? "down" : "up", pad_scene, pad_mode(), bm != nullptr,
                     battle_menu_open(), battle_tutorial_open(), valkyrie_pad_nav_has_buttons());
    }
    // Until the title screen first appears (the logos and the opening credits before it), every key and controller
    // button is a tap in the middle of the screen, which skips them as on the phone. The release goes there too.
    {
        static int tapping = -1;  // the key whose tap is held down
        const bool title_seen = g_title_seen || title_menu_active();
        if (pressed && !title_seen && tapping < 0) {
            tapping = key;
            dispatch_touch(0, 0, g_view_width / 2.0f, g_view_height / 2.0f);
            return;
        }
        if (key == tapping) {
            if (!pressed) {
                tapping = -1;
                dispatch_touch(2, 0, g_view_width / 2.0f, g_view_height / 2.0f);
            }
            return;
        }
        if (!title_seen) return;  // a second key while one tap is held
    }
    // Start (Space) on Use Item changes the order its lists are sorted in (lift/item_sort_port.cpp); the release is
    // swallowed too.
    if (key == 59) {
        static bool sorted = false;
        if (pressed) sorted = valkyrie_item_sort_cycle();
        if (sorted) {
            if (!pressed) sorted = false;
            return;
        }
    }
    // World map "tap to listen for the next destination" (WldMap::SeqStartButtonWait, ELF 0x4d4524, pad mode 9): it
    // waits for WldMap::Ctrl's trigger bit 0x80 (square, the controller's X), which a tap also sends. Any face button
    // and Start (Space) answer it, as X.
    if (is_face_key(key) || key == 59) {
        static bool as_x[256] = {};
        if (pressed) as_x[key & 0xff] = pad_scene_active() && pad_mode() == 9;
        if (as_x[key & 0xff]) {
            if (!pressed) as_x[key & 0xff] = false;
            valkyrie_virtual_pad_controller_key(1007, pressed);
            return;
        }
    }
    // The settings pages (Options > Cheats & Unlocks / Display & Voices) and the Load / Save screens: PageUp / L1 / L2
    // and PageDown / R1 / R2 turn to the previous / next page; the release is swallowed too.
    if (key == 22 || key == 14 || key == 25 || key == 15) {
        static bool turned[256] = {};
        if (pressed) {
            const int dir = key == 22 || key == 14 ? -1 : 1;
            turned[key] = valkyrie_settings_pages_turn(dir) || valkyrie_save_pages_turn(dir);
        }
        if (turned[key]) {
            if (!pressed) turned[key] = false;
            return;
        }
    }
    // Controller L1 (PageUp) in the field and on the world map opens the text log, as tapping its Log button does
    // (while the button is shown); the release is swallowed too.
    if (key == 22) {
        static bool tapped = false;
        float x = 0, y = 0;
        if (pressed && camp_toggle_mode() && !text_log_open() && log_button_pos(&x, &y)) {
            const auto f32 = [](unsigned long vaddr) { return *reinterpret_cast<const float*>(&LIFT_DATA_AT(vaddr)); };
            tapped = true;
            begin_arrow_tap((x + f32(0xb1bfb8)) * g_view_scale, (y + f32(0xb1bfc0)) * g_view_scale);
            return;
        }
        if (!pressed && tapped) {
            tapped = false;
            return;
        }
    }
    // Battle: face buttons straight to the pad (battle_attack_input). The release follows its press.
    if (is_face_key(key)) {
        static bool to_pad[256] = {};
        if (pressed) to_pad[key & 0xff] = battle_attack_input();
        if (to_pad[key & 0xff]) {
            if (!pressed) to_pad[key & 0xff] = false;
            send_key_to_game(key, pressed);
            return;
        }
    }
    // Battle, while it is being fought (no battle menu open): D-pad / arrow Left and Right act as L1 (the whole key is
    // sent as PageUp), which changes the target.
    if (key == 26 || key == 27) {
        static bool as_l1[2] = {};
        const int i = key == 27;
        if (pressed) as_l1[i] = battle_attack_input();
        if (as_l1[i]) {
            if (!pressed) as_l1[i] = false;
            dispatch_key(22, pressed);
            return;
        }
    }
    // Field (towns, dungeons: pad modes 1 to 7): the D-pad / arrow keys walk (dpad_walk_key).
    if ((key == 26 || key == 27 || key == 28 || key == 29) && dpad_walk_key(key - 26, pressed, pad_scene)) return;
    // The vp-settings.ini win-battle hotkey / button (host code 242): never passed on.
    if (key == kHostWinBattleKey) {
        if (pressed) valkyrie_cheat_win_battle();
        return;
    }
    // R3 in a battle: the win button, while cheats.win_battle is on.
    if (key == 241) {
        static bool as_win = false;
        if (pressed) as_win = valkyrie_cheat_win_battle();
        if (as_win) {
            if (!pressed) as_win = false;
            return;
        }
    }
    // L3 / R3 (host codes 240 / 241, not cocos keys): recentre the map screen's camera; never passed on.
    // L3 recentres the map screen's camera; R3 taps its layer button (bottom right), cycling which floors show.
    if (key == 240 && pressed) toggle_fast_forward();
    if (key == 240 || key == 241) {
        float x = 0, y = 0;
        if (pressed && map_screen_active()) {
            if (key == 240) {
                map_camera_recenter();
            } else if (valkyrie_pad_nav_corner_button(1280, 720, &x, &y)) {
                const auto f32 = [](unsigned long vaddr) { return *reinterpret_cast<const float*>(&LIFT_DATA_AT(vaddr)); };
                begin_arrow_tap((x + f32(0xb1bfb8)) * g_view_scale, (y + f32(0xb1bfc0)) * g_view_scale);
            }
        }
        return;
    }
    // Controller Start / Options / + (Space) in the field (dungeons, towns) and on the world map opens the camp menu
    // like R1 (sent as PageDown). The world map's "tap to begin" wait (mode 9) takes Start as X above.
    if (key == 59) {
        static bool as_r1 = false;
        if (pressed) as_r1 = camp_toggle_mode() && !valkyrie_movie_playing();
        if (as_r1) {
            if (!pressed) as_r1 = false;
            dispatch_key(25, pressed);
            return;
        }
    }
    // Controller Y / Triangle (s) in the field and on the world map opens the camp menu like R1, as on the PS1 (the
    // Android build binds it to R1 only): the whole key is sent as PageDown (R1). Elsewhere it stays Triangle.
    if (key == 142) {
        static bool as_r1 = false;
        if (pressed) as_r1 = camp_toggle_mode();
        if (as_r1) {
            if (!pressed) as_r1 = false;
            dispatch_key(25, pressed);
            return;
        }
    }
    // Controller Y / Triangle (s) and X / Square (a) in a menu: a long tap on the focused button, as "tap and hold"
    // (item details in Use Item and the battle item list). The release is swallowed too.
    if (key == 142 || key == 124) {
        static bool held[2] = {};
        const int hi = key == 124;
        const bool menu_nav = !pad_scene_active() || g_prompt_nav || battle_menu_open();
        if (pressed && menu_nav && valkyrie_pad_nav_long_tap()) {
            held[hi] = true;
            return;
        }
        if (!pressed && held[hi]) {
            held[hi] = false;
            return;
        }
    }
    // Battle: controller Start (Space) opens the battle menu like R1, and closes it again while it is open.
    if (key == 59) {
        static bool as_r1 = false;
        if (pressed) {
            as_r1 = pad_mode() == 0 && !valkyrie_movie_playing() && (battle_attack_input() || battle_menu_open());
        }
        if (as_r1) {
            if (!pressed) as_r1 = false;
            dispatch_key(25, pressed);
            return;
        }
    }
    // World map free movement: L2 and R2 (Ctrl / right Ctrl) are the south button (A / cross), so either trigger can
    // confirm too.
    if (key == 14 || key == 15) {
        static bool as_a[2] = {};
        const int i = key == 15;
        if (pressed) as_a[i] = world_map_nav();
        if (as_a[i]) {
            if (!pressed) as_a[i] = false;
            dispatch_key(147, pressed);
            return;
        }
    }
    // Battle: L2 (Ctrl) flips the Classic / Simple switch, as tapping it does. While the battle menu is open, R1 (the
    // key that opened it) closes it like cancel (sent as BACK); the menu is navigated like the other touch menus.
    if (key == 14 || key == 25) {
        static bool swallowed[2] = {};
        const int i = key == 25;
        if (pressed && pad_mode() == 0) {
            // (Not with a controller: the battle then stays on Simple, update_battle_controller_ui.)
            if (key == 14 && !g_controller_mode && !battle_menu_open() && battle_main() != nullptr && battle_toggle_classic()) {
                swallowed[i] = true;
                return;
            }
            if (key == 25 && battle_menu_open()) {
                swallowed[i] = true;
                dispatch_key(6, true);
                return;
            }
        }
        if (!pressed && swallowed[i]) {
            swallowed[i] = false;
            if (key == 25) dispatch_key(6, false);
            return;
        }
    }
    // L2 / R2 (Ctrl / right Ctrl) zoom the map screen while held; they still reach the pad too.
    if (key == 14) g_map_cam.zoom_out = pressed && map_screen_active();
    if (key == 15) g_map_cam.zoom_in = pressed && map_screen_active();
    // Controller Select / Share / Back / Minus (Alt, 16) on the title screen and in its menus: Escape (BACK), which
    // on the title opens the close-the-game dialog and in its menus goes back.
    if (key == 16) {
        static bool as_back = false;
        if (pressed) as_back = !pad_scene && title_menu_active();
        if (as_back) {
            if (!pressed) as_back = false;
            dispatch_key(6, pressed);
            return;
        }
    }
    // Controller Select / Share / Back / Minus (Alt, 16) while walking in the field opens the map screen like L2 (sent
    // as Ctrl, 14): field pad modes 1 to 7 outside battles, unless the Skip button is shown (Select presses it then).
    // The game opens the map screen only in dungeons. On the world map (free movement, mode 11) it starts Spiritual
    // Concentration (sensing) like the west button (Square / Xbox X / Nintendo Y: the a key, 124).
    if (key == 16) {
        static int as = 0;  // the key the press went to (14 or 124), or 0
        if (pressed) {
            const int mode = pad_mode();
            as = 0;
            float sx = 0, sy = 0;  // a shown Skip button takes Select first (below), as in the opening scenes
            if (!valkyrie_movie_playing() && pad_scene && mode >= 1 && mode <= 7 && battle_main() == nullptr &&
                !skip_button_pos(&sx, &sy))
                as = 14;
            if (!valkyrie_movie_playing() && world_map_nav()) as = 124;
        }
        if (as != 0) {
            const int to = as;
            if (!pressed) as = 0;
            dispatch_key(to, pressed);
            return;
        }
    }
    // Escape / Backspace (both arrive as BACK, 6) and controller Select (Alt, 16) press the Skip button while it is
    // shown, as tapping it does; the release is swallowed too.
    if ((key == 6 || key == 16) && pad_scene && !g_prompt_nav) {
        static bool tapped[2] = {};
        const int i = key == 16;
        float x = 0, y = 0;
        if (pressed && skip_button_pos(&x, &y)) {
            const auto f32 = [](unsigned long vaddr) { return *reinterpret_cast<const float*>(&LIFT_DATA_AT(vaddr)); };
            tapped[i] = true;
            g_prompt_nav = true;
            g_prompt_nav_frames = 0;
            begin_arrow_tap((x + f32(0xb1bfb8)) * g_view_scale, (y + f32(0xb1bfc0)) * g_view_scale);
            return;
        }
        if (!pressed && tapped[i]) {
            tapped[i] = false;
            return;
        }
    }
    // Menu navigation applies outside pad scenes, and inside one while a prompt opened from the keyboard is up.
    const bool nav_ok = !pad_scene || g_prompt_nav || battle_menu_open() || battle_tutorial_open();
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
    // In Sound Mode they tap its previous / next track arrow.
    // L2 / R2 (Ctrl / right Ctrl) do the same outside pad scenes. Without page arrows, both pairs step through a row of
    // tabs at the top (the camp Use Item menu's Usable Items / Equipment / Artifacts).
    if (key == 22 || key == 25 || ((key == 14 || key == 15) && !pad_scene)) {
        static bool tapped[2] = {};
        const int i = key == 25 || key == 15;
        float x = 0, y = 0;
        if (pressed && !pad_scene && (valkyrie_pad_nav_sound_arrow(i ? 1 : -1, &x, &y) ||
                                      valkyrie_pad_nav_side_arrow(i ? 1 : -1, 1280, 720, &x, &y) ||
                                      valkyrie_pad_nav_tab(i ? 1 : -1, 1280, &x, &y))) {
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
    // Controller B / z closes the text log (as its return button does) and the map screen (pad mode 8: sent as BACK,
    // which MiniMapScene::update takes through CMenuManager::IsButtonCancel like its return button).
    if (key == 149 && pad_scene) {
        static int closing = 0;  // 1 = log, 2 = map screen
        if (pressed && closing == 0) {
            if (text_log_open()) {
                closing = 1;
                vp_database()[0xa1c] = 1;
                return;
            }
            if (pad_mode() == 8) {
                closing = 2;
                dispatch_key(6, true);
                return;
            }
        }
        if (!pressed && closing != 0) {
            if (closing == 2) dispatch_key(6, false);
            closing = 0;
            return;
        }
    }
    // Controller B (the east button: Xbox B, PlayStation circle, Nintendo A) and z cancel in the touch menus: sent as
    // BACK, like Escape / Backspace. In pad scenes (field, battle) and screens without touch buttons they stay the pad's
    // B button.
    if (key == 149) {
        static bool as_back = false;
        if (pressed) as_back = nav_ok && valkyrie_pad_nav_has_buttons();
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
            if (pressed && nav_ok && valkyrie_scroll_page_press(dir)) {
                scrolling[nav] = true;
                return;
            }
            if (!pressed && scrolling[nav]) {
                scrolling[nav] = false;
                valkyrie_scroll_page_release(dir);
                return;
            }
        }
        if (pressed && nav_ok && valkyrie_pad_nav_action(action)) {
            consumed[key & 0xff] = true;
            return;
        }
        if (!pressed && consumed[key & 0xff]) {
            consumed[key & 0xff] = false;
            valkyrie_pad_nav_key_up(action);
            return;
        }
    }
    send_key_to_game(key, pressed);
}

// The controller's left stick (host_window.cpp, every frame a controller is open). In pad scenes it goes to the game's
// own analog handler (VirtualPad::onGameControllerAxisEvent: a small tilt walks, a large one runs); elsewhere the host
// sends it as arrow keys for menu navigation. Only changes are sent; leaving a pad scene centres the stick.
bool on_left_stick(float x, float y) {
    static bool analog = false;
    g_left_stick[0] = x;
    g_left_stick[1] = y;
    if (std::fabs(x) > 0.3f || std::fabs(y) > 0.3f) {
        g_pad_input_frame = g_frame_no;
        g_pad_touch_override = false;
        g_controller_mode = true;
    }
    if (!pad_scene_active()) {
        if (analog) {
            analog = false;
            g_axis_sent[0] = g_axis_sent[1] = 0;
            valkyrie_virtual_pad_axis(0, 0.0f);
            valkyrie_virtual_pad_axis(1, 0.0f);
        }
        return false;
    }
    analog = true;
    if (world_map_nav()) return true;  // sent with the right stick (on_right_stick, called next)
    const float v[2] = {x, y};
    send_stick(v);
    return true;
}

// The round touch buttons at the bottom right of the field / world map (sword, crystal, feather: VirtualPad's
// PAD_BUTTONs, vector<PAD_BUTTON*> at +0xd8 / +0xe0, each starting with its CSprSSBP::StInfoSSAE*) fade out while a
// keyboard or controller is in use. Without a controller they fade back in 8 seconds after the last key; they also
// come back when the controller is unplugged or on a touch / click; while a controller is connected they stay hidden (until a touch / click). Only buttons in the lower part of the 1280x720 layout (StInfoSSAE position +0x3c / +0x40, y
// from the top) fade: Log, Map and Camp stay. The alpha is StInfoSSAE +0x6f (SetAlpha, ELF 0x2e7548), passed to the
// SpriteStudio player by CSprSSBP::drawSprites; VirtualPad never sets it itself. The buttons still take touches.
constexpr int kPadFadeIdleFrames = 8 * 60;
float g_pad_alpha = 1.0f;
// VALKYRIE_FAKE_CONTROLLER=1 (headless tests): behave as if a game controller were connected.
bool g_controller_present = std::getenv("VALKYRIE_FAKE_CONTROLLER") != nullptr;

void on_controller_present(bool present) {
    if (g_controller_present && !present) {  // unplugged: show the buttons again
        g_pad_touch_override = true;
        g_controller_mode = false;
    }
    if (!g_controller_present && present) {  // plugged in: hide them
        g_pad_touch_override = false;
        g_controller_mode = true;
    }
    g_controller_present = present;
}

// The top buttons in the field, on the world map and in its cutscenes (PAD_BUTTONs by their 1280x720 position: Log
// (82, 26) and Map (226, 26) at the top left, Skip (1214, 57) and Camp (1235, 134) at the top right). With a controller
// controller in use (g_controller_mode) all four stay hidden from the first frame (L1 opens the log, Select skips,
// Triangle opens camp; any key, click or touch shows them). With keyboard and mouse Log, Map and Skip fade in on any
// key, click or touch and fade out after kTopFadeIdleFrames without one; Camp stays shown.
enum class TopButton { None, Log, Map, Skip, Camp };
TopButton top_button_at(float x, float y) {
    if (y < 60.0f && x < 150.0f) return TopButton::Log;
    if (y < 60.0f && x < 300.0f) return TopButton::Map;
    if (x > 1100.0f && y < 100.0f) return TopButton::Skip;
    if (x > 1100.0f && y < 200.0f) return TopButton::Camp;
    return TopButton::None;
}
// The Log button's centre while it is shown.
bool log_button_pos(float* x, float* y) {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return false;
    unsigned char** b = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xd8));
    unsigned char** e = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xe0));
    for (; b != nullptr && b < e; ++b) {
        unsigned char* ssae = *b != nullptr ? *reinterpret_cast<unsigned char**>(*b) : nullptr;
        if (ssae == nullptr || ssae[0xa1] == 0) continue;
        const float px = *reinterpret_cast<float*>(ssae + 0x3c), py = *reinterpret_cast<float*>(ssae + 0x40);
        if (top_button_at(px, py) == TopButton::Log) {
            *x = px;
            *y = py;
            return true;
        }
    }
    return false;
}
constexpr int kTopFadeIdleFrames = 5 * 60;
float g_top_alpha = 1.0f;

void update_top_button_fade() {
    const int mode = pad_mode();
    const bool controller = g_controller_mode;
    // With a controller also before the field takes pad input (loading, a scene's opening), so nothing shows then.
    const bool active = (pad_scene_active() || controller) && mode != 8 && battle_main() == nullptr;
    bool hide = false;
    if (active) {
        hide = controller || (g_frame_no - g_any_input_frame) * g_host_frame_ticks >= kTopFadeIdleFrames;
    }
    const float target = hide ? 0.0f : 1.0f;
    static bool touched = false;  // alpha written since the last time all were back to opaque
    if (!active && !touched) return;
    constexpr float kStep = 1.0f / 15;
    if (!active) {
        g_top_alpha = 1.0f;
    } else if (!touched || (controller && hide)) {
        g_top_alpha = target;  // entering the field, or a controller in use: no fade, so nothing flashes
    } else if (g_top_alpha != target) {
        g_top_alpha = target > g_top_alpha ? std::min(target, g_top_alpha + kStep) : std::max(target, g_top_alpha - kStep);
    }
    const auto alpha = static_cast<unsigned char>(g_top_alpha * 255.0f + 0.5f);
    unsigned char** b = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xd8));
    unsigned char** e = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xe0));
    for (; b != nullptr && b < e; ++b) {
        unsigned char* ssae = *b != nullptr ? *reinterpret_cast<unsigned char**>(*b) : nullptr;
        if (ssae == nullptr) continue;
        const TopButton which = top_button_at(*reinterpret_cast<float*>(ssae + 0x3c), *reinterpret_cast<float*>(ssae + 0x40));
        const bool fades = which != TopButton::Camp || controller;
        if (which != TopButton::None) ssae[0x6f] = fades ? alpha : 0xff;
    }
    touched = active;
}

// On the world map (valkyrie_world_map_running; its free movement runs in pad mode 3) the buttons follow the device in use instead: hidden with a controller, shown
// with keyboard or mouse (no fade-out while keys are pressed); the movement stick at the bottom left (VirtualPad +0xc0,
// SSAE "vpad_controllerbg", created by VirtualPad::init, ELF 0x3d1298) is hidden and shown with them, with its knob
// (the Lib_TouchButton at VirtualPad +0xc8, "vpad_controller": its Lib_SpriteStudio at +0x30 holds an ss::Player at
// +0x48, whose alpha, 0-255, is +0x1760 as ss::Player::setAlpha, ELF 0x30a4b4, writes it). Both fade over a quarter of
// a second when the device changes.
constexpr unsigned long kVirtualPad = 0xb1d4f8;
void set_world_stick_alpha(unsigned char alpha) {
    unsigned char* stick = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(kVirtualPad + 0xc0));
    if (stick != nullptr) stick[0x6f] = alpha;
    unsigned char* knob = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(kVirtualPad + 0xc8));
    unsigned char* studio = knob != nullptr ? *reinterpret_cast<unsigned char**>(knob + 0x30) : nullptr;
    unsigned char* player = studio != nullptr ? *reinterpret_cast<unsigned char**>(studio + 0x48) : nullptr;
    if (player != nullptr) *reinterpret_cast<int*>(player + 0x1760) = alpha;
}

void update_pad_button_fade() {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return;
    update_top_button_fade();
    // Only the field's and world map's buttons fade (camp_toggle_mode). The same PAD_BUTTONs are the battle's
    // character buttons and the map screen's controls, which stay fully visible.
    const bool field_move = camp_toggle_mode();
    const bool world = field_move && valkyrie_world_map_running;
    const bool hide = field_move && (g_controller_mode || (!world && !g_pad_touch_override &&
                      (g_frame_no - g_pad_input_frame) * g_host_frame_ticks < kPadFadeIdleFrames));
    static bool stick_touched = false;  // the stick's alpha was written (set back to opaque off the world map)
    if (!world && stick_touched) {
        set_world_stick_alpha(0xff);
        stick_touched = false;
    }
    static bool was_field_move = false;
    const bool entering = field_move && !was_field_move;
    was_field_move = field_move;
    if (!field_move) {
        if (g_pad_alpha == 1.0f) return;
        g_pad_alpha = 1.0f;  // back to fully visible at once (and written below)
    }
    const float target = hide ? 0.0f : 1.0f;
    constexpr float kStep = 1.0f / 15;  // a quarter of a second
    if (entering || (g_controller_mode && hide && !world)) {
        g_pad_alpha = target;  // no fade on entering the field or with a controller, so nothing flashes
    } else if (g_pad_alpha != target) {
        g_pad_alpha = target > g_pad_alpha ? std::min(target, g_pad_alpha + kStep) : std::max(target, g_pad_alpha - kStep);
    }
    const auto alpha = static_cast<unsigned char>(g_pad_alpha * 255.0f + 0.5f);
    unsigned char** b = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xd8));
    unsigned char** e = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xe0));
    for (; b != nullptr && b < e; ++b) {
        unsigned char* ssae = *b != nullptr ? *reinterpret_cast<unsigned char**>(*b) : nullptr;
        if (ssae != nullptr && *reinterpret_cast<float*>(ssae + 0x40) > 300.0f) ssae[0x6f] = alpha;
    }
    if (world) {
        set_world_stick_alpha(alpha);
        stick_touched = true;
    }
}

// Battle UI with a controller: the face buttons are the four attacks, so the touch layout is not needed. The attack
// mode (CMenuBattleMain +0x1f4, from the system save +0x28 and written back by the destructor; 0 Simple, 1 Classic
// with the four attack bubbles) is kept on Simple, as CMenuBattleMain::changeBattleAttackMode (ELF 0x350134) sets it
// (the four CButtonAttack at +0x80..+0x98 and the Simple / Classic switch, a CButtonCommand at +0xb8, each hold it at
// +0x184). The switch's sprite (CButtonCommand +0x10, an StInfoSSAE shown again by every Draw) is made transparent
// (alpha +0x6f), which also takes it out of menu navigation.
constexpr int kBattleModeSimple = 0;
void update_battle_controller_ui() {
    static unsigned char* hidden = nullptr;  // the switch's sprite while it is made transparent
    unsigned char* bm = battle_main();
    unsigned char* toggle = bm != nullptr ? *reinterpret_cast<unsigned char**>(bm + 0xb8) : nullptr;
    unsigned char* ssae = toggle != nullptr ? *reinterpret_cast<unsigned char**>(toggle + 0x10) : nullptr;
    static const bool trace = std::getenv("VALKYRIE_TRACE_BTLMODE") != nullptr;
    if (trace && bm != nullptr) {
        static int last = -1;
        const int mode = *reinterpret_cast<int*>(bm + 0x1f4);
        if (mode != last) std::fprintf(stderr, "battle attack mode %d (frame %d)\n", mode, g_frame_no);
        last = mode;
    }
    if (bm == nullptr || !g_controller_mode) {
        if (hidden != nullptr && hidden == ssae) hidden[0x6f] = 0xff;
        hidden = nullptr;
        return;
    }
    int& mode = *reinterpret_cast<int*>(bm + 0x1f4);
    if (mode != kBattleModeSimple) {
        mode = kBattleModeSimple;
        for (int off : {0x80, 0x88, 0x90, 0x98, 0xb8}) {
            unsigned char* b = *reinterpret_cast<unsigned char**>(bm + off);
            if (b != nullptr) *reinterpret_cast<int*>(b + 0x184) = kBattleModeSimple;
        }
    }
    if (ssae != nullptr) {
        ssae[0x6f] = 0;
        hidden = ssae;
    }
}

// VALKYRIE_TRACE_PADALPHA=1: logs the displayed PAD_BUTTONs' alphas whenever they change.
void trace_pad_alpha(int frame) {
    static const bool on = std::getenv("VALKYRIE_TRACE_PADALPHA") != nullptr;
    if (!on || (LIFT_DATA_AT(0xb1d670) & 1) == 0) return;
    static std::string last;
    std::string cur;
    unsigned char** b = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xd8));
    unsigned char** e = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xe0));
    for (; b != nullptr && b < e; ++b) {
        unsigned char* ssae = *b != nullptr ? *reinterpret_cast<unsigned char**>(*b) : nullptr;
        if (ssae == nullptr || ssae[0xa1] == 0) continue;
        char buf[48];
        std::snprintf(buf, sizeof buf, " (%.0f,%.0f)=%d", *reinterpret_cast<float*>(ssae + 0x3c),
                      *reinterpret_cast<float*>(ssae + 0x40), ssae[0x6f]);
        cur += buf;
    }
    const unsigned char* stick = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xb1d4f8 + 0xc0));
    char extra[48];
    const unsigned char* knob = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xb1d4f8 + 0xc8));
    const unsigned char* studio = knob != nullptr ? *reinterpret_cast<unsigned char* const*>(knob + 0x30) : nullptr;
    const unsigned char* player = studio != nullptr ? *reinterpret_cast<unsigned char* const*>(studio + 0x48) : nullptr;
    std::snprintf(extra, sizeof extra, " world=%d stick=%d knob=%d", valkyrie_world_map_running ? 1 : 0,
                  stick != nullptr ? stick[0x6f] : -1, player != nullptr ? *reinterpret_cast<const int*>(player + 0x1760) : -1);
    cur += extra;
    if (cur != last) std::fprintf(stderr, "padalpha %d mode=%d:%s\n", frame, pad_mode(), cur.c_str());
    last = cur;
}

// VALKYRIE_TRACE_SCRIPT=1: logs the field scenario script's current word (Field object *[GOT 0xac1b98], +0x1c8 = word
// pointer; opcode = word >> 24, Field::SystemCodeFunc 0xa897c0) and Field::Movie's state (0xc48f80) when they change.
void trace_script(int frame) {
    static const bool on = std::getenv("VALKYRIE_TRACE_SCRIPT") != nullptr;
    if (!on) return;
    static unsigned long last_ptr = 0;
    static int last_movie = -1;
    unsigned char** var = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xac1b98));
    unsigned char* fld = var != nullptr ? *var : nullptr;
    const unsigned long wp = fld != nullptr ? *reinterpret_cast<unsigned long*>(fld + 0x1c8) : 0;
    const int movie = *reinterpret_cast<int*>(&LIFT_DATA_AT(0xc48f80));
    static int last_mode = -99;
    const int mode = (LIFT_DATA_AT(0xb1d670) & 1) ? *reinterpret_cast<int*>(&LIFT_DATA_AT(0xb1d4f8 + 0x150)) : -1;
    static int last_btns = -1;
    const int btns = valkyrie_pad_nav_has_buttons() ? 1 : 0;
    if (btns != last_btns) {
        std::fprintf(stderr, "script: frame %d navbuttons=%d prompt_nav=%d\n", frame, btns, g_prompt_nav ? 1 : 0);
        last_btns = btns;
    }
    static int last_log = -1;
    unsigned char* db = vp_database();
    unsigned char* bc = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xc48d88));
    const int log = (db != nullptr ? (db[0xa1a] | (db[0xa1c] << 1)) : -1) + (bc != nullptr ? 0x100 * (1 + *reinterpret_cast<int*>(bc + 0xbf4)) : 0);
    if (log != last_log) {
        std::fprintf(stderr, "script: frame %d logflags=%d\n", frame, log);
        last_log = log;
    }
    {
        // g_vpsp_fb_info (GOT 0xac0fb0): the PS1 display rectangle and frame-buffer sizes the frame copy uses.
        const unsigned* fi = *reinterpret_cast<const unsigned* const*>(*reinterpret_cast<unsigned char* const*>(&LIFT_DATA_AT(0xac0fb0)));
        static unsigned last_fi[10] = {};
        if (fi != nullptr && std::memcmp(fi, last_fi, sizeof last_fi) != 0) {
            std::memcpy(last_fi, fi, sizeof last_fi);
            std::fprintf(stderr, "script: frame %d fbinfo=%u %u %u %u %u %u %u %u %u %u\n", frame, fi[0], fi[1], fi[2], fi[3], fi[4], fi[5], fi[6], fi[7], fi[8], fi[9]);
        }
    }
    static long last_battle = -2;
    unsigned char* bm = battle_main();
    const long battle = bm == nullptr ? -1 : (bm[0x1c8] | (*reinterpret_cast<int*>(bm + 0x1f4) << 1) |
                                              ((*reinterpret_cast<void**>(bm + 0x70) != nullptr) << 2) | (static_cast<long>(*reinterpret_cast<int*>(bm + 0x1d8)) << 4) |
                                              (static_cast<long>(*reinterpret_cast<int*>(bm + 0x68)) << 8) | (static_cast<long>(bm[0x202]) << 12) | (static_cast<long>(bm[0x204]) << 13));
    unsigned char* jp = *reinterpret_cast<unsigned char**>(&LIFT_DATA_AT(0xb1e3a8));
    static int last_jp = -1;
    int jpv = -1;
    if (jp != nullptr) {
        jpv = 0;
        for (int i = 0; i < 14; ++i) jpv |= (*reinterpret_cast<int*>(jp + i * 4) != 0) << i;
    }
    if (jpv != last_jp) {
        std::fprintf(stderr, "script: frame %d joypad held=%x (bit i = CJoyPad index i) padword=%x\n", frame, jpv,
                     (LIFT_DATA_AT(0xb1d670) & 1) ? *reinterpret_cast<unsigned*>(&LIFT_DATA_AT(0xb1d4f8 + 0x14)) : 0u);
        last_jp = jpv;
    }
    if (bm != nullptr) {
        static int last_push = -1;
        int push = 0;
        for (int i = 0; i < 4; ++i) {
            unsigned char* b = *reinterpret_cast<unsigned char**>(bm + 0x80 + 8 * i);
            if (b != nullptr) push |= (b[0x180] != 0) << i;
        }
        push |= bm[0x1d4] << 4;
        if (push != last_push) {
            std::fprintf(stderr, "script: frame %d attackbtn push=%x touch1d4=%x\n", frame, push & 15, push >> 4);
            last_push = push;
        }
    }
    if (battle != last_battle) {
        std::fprintf(stderr, "script: frame %d battle=%lx (auto|classic<<1|menu<<2|cmd<<4|ui<<8|202<<12|204<<13)\n", frame, battle);
        last_battle = battle;
    }
    if (mode != last_mode) {
        std::fprintf(stderr, "script: frame %d padmode=%d padctrl=%d\n", frame, mode, pad_scene_active() ? 1 : 0);
        last_mode = mode;
    }
    static const int padbtn_at = std::getenv("VALKYRIE_TRACE_PADBTN") ? std::atoi(std::getenv("VALKYRIE_TRACE_PADBTN")) : -1;
    if (frame == padbtn_at && (LIFT_DATA_AT(0xb1d670) & 1)) {
        unsigned char** b = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xd8));
        unsigned char** e = *reinterpret_cast<unsigned char***>(&LIFT_DATA_AT(0xb1d4f8 + 0xe0));
        for (int i = 0; b != nullptr && b < e; ++b, ++i) {
            unsigned char* ssae = *b != nullptr ? *reinterpret_cast<unsigned char**>(*b) : nullptr;
            if (ssae == nullptr) continue;
            std::fprintf(stderr, "padbtn %d: pos=(%.0f,%.0f) disp=%d a0=%d a2=%d alpha=%d\n", i, *reinterpret_cast<float*>(ssae + 0x3c),
                         *reinterpret_cast<float*>(ssae + 0x40), ssae[0xa1], ssae[0xa0], ssae[0xa2], ssae[0x6f]);
        }
    }
    if (wp != last_ptr || movie != last_movie) {
        const unsigned word = wp > 0x100000 ? *reinterpret_cast<unsigned*>(wp) : 0;
        std::fprintf(stderr, "script: frame %d ptr=0x%lx word=%08x op=%02x movie_state=%d\n", frame, wp, word, word >> 24, movie);
        last_ptr = wp;
        last_movie = movie;
    }
}

void on_host_touch(int phase, int id, float x, float y) {
    if (phase == 0) {  // a touch / click shows the buttons at once
        g_any_input_frame = g_frame_no;
        g_pad_input_frame = -100000;
        g_pad_touch_override = true;
        g_controller_mode = false;
        valkyrie_pad_nav_input_from_controller(false);
    }
    dispatch_touch(phase, id, x, y);
}

// Scripted input for headless testing: VALKYRIE_INPUT="<frame>:tap:<x>,<y>;<frame>:key:<keycode>;...". A tap begins at
// <frame> and ends 6 frames later at the same point; a key is pressed at <frame> and released 6 frames later.
struct ScriptedInput {
    int frame;
    bool is_key;
    bool is_wheel;  // <frame>:wheel:<notches>,<y>: the mouse wheel turned at mid-screen, height y, positive = down
    bool is_stick;  // <frame>:stick:<notches>,<frames>: the right stick held, giving <notches> each frame for <frames>
    int axis;       // <frame>:lx:<value>,<frames> / <frame>:ly:...: the left stick held at <value> (-1..1) for <frames>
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
            in.axis = std::string(kind) == "lx" ? 1 : std::string(kind) == "ly" ? 2 : std::string(kind) == "rx" ? 3
                    : std::string(kind) == "ry" ? 4 : 0;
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
    float stick[4] = {0, 0, 0, 0};  // left x, y, right x, y
    bool any_stick = false, any_right = false;
    for (const ScriptedInput& in : script) {
        if (in.axis != 0) {
            (in.axis > 2 ? any_right : any_stick) = true;
            if (frame >= in.frame && frame < in.frame + static_cast<int>(in.y)) stick[in.axis - 1] = in.x;
            continue;
        }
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
    if (any_stick) on_left_stick(stick[0], stick[1]);
    if (any_right) on_right_stick(stick[2], stick[3]);
}

// A window unless the run is headless: --headless, VALKYRIE_WINDOW=0, or VALKYRIE_FRAMES (the test runs) without
// --window / VALKYRIE_WINDOW=1. Started plainly (by the launcher, a double-click) the game opens its window.
bool windowed_from_args(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--window") return true;
        if (a == "--headless") return false;
    }
    if (const char* env = std::getenv("VALKYRIE_WINDOW"); env != nullptr && *env != '\0') return *env != '0';
    return std::getenv("VALKYRIE_FRAMES") == nullptr;
}

}  // namespace

// For lift/vpsp_fb_sprite_create_port.cpp (display.filter "sharp"): surface pixels per design unit.
float valkyrie_view_scale() { return g_view_scale; }

// For lift/char_data_shadow_edge_port.cpp (battle label edge color).
bool valkyrie_battle_active() { return battle_main() != nullptr; }
// For lift/rumble_port.cpp.
bool valkyrie_battle_fighting() { return battle_attack_input(); }
// The battle menu (End Turn / Use Item / ...) or a tutorial page is open: lift/vp_settings_game_port.cpp holds the
// Instant Victory's forced victory back meanwhile (started under the menu, the battle never went on).
bool valkyrie_battle_menu_or_tutorial_open() { return battle_menu_open() || battle_tutorial_open(); }
bool valkyrie_title_active() { return title_menu_active(); }

// For lift/button_data_mgr_pad_port.cpp: field choice lists are the pad scene's (not a battle's), and the first
// choice is highlighted when one opens while the keys or a controller are in use (not after a touch or click).
bool valkyrie_field_select_scene(bool* keys_in_use) {
    // Field messages run in modes 1 / 2 (towns, dungeons) and in 0 while an event script runs (a chest's "Will you
    // offer up the artifact to Lord Odin?"); battles also run in 0 (excluded by battle_main()), the map screen in 8.
    *keys_in_use = !g_pad_touch_override;
    const int mode = pad_mode();
    return pad_scene_active() && mode != 8 && battle_main() == nullptr;
}

// Crash handler: a register dump and backtrace on stderr and in crash.log.
#include <execinfo.h>
#include <fcntl.h>
#include <csignal>
#include <unistd.h>
#include <dlfcn.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#else
#include <sys/ucontext.h>
#endif
// The crash report also goes to crash.log beside the saves (VALKYRIE_SAVE_DIR, or on macOS ~/Library/Application
// Support/ValkyrieProfileRecomp), so a crash in a game started from Finder can be reported. Set before the handler.
char g_crash_log_path[1024] = {};
extern "C" char lift_fatal_note[256] = {};

// Memory log: memory.log beside crash.log gets a line every 10 s (and whenever the footprint grows by 1 GB) with the
// process footprint and what decoded audio is alive. Past the limit (VALKYRIE_MEMORY_LIMIT_MB, default 16384) the
// game writes a last line and quits, rather than taking the whole machine down.
static long long process_footprint() {
#ifdef __APPLE__
    task_vm_info_data_t vm{};
    mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, reinterpret_cast<task_info_t>(&vm), &count) == KERN_SUCCESS)
        return static_cast<long long>(vm.phys_footprint);
#elif defined(_WIN32)
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    if (GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof pmc))
        return static_cast<long long>(pmc.WorkingSetSize);
#endif
    return 0;
}

static void memory_monitor_start() {
    if (g_crash_log_path[0] == '\0') return;
    std::string path(g_crash_log_path);
    path = path.substr(0, path.rfind('/') + 1) + "memory.log";
    long long limit_mb = 16384;
    if (const char* e = std::getenv("VALKYRIE_MEMORY_LIMIT_MB"); e != nullptr && *e != '\0') limit_mb = std::atoll(e);
    std::thread([path, limit_mb] {
        FILE* f = std::fopen(path.c_str(), "w");
        if (f == nullptr) return;
        const auto start = std::chrono::steady_clock::now();
        long long last_logged = -1;
        int seconds = 0;
        for (;;) {
            const long long fp = process_footprint();
            const bool over = limit_mb > 0 && fp > limit_mb * 1024 * 1024;
            if (seconds % 10 == 0 || fp - last_logged > (1LL << 30) || over) {
                long live = 0;
                long long decoded = 0, reserved = 0;
                valkyrie::audio::custom_audio_stats(&live, &decoded, &reserved);
                long long heap = 0;
#ifdef __APPLE__
                malloc_statistics_t ms{};
                malloc_zone_statistics(nullptr, &ms);
                heap = static_cast<long long>(ms.size_in_use);
#endif
                const long t = static_cast<long>(
                    std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start).count());
                std::fprintf(f,
                             "t=%lds frame=%d footprint=%lldMB heap=%lldMB audio_buffers=%ld decoded=%lldMB "
                             "reserved=%lldMB movie_audio=%zuMB mixer_streams=%d%s\n",
                             t, g_frame_no, fp >> 20, heap >> 20, live, decoded >> 20, reserved >> 20,
                             valkyrie::movie::movie_audio_bytes() >> 20, valkyrie::audio::live_streams(),
                             over ? " LIMIT: quitting" : "");
                std::fflush(f);
                // Onto the disk itself, so a system crash or forced restart keeps every line written so far
                // (fsync alone leaves it in the drive's cache on macOS).
#ifdef F_FULLFSYNC
                if (fcntl(fileno(f), F_FULLFSYNC) != 0) fsync(fileno(f));
#else
                fsync(fileno(f));
#endif
                last_logged = fp;
            }
            if (over) {
                std::fprintf(stderr, "[memory] footprint %lld MB passed the %lld MB limit; quitting (see %s)\n",
                             fp >> 20, limit_mb, path.c_str());
                std::fclose(f);
                std::_Exit(3);
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
            ++seconds;
        }
    }).detach();
}

#ifdef _WIN32
static void crash_print(int fd, const char* format, ...) {
    char line[512];
    va_list ap;
    va_start(ap, format);
    const int n = std::vsnprintf(line, sizeof line, format, ap);
    va_end(ap);
    if (n > 0) write(fd, line, static_cast<unsigned>(std::min<int>(n, sizeof line - 1)));
}

static void crash_report(int fd, unsigned long code, const EXCEPTION_RECORD* rec, const CONTEXT* ctx) {
    if (lift_fatal_note[0] != '\0') crash_print(fd, "%s\n", lift_fatal_note);
    long live = 0;
    long long decoded = 0, reserved = 0;
    valkyrie::audio::custom_audio_stats(&live, &decoded, &reserved);
    crash_print(fd, "memory: frame=%d footprint=%lldMB audio_buffers=%ld decoded=%lldMB reserved=%lldMB\n", g_frame_no,
                process_footprint() >> 20, live, decoded >> 20, reserved >> 20);
#if defined(_M_ARM64) || defined(__aarch64__)
#define VALKYRIE_CTX_PC Pc
#define VALKYRIE_CTX_SP Sp
#else
#define VALKYRIE_CTX_PC Rip
#define VALKYRIE_CTX_SP Rsp
#endif
    if (rec != nullptr && ctx != nullptr) {
        crash_print(fd, "crash: code=%#x addr=%p pc=%p sp=%p\n", static_cast<unsigned>(code),
                    rec->NumberParameters > 1 ? reinterpret_cast<void*>(rec->ExceptionInformation[1]) : nullptr,
                    reinterpret_cast<void*>(ctx->VALKYRIE_CTX_PC), reinterpret_cast<void*>(ctx->VALKYRIE_CTX_SP));
        // Unwind from the faulting frame, not from this handler.
        void* frames[64];
        int n = 0;
        CONTEXT c = *ctx;
        while (n < 64 && c.VALKYRIE_CTX_PC != 0) {
            frames[n++] = reinterpret_cast<void*>(c.VALKYRIE_CTX_PC);
            DWORD64 base = 0;
            const PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry(c.VALKYRIE_CTX_PC, &base, nullptr);
            if (fn == nullptr) break;
            void* data = nullptr;
            DWORD64 frame = 0;
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, c.VALKYRIE_CTX_PC, fn, &c, &data, &frame, nullptr);
        }
        backtrace_symbols_fd(frames, n, fd);
    } else {
        crash_print(fd, "crash: abort\n");
        void* frames[64];
        backtrace_symbols_fd(frames, backtrace(frames, 64), fd);
    }
}

static void crash_report_everywhere(unsigned long code, const EXCEPTION_RECORD* rec, const CONTEXT* ctx) {
    crash_report(2, code, rec, ctx);
    if (g_crash_log_path[0] != '\0') {
        const int fd = open(g_crash_log_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0) {
            crash_report(fd, code, rec, ctx);
            close(fd);
        }
    }
}

static LONG WINAPI crash_exception_filter(EXCEPTION_POINTERS* p) {
    crash_report_everywhere(p->ExceptionRecord->ExceptionCode, p->ExceptionRecord, p->ContextRecord);
    TerminateProcess(GetCurrentProcess(), 139);
    return EXCEPTION_EXECUTE_HANDLER;
}

static void crash_abort_handler(int) {
    crash_report_everywhere(0, nullptr, nullptr);
    TerminateProcess(GetCurrentProcess(), 134);
}

static void install_crash_handler() {
    ULONG guarantee = 1 << 16;  // room for the report after a stack overflow
    SetThreadStackGuarantee(&guarantee);
    SetUnhandledExceptionFilter(crash_exception_filter);
    std::signal(SIGABRT, crash_abort_handler);
}

// The save folder: every part of the port looks at VALKYRIE_SAVE_DIR first, so it is set here when the player has not.
static void set_default_save_dir() {
    if (const char* d = std::getenv("VALKYRIE_SAVE_DIR"); d != nullptr && *d != '\0') return;
    const char* appdata = std::getenv("APPDATA");
    if (appdata == nullptr || *appdata == '\0') return;
    std::string dir = std::string(appdata) + "/ValkyrieProfileRecomp";
    for (char& c : dir) {
        if (c == '\\') c = '/';
    }
    CreateDirectoryA(dir.c_str(), nullptr);
    _putenv_s("VALKYRIE_SAVE_DIR", dir.c_str());
}
#else
static void crash_report(int fd, int sig, siginfo_t* info, ucontext_t* uc) {
    if (lift_fatal_note[0] != '\0') dprintf(fd, "%s\n", lift_fatal_note);
    {
        // Memory at the moment of the crash (signal-safe reads only: a mach call and atomics, no locks).
        long live = 0;
        long long decoded = 0, reserved = 0;
        valkyrie::audio::custom_audio_stats(&live, &decoded, &reserved);
        dprintf(fd, "memory: frame=%d footprint=%lldMB audio_buffers=%ld decoded=%lldMB reserved=%lldMB\n", g_frame_no,
                process_footprint() >> 20, live, decoded >> 20, reserved >> 20);
    }
#if defined(__APPLE__)
    void* const pc = (void*)uc->uc_mcontext->__ss.__pc;
    void* const lr = (void*)uc->uc_mcontext->__ss.__lr;
#elif defined(__aarch64__)
    void* const pc = (void*)uc->uc_mcontext.pc;
    void* const lr = (void*)uc->uc_mcontext.regs[30];
#elif defined(__x86_64__)
    void* const pc = (void*)uc->uc_mcontext.gregs[REG_RIP];
    void* const lr = nullptr;  // no link register; the backtrace below has the callers
#else
    void* const pc = nullptr;
    void* const lr = nullptr;
#endif
    dprintf(fd, "crash: sig=%d addr=%p pc=%p lr=%p\n", sig, info->si_addr, pc, lr);
#if defined(__APPLE__)
    for (int i = 0; i < 29; ++i) dprintf(fd, "  x%d=%#llx%s", i, uc->uc_mcontext->__ss.__x[i], (i % 4 == 3) ? "\n" : "");
#elif defined(__aarch64__)
    for (int i = 0; i < 29; ++i)
        dprintf(fd, "  x%d=%#llx%s", i, (unsigned long long)uc->uc_mcontext.regs[i], (i % 4 == 3) ? "\n" : "");
#endif
    dprintf(fd, "\n");
    Dl_info di;
    if (pc != nullptr && dladdr(pc, &di) && di.dli_sname)
        dprintf(fd, "  pc sym=%s + %ld\n", di.dli_sname, (long)((char*)pc - (char*)di.dli_saddr));
    if (lr != nullptr && dladdr(lr, &di) && di.dli_sname)
        dprintf(fd, "  lr sym=%s + %ld\n", di.dli_sname, (long)((char*)lr - (char*)di.dli_saddr));
    void* frames[64];
    int n = backtrace(frames, 64);
    backtrace_symbols_fd(frames, n, fd);
}

static void crash_signal_handler(int sig, siginfo_t* info, void* ctx) {
    auto* uc = static_cast<ucontext_t*>(ctx);
    crash_report(STDERR_FILENO, sig, info, uc);
    if (g_crash_log_path[0] != '\0') {
        const int fd = open(g_crash_log_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0) {
            crash_report(fd, sig, info, uc);
            close(fd);
        }
    }
    _exit(128 + sig);
}

static void install_crash_handler() {
    // Run the crash handler on its own stack so a stack overflow (runaway recursion in lifted code) still reports.
    static unsigned char crash_stack[1 << 18];
    stack_t alt{};
    alt.ss_sp = crash_stack;
    alt.ss_size = sizeof(crash_stack);
    sigaltstack(&alt, nullptr);
    struct sigaction sa{};
    sa.sa_sigaction = crash_signal_handler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, nullptr);
    sigaction(SIGBUS, &sa, nullptr);
    sigaction(SIGILL, &sa, nullptr);
    sigaction(SIGTRAP, &sa, nullptr);
    sigaction(SIGABRT, &sa, nullptr);
}
#endif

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

// For lift/lib_game_center_port.cpp: a short notice in the window title (achievement unlocked), cleared after a while.
void valkyrie_title_notice(const std::string& text) { set_ps1_status(text); }

void on_files_dropped(const std::vector<std::string>& paths) {
    if (g_ps1_running.exchange(true)) return;  // one import at a time
    set_ps1_status("importing PS1 sound effects...");
    std::thread([paths] {
        const std::string cache = valkyrie::ps1::default_cache_path();
        const valkyrie::ps1::ImportStats st = valkyrie::ps1::import_sounds(
            paths, valkyrie_asset_root() + "/soundData.cpk", cache,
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

// F9: the win button in a battle while cheats.win_battle is on; otherwise PS1 sound effects on / off, to compare
// with the Android ones.
void on_toggle_ps1_sounds() {
    if (valkyrie_cheat_win_battle()) return;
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
// --import-ps1 [--sfx] [--music] [--voices] [--overwrite] [--jobs N] <disc image>...: renders audio from the player's
// own PS1 discs into the custom audio folders (ps1/ps1_import.h), then exits. Each image's release (US / Japan) and
// disc number are read from the disc. With no part named, only the sound effects are imported. Progress goes to
// stdout as "progress <0..1> <text>" lines for the launcher, and the result as "result <text>" lines.
int run_ps1_import(const std::vector<std::string>& args) {
    valkyrie::ps1::ImportOptions o;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        if (a == "--sfx") o.sound_effects = true;
        else if (a == "--music") o.music = true;
        else if (a == "--voices") o.japanese_voices = true;
        else if (a == "--overwrite") o.overwrite = true;
        else if (a == "--jobs" && i + 1 < args.size()) o.jobs = std::atoi(args[++i].c_str());
        else {
            valkyrie::ps1::VpDisc disc;
            if (!disc.open(a)) {
                std::fprintf(stdout, "result %s: %s\n", a.c_str(), disc.error().c_str());
                continue;
            }
            (disc.region() == valkyrie::ps1::Region::kJapan ? o.jp_discs : o.us_discs).push_back(a);
            std::fprintf(stdout, "progress 0 %s: %s disc %d\n", a.c_str(),
                         disc.region() == valkyrie::ps1::Region::kJapan ? "Japanese" : "US", disc.disc_number());
        }
    }
    if (!o.sound_effects && !o.music && !o.japanese_voices) o.sound_effects = true;
    if (o.us_discs.empty() && o.jp_discs.empty()) {
        std::fprintf(stderr, "usage: valkyrie_game --import-ps1 [--sfx] [--music] [--voices] [--overwrite] <disc image>...\n"
                             "  images: .cue (with its .bin), .bin, .iso or .chd of Valkyrie Profile (PS1, US or Japan)\n");
        std::fprintf(stdout, "result no Valkyrie Profile disc image given\n");
        return 2;
    }
    auto folder = [](const char* env, const char* name) {
        const char* e = std::getenv(env);
        if (e != nullptr && *e != '\0') return std::string(e);
        const char* save = std::getenv("VALKYRIE_SAVE_DIR");
        return std::string(save != nullptr && *save != '\0' ? save : ".") + "/" + name;
    };
    o.sfx_folder = folder("VALKYRIE_CUSTOM_SFX", "custom-sfx");
    o.bgm_folder = folder("VALKYRIE_CUSTOM_BGM", "custom-bgm");
    o.undub_folder = folder("VALKYRIE_CUSTOM_UNDUB", "custom-undub");
    o.sound_cpk = valkyrie_asset_root() + "/soundData.cpk";
    o.sound_cache = valkyrie::ps1::default_cache_path();
    std::vector<std::string> summary;
    const bool ok = valkyrie::ps1::run_import(o, [](double f, const std::string& line) {
        std::fprintf(stdout, "progress %.4f %s\n", f, line.c_str());
        std::fflush(stdout);
    }, &summary);
    for (const std::string& line : summary) std::fprintf(stdout, "result %s\n", line.c_str());
    std::fflush(stdout);
    return ok ? 0 : 1;
}

// --import-video [--android] [--ps1] [--overwrite] <disc image>...: writes video files into the custom-videos folder
// (movie/video_import.h), then exits. Progress and result lines as --import-ps1 prints them.
int run_video_import(const std::vector<std::string>& args) {
    valkyrie::movie::VideoImportOptions o;
    for (const std::string& a : args) {
        if (a == "--android") o.android = true;
        else if (a == "--ps1") o.ps1 = true;
        else if (a == "--overwrite") o.overwrite = true;
        else {
            valkyrie::ps1::VpDisc disc;
            if (!disc.open(a)) {
                std::fprintf(stdout, "result %s: %s\n", a.c_str(), disc.error().c_str());
                continue;
            }
            (disc.region() == valkyrie::ps1::Region::kJapan ? o.jp_discs : o.us_discs).push_back(a);
        }
    }
    if (!o.android && !o.ps1) {
        std::fprintf(stderr, "usage: valkyrie_game --import-video [--android] [--ps1] [--overwrite] <disc image>...\n");
        return 2;
    }
    const char* folder = std::getenv("VALKYRIE_CUSTOM_VIDEOS");
    // Beside the launcher's custom-sfx in every build (a developer build does not set VALKYRIE_CUSTOM_VIDEOS).
    const std::string root = valkyrie_paths().custom_root;
    o.folder = folder != nullptr && *folder != '\0' ? std::string(folder)
                                                    : (root.empty() ? std::string(".") : root) + "/custom-videos";
    o.movie_cpk = valkyrie_asset_root() + "/movieData.cpk";
    std::vector<std::string> summary;
    const bool ok = valkyrie::movie::import_videos(o, [](double f, const std::string& line) {
        std::fprintf(stdout, "progress %.4f %s\n", f, line.c_str());
        std::fflush(stdout);
    }, &summary);
    for (const std::string& line : summary) std::fprintf(stdout, "result %s\n", line.c_str());
    std::fflush(stdout);
    return ok ? 0 : 1;
}

// The game's layout width in design units: 1280, or wider for a wider aspect ratio (21:9: about 1680).
float valkyrie_layout_width() { return g_view_scale > 0 ? static_cast<float>(g_view_width) / g_view_scale : 1280.0f; }

// --volume-test <file> <music|sfx|voice> (the launcher's volume test on its Audio page): plays one sample of that kind
// once, through the game's mixer and its custom-audio rules (PS1 music and sound effects, Japanese voices, as the
// settings have them): a music track (to its end, no loop), a menu sound, or a voice line from soundData.cpk.
// <file> holds "<music> <sfx> <voice>" (0-100), read every 0.05 s so a slider moved while it plays applies at once;
// "stop", or the file gone, ends it early.
// The gains follow the game's at those settings: music v/100 (changeBGMVolume), menu sounds about 1.41 x v/100
// capped at 1 (playSE's level x (sin + cos) of its pan), voice lines v/100.
int run_volume_test(const std::string& control, const std::string& kind) {
    valkyrie::cpk::Archive cpk;
    if (!cpk.open(valkyrie_asset_root() + "/soundData.cpk")) {
        std::fprintf(stderr, "volume test: cannot open soundData.cpk in %s\n", valkyrie_asset_root().c_str());
        return 1;
    }
    auto load = [&](int id) {
        const valkyrie::cpk::Entry* e = cpk.find_by_id(static_cast<std::uint32_t>(id));
        return e != nullptr ? cpk.read(*e) : std::vector<unsigned char>();
    };
    constexpr int kMusicTrack = 2;     // Sound Mode track 2
    constexpr int kSound = 183;        // a menu sound (soundData.cpk ID)
    constexpr int kLine = 379;         // a voice line (soundData.cpk ID)
    const int which = kind == "music" ? 0 : kind == "sfx" ? 1 : 2;
    const int voice = which == 0 ? 0 : which == 1 ? 4 : 20;  // a BGM, an SE and a game SE player
    std::int32_t music_id = 0, music_seconds = 0;
    std::memcpy(&music_id, &LIFT_DATA_AT(0xaccd68UL + (kMusicTrack - 1) * 12UL), sizeof music_id);  // soundTable
    std::memcpy(&music_seconds, &LIFT_DATA_AT(0xaccd68UL + (kMusicTrack - 1) * 12UL + 4), sizeof music_seconds);
    const std::vector<unsigned char> data = load(which == 0 ? music_id : which == 1 ? kSound : kLine);
    std::fprintf(stderr, "volume test: %s, %zu bytes\n", kind.c_str(), data.size());
    if (data.empty()) return 1;
    int vol[3] = {50, 50, 50};
    auto read_control = [&]() {
        FILE* f = std::fopen(control.c_str(), "rb");
        if (f == nullptr) return false;
        char buf[64] = {};
        const std::size_t n = std::fread(buf, 1, sizeof buf - 1, f);
        std::fclose(f);
        buf[n] = '\0';
        if (std::strncmp(buf, "stop", 4) == 0) return false;
        int m = 0, e = 0, v = 0;
        if (std::sscanf(buf, "%d %d %d", &m, &e, &v) == 3) {
            vol[0] = std::clamp(m, 0, 100);
            vol[1] = std::clamp(e, 0, 100);
            vol[2] = std::clamp(v, 0, 100);
        }
        return true;
    };
    auto gain = [&]() {
        const float x = static_cast<float>(vol[which]) / 100.0f;
        return which == 1 ? std::min(1.0f, x * 1.41421356f) : x;
    };
    if (!read_control()) return 0;
    namespace au = valkyrie::audio;
    au::set_loop_limit(voice, -2);  // once: the loop points are ignored
    if (!au::play(voice, data.data(), data.size(), gain(), 0.0f, which == 0 ? kMusicTrack : 0, which == 1 ? kSound : 0,
                  which == 2 ? kLine : 0))
        return 1;
    au::set_loop_limit(voice, -2);
    // The music's end: its Sound Mode length (a PS1 file plays as a whole-file loop, so the time decides).
    const std::int64_t music_end_ms = music_seconds > 0 ? static_cast<std::int64_t>(music_seconds) * 1000 : 0;
    for (int tick = 0; tick < 12000; ++tick) {  // 0.05 s each, at most 10 minutes
        if (!read_control()) break;
        au::set_volume(voice, gain());
        if (tick > 4 && au::status(voice) != au::kPlaying) break;
        if (which == 0 && music_end_ms > 0 && au::time_ms(voice) >= music_end_ms) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    au::stop(voice);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return 0;
}

int main(int argc, char** argv) {
    valkyrie_apply_paths();  // portable install, or the player's data folder (src/user_paths.h)
#ifdef _WIN32
    set_default_save_dir();
    std::setvbuf(stderr, nullptr, _IONBF, 0);
#elif defined(__linux__)
    // Linux: saves in $XDG_DATA_HOME/ValkyrieProfileRecomp (~/.local/share/ValkyrieProfileRecomp), the save code's
    // VALKYRIE_SAVE_DIR set here when the player has not (it falls back to the macOS folder otherwise).
    if (const char* d = std::getenv("VALKYRIE_SAVE_DIR"); d == nullptr || *d == '\0') {
        std::string base;
        if (const char* x = std::getenv("XDG_DATA_HOME"); x != nullptr && *x != '\0') {
            base = x;
        } else if (const char* home = std::getenv("HOME"); home != nullptr && *home != '\0') {
            base = std::string(home) + "/.local/share";
        }
        if (!base.empty()) {
            ::mkdir(base.c_str(), 0755);
            const std::string dir = base + "/ValkyrieProfileRecomp";
            ::mkdir(dir.c_str(), 0755);
            ::setenv("VALKYRIE_SAVE_DIR", dir.c_str(), 0);
        }
    }
#endif
    // VALKYRIE_DUMP_FNTABLE=<file>: write every registered code address (one hex vaddr per line) and exit.
    // Used to check that translated code never calls an address with no host function.
    if (const char* path = std::getenv("VALKYRIE_DUMP_FNTABLE"); path != nullptr && *path != '\0') {
        if (FILE* f = std::fopen(path, "w")) {
            for (const auto& entry : lift_fn_table()) std::fprintf(f, "0x%lx\n", entry.first);
            std::fclose(f);
        }
        return 0;
    }
    {
        std::string dir;
        if (const char* d = std::getenv("VALKYRIE_SAVE_DIR"); d != nullptr && *d != '\0') {
            dir = d;
        } else if (const char* home = std::getenv("HOME"); home != nullptr) {
#ifdef __APPLE__
            dir = std::string(home) + "/Library/Application Support/ValkyrieProfileRecomp";
#endif
        }
        // crash.log and memory.log go in <save folder>/logs, beside game.log (the output the launcher keeps).
        if (!dir.empty()) {
            dir += "/logs";
            std::error_code ec;
            std::filesystem::create_directories(std::filesystem::u8path(dir), ec);
            std::snprintf(g_crash_log_path, sizeof g_crash_log_path, "%s/crash.log", dir.c_str());
        }
        memory_monitor_start();
    }
    install_crash_handler();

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

    std::fprintf(stderr, "Lenneth Recomp %s\n", VALKYRIE_VERSION_STRING);
    const bool windowed = windowed_from_args(argc, argv);
    std::string image_arg;  // a data image given on the command line (developer use)
    std::vector<std::string> apk_args;  // APK files or folders to import the game data from (also files dropped on it)
    std::vector<std::string> ps1_images;  // --import-ps1 [options] <disc image>...: import PS1 audio, then exit
    bool import_ps1 = false;
    bool import_video = false;
    std::vector<std::string> video_args;  // --import-video ...: write video files, then exit
    bool import_only = false;  // --import-only: import the game data from the APKs given, then exit (the launcher)
    std::string volume_test, volume_kind = "music";  // --volume-test <file> <kind>: the launcher's volume test
    std::string aspect;      // --aspect <auto|W:H>: this run only; empty = the saved choice
    std::string resolution;  // --resolution <height>: likewise
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (import_ps1) {
            ps1_images.push_back(arg);
        } else if (arg == "--import-ps1") {
            import_ps1 = true;
        } else if (arg == "--import-video") {
            import_video = true;
            video_args.assign(argv + i + 1, argv + argc);  // the rest are its own
            break;
        } else if (arg == "--import-only") {
            import_only = true;
        } else if (arg == "--volume-test" && i + 1 < argc) {
            volume_test = argv[++i];
            if (i + 1 < argc && argv[i + 1][0] != '-') volume_kind = argv[++i];
        } else if (arg == "--aspect" && i + 1 < argc) {
            aspect = argv[++i];
        } else if (arg.rfind("--aspect=", 0) == 0) {
            aspect = arg.substr(9);
        } else if (arg == "--resolution" && i + 1 < argc) {
            resolution = argv[++i];
        } else if (arg.rfind("--resolution=", 0) == 0) {
            resolution = arg.substr(13);
        } else if (valkyrie_is_apk_arg(arg) || (import_only && arg[0] != '-')) {
            apk_args.push_back(arg);  // with --import-only a missing file is reported, not taken for a data image
        } else if (arg != "--window" && arg != "--headless") {
            image_arg = arg;
        }
    }
    HostViewSize view;
    if (!host_view_size(aspect, resolution, windowed, &view)) {
        return 2;
    }
    g_view_width = view.surface_w;
    g_view_height = view.surface_h;
    g_view_scale = static_cast<float>(view.surface_h) / view.layout_h;
    if (image_arg.empty() && !valkyrie_prepare_game_data(apk_args)) {
        if (import_only) {
            const std::string& why = valkyrie_game_data_error();
            std::fprintf(stdout, "result %s\n", why.empty() ? "the game data was not imported (see the log)" : why.c_str());
        }
        return 1;
    }
    if (import_only) {
        std::fprintf(stdout, "result game data ready in %s\n", valkyrie_asset_root().c_str());
        return 0;
    }
    const std::string image = image_arg.empty() ? valkyrie_data_image_path() : image_arg;
    const char* image_path = image.c_str();
    if (lift_data_load(image_path) != 0) {
        std::fprintf(stderr, "failed to load data image: %s\n", image_path);
        return 1;
    }
    std::fprintf(stderr, "data image loaded: %s\n", image_path);
    if (import_ps1) {
        return run_ps1_import(ps1_images);
    }
    if (import_video) {
        return run_video_import(video_args);
    }
    if (!volume_test.empty()) return run_volume_test(volume_test, volume_kind);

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
    lift_run_mixed_static_inits();
    lift_register_initvars();

    JavaVM vm{};
    valkyrie_ps1_texture_filter_install();  // before the PS1 GPU compiles its shaders (lift/ps1_texture_filter_port.cpp)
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
    // VALKYRIE_FRAMES, if set), presenting each frame. Lib_SceneManager::update runs 60 / fps logic ticks per call
    // (2 at the game's 30 fps), as on Android, where the Java renderer calls nativeRender at the interval the game
    // asked for with setAnimationInterval (Director +0x100, 1/30 s). The windowed loop paces itself to that interval;
    // at 60 Hz the game ran at double speed. The window's frames are locked to the display's refresh and the loop runs
    // with a real-time thread policy (src/frame_pacer.h). Headless runs stay paced to 60 Hz by a plain timer: the ticks
    // per iteration are the same for any dt below 1/20 s, so scripted frame numbers mean the same thing either way.
    const char* frames_env = std::getenv("VALKYRIE_FRAMES");
    const int frame_count = windowed && (frames_env == nullptr || *frames_env == '\0') ? -1 : frame_count_from_env();
    const HostInputSink sink{on_host_touch, dispatch_key, valkyrie_scroll_wheel, valkyrie_scroll_stick, on_files_dropped,
                            on_toggle_ps1_sounds, on_left_stick, on_controller_present, on_right_stick};
    const std::vector<ScriptedInput> script = scripted_input_from_env();
    using Clock = std::chrono::steady_clock;
    auto next_frame = Clock::now();
    FramePacerStep pace{frame_pacer_ns(next_frame), 0, 0, false};
    FramePacerSwap pace_swap;
    // VALKYRIE_PACING=timer: the old plain-timer loop (no vsync lock, no real-time policy), for comparison.
    const char* pacing_env = std::getenv("VALKYRIE_PACING");
    const bool use_pacer = pacing_env == nullptr || std::strcmp(pacing_env, "timer") != 0;
    const bool use_rt = use_pacer;
    // VALKYRIE_PACING_TEST_HZ=<hz>: headless runs take the windowed pacing path against a synthetic display.
    const bool paced = use_pacer && (windowed || std::getenv("VALKYRIE_PACING_TEST_HZ") != nullptr);
    if (windowed && use_pacer) {
        frame_pacer_start_display_link();
        if (int cx = 0, cy = 0; host_window_center(&cx, &cy)) frame_pacer_follow_display(cx, cy);
    }
    bool swaps_vsynced = true;  // the swap interval set when the context was created
    for (int frame = 0; frame_count < 0 || frame < frame_count; ++frame) {
#ifdef __APPLE__
        const FrameAutoreleasePool frame_pool;
#endif
        g_frame_no = frame;
        const auto t_frame_start = Clock::now();
        // VALKYRIE_TRACE_SLOW=<ms>: logs frames whose whole loop iteration took longer than that.
        {
            static const int slow_ms = std::getenv("VALKYRIE_TRACE_SLOW") ? std::atoi(std::getenv("VALKYRIE_TRACE_SLOW")) : 0;
            static auto last = std::chrono::steady_clock::now();
            const auto now = std::chrono::steady_clock::now();
            const long ms = static_cast<long>(std::chrono::duration_cast<std::chrono::milliseconds>(now - last).count());
            if (slow_ms > 0 && frame > 0 && ms > slow_ms) std::fprintf(stderr, "slow frame %d: %ld ms\n", frame - 1, ms);
            last = now;
        }
        // The title screen has appeared (checked every frame: keys are taps until then, see dispatch_key).
        if (!g_title_seen && title_menu_active()) g_title_seen = true;
        update_arrow_tap();
        update_prompt_nav();
        update_map_camera();
        if (windowed && !host_window_pump(sink)) {
            break;
        }
        if (int cx = 0, cy = 0; windowed && frame % 30 == 0 && host_window_center(&cx, &cy)) {
            frame_pacer_follow_display(cx, cy);  // the window may have moved to another display
        }
        run_scripted_input(script, frame);
        update_pad_button_fade();
        update_battle_controller_ui();
        // VALKYRIE_TEST_AUTOSAVE=<frame> (headless tests): sets the autosave flag at that frame, as Field::MapChange does;
        // Field::CampCheck then saves to slot 0 (VP_SaveDataHead_00 / VP_SaveDataMain_00) when camping is allowed. With
        // VALKYRIE_TEST_AUTOSAVE_NOW=1 CVPDataBase::AutoSave is called at once instead.
        if (static const int autosave_at = std::getenv("VALKYRIE_TEST_AUTOSAVE") ? std::atoi(std::getenv("VALKYRIE_TEST_AUTOSAVE")) : -1;
            frame == autosave_at && vp_database() != nullptr) {
            if (std::getenv("VALKYRIE_TEST_AUTOSAVE_NOW") != nullptr) {
                reinterpret_cast<void (*)(void*)>(lift_resolve(0x3220c4UL))(vp_database());  // CVPDataBase::AutoSave
                std::fprintf(stderr, "autosave called at frame %d: save thread busy %d, queued %ld\n", frame,
                             LIFT_DATA_AT(0xb240e0),
                             static_cast<long>((*reinterpret_cast<unsigned long*>(&LIFT_DATA_AT(0xb240d0)) -
                                                *reinterpret_cast<unsigned long*>(&LIFT_DATA_AT(0xb240c8))) / 0x20));
            } else {
                vp_database()[0x9f8] = 1;
                std::fprintf(stderr, "autosave flag set at frame %d\n", frame);
            }
        }
        trace_pad_alpha(frame);
        trace_script(frame);
        update_ps1_title(windowed);
        if (const char* dump = std::getenv("VALKYRIE_DUMP_SCENE"); dump != nullptr && std::atoi(dump) == frame + 1) {
            unsigned char* dir = director();
            dump_node(dir != nullptr ? *reinterpret_cast<unsigned char**>(dir + 0x140) : nullptr, 0);
        }
        native_render();
        if (g_fast_forward > 0 && fast_forward_enabled() && fast_forward_allowed()) {
            valkyrie_draw_fast_forward_icon(g_view_width, g_view_height);
        }
        dump_periodic_frame(frame + 1);
        valkyrie_scroll_frame();
        valkyrie_movie_frame(g_host_frame_ticks);
        valkyrie_pad_nav_set_onscreen_only(battle_main() != nullptr);
        valkyrie_pad_nav_set_controller(g_controller_present);
        update_dpad_walk();
        valkyrie_field_select_new_frame();
        valkyrie_settings_frame();
        {
            // The battle menu opening while the keys or a controller are in use focuses its first button (End Turn).
            static bool menu_was_open = false;
            const bool menu_open = battle_menu_open();
            if (menu_open && !menu_was_open && !g_pad_touch_override) valkyrie_pad_nav_menu_opened();
            menu_was_open = menu_open;
        }
        valkyrie_pad_nav_set_auto_focus(!g_pad_touch_override && (!pad_scene_active() || g_prompt_nav ||
                                                                  battle_menu_open() || battle_tutorial_open()));
        if (valkyrie_app_terminate_requested()) {
            break;  // "Close the app?" -> Yes (lift/app_terminate_port.cpp)
        }
        // display.vsync (vp-settings.ini, the Display menu): off, swaps do not wait for the display and the loop is
        // paced by the timer alone.
        bool vsync_on = true;
        vp_settings_bool("display.vsync", &vsync_on);
        // Fast-forward: level N of 3 runs N/3 of input.fast_forward_speed (2-20); music, voices and movie soundtracks
        // play at speed^(ln 3 / ln 20), so 20x sounds 3x. A movie's pictures run at its soundtrack's rate to stay in
        // step. About 60 frames a second is shown, without waiting for the display.
        double speed = 1.0, audio_rate = 1.0;
        if (g_fast_forward > 0 && !fast_forward_enabled()) g_fast_forward = 0;  // switched off in the settings
        if (g_fast_forward > 0 && fast_forward_allowed()) {
            int chosen = 3;
            vp_settings_int("input.fast_forward_speed", &chosen);
            speed = std::max(1.0, std::max(2, std::min(20, chosen)) * g_fast_forward / 3.0);
            audio_rate = std::pow(speed, std::log(3.0) / std::log(20.0));
        }
        // In the game the extra speed is extra logic ticks per frame. A movie's pictures, and a moment when the game
        // forbids skipping frames, need the loop itself to run faster.
        const bool movie = valkyrie_movie_playing();
        const bool by_ticks = !movie && valkyrie_frame_skip_allowed;
        valkyrie_fast_forward_ticks = by_ticks ? speed : 1.0;
        const double loop_speed = by_ticks ? 1.0 : movie ? audio_rate : speed;
        valkyrie::audio::set_speed(audio_rate);
        if (loop_speed > 1.0) vsync_on = false;
        static auto last_shown = Clock::now();
        const bool show = loop_speed <= 1.0 || t_frame_start - last_shown >= std::chrono::microseconds(16000);
        if (show) last_shown = t_frame_start;
        if (windowed && vsync_on != swaps_vsynced) {
            swaps_vsynced = vsync_on;
            eglSwapInterval(g_display, vsync_on ? 1 : 0);
        }
        const auto t_before_swap = Clock::now();
        if (paced) {
            // Work longer than one refresh (120 Hz displays): swap at a fixed refresh within the frame.
            pace_swap.add_work(frame_pacer_ns(t_before_swap) - frame_pacer_ns(t_frame_start));
            const FramePacerVsync vsync =
                vsync_on ? frame_pacer_vsync(frame_pacer_ns(t_before_swap)) : FramePacerVsync{};
            if (const std::int64_t hold = vsync.valid ? pace_swap.hold_until(pace, vsync.period_ns) : 0;
                hold > frame_pacer_ns(t_before_swap)) {
                std::this_thread::sleep_until(
                    Clock::time_point(std::chrono::duration_cast<Clock::duration>(std::chrono::nanoseconds(hold))));
            }
        }
        if (windowed) {
            if (show) eglSwapBuffers(g_display, g_surface);
            if (frame == 0) host_window_show();  // the window opens hidden until there is a picture
        } else {
            std::fprintf(stderr, "frame %d rendered\n", frame + 1);
        }
        const auto t_after_swap = Clock::now();
        long period_us = 1000000 / 60;
        if (windowed) {
            const unsigned char* dir = director();
            const float interval = dir != nullptr ? *reinterpret_cast<const float*>(dir + 0x100) : 0.0f;
            if (interval > 1.0f / 61.0f && interval < 1.0f / 14.0f) {
                period_us = static_cast<long>(interval * 1e6f);
            }
        }
        g_host_frame_ticks = std::max(1, static_cast<int>(std::lround(period_us * 60 / 1e6)));
        // Fast-forward rarely sleeps, which a real-time thread must: an ordinary one meanwhile.
        const long rt_wanted = speed > 1.0 ? 0 : period_us;
        if (static long rt_period = 0; rt_wanted != rt_period && use_rt) {
            rt_period = rt_wanted;
            if (!frame_pacer_set_realtime(static_cast<std::int64_t>(rt_wanted) * 1000) && frame == 0) {
                std::fprintf(stderr, "frame pacing: real-time thread policy not available\n");
            }
        }
        period_us = static_cast<long>(period_us / loop_speed);
        const auto now = Clock::now();
        if (paced) {
            // Locked to the display's refresh (src/frame_pacer.h).
            const std::int64_t now_ns = frame_pacer_ns(now);
            pace = frame_pacer_next(pace.target_ns, static_cast<std::int64_t>(period_us) * 1000, now_ns,
                                    vsync_on ? frame_pacer_vsync(now_ns) : FramePacerVsync{});
            next_frame = Clock::time_point(std::chrono::duration_cast<Clock::duration>(std::chrono::nanoseconds(pace.target_ns)));
        } else {
            next_frame += std::chrono::microseconds(period_us);
        }
        const auto sleep_target = next_frame;
        if (next_frame > now) {
            std::this_thread::sleep_until(next_frame);
        } else if (!paced && now - next_frame > std::chrono::milliseconds(100)) {
            next_frame = now;  // fell behind (breakpoint, load stall): do not try to catch up
        }
        trace_pacing(frame, t_frame_start, t_before_swap, t_after_swap, now, sleep_target,
                     paced ? static_cast<long>(pace.period_ns / 1000) : period_us, paced ? pace.refreshes : 0);
    }
    if (windowed) {
        host_window_close();
    } else {
        report_frame_pixels();
    }
    return 0;
}
