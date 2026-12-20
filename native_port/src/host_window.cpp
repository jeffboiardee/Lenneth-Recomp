#include "host_window.h"

#include <SDL.h>
#include <SDL_syswm.h>

#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <unordered_map>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CGGeometry.h>
#include <objc/message.h>
#include <objc/runtime.h>
#endif

// cocos2d::EventKeyboard::KeyCode values used by the game (cocos2d-x 3.x enum order). getKeyboardMask (ELF 0x3d4f24)
// maps: arrows / digits 2,4,6,8 = D-pad; x z a s = face buttons (which is confirm depends on the game's button
// setting); SPACE = START; ALT = SELECT; SHIFT/RSHIFT = L1/R1; CTRL/RCTRL = L2/R2; TAB ESC F1 F2 BACKSPACE = menus.
namespace keycode {
constexpr int kEscape = 6, kTab = 8, kReturn = 10, kShift = 12, kRightShift = 13, kCtrl = 14,
              kRightCtrl = 15, kAlt = 16, kRightAlt = 17, kLeft = 26, kRight = 27, kUp = 28, kDown = 29, kF1 = 47,
              kSpace = 59, kDigit0 = 76, kLetterA = 124;
}  // namespace keycode

namespace {

SDL_Window *g_window = nullptr;
SDL_MetalView g_metal_view = nullptr;
SDL_GameController *g_pad = nullptr;
int g_surface_w = 0;
int g_surface_h = 0;
bool g_mouse_down = false;

int cocos_key(SDL_Keycode k) {
    using namespace keycode;
    if (k >= SDLK_a && k <= SDLK_z) return kLetterA + (k - SDLK_a);
    if (k >= SDLK_0 && k <= SDLK_9) return kDigit0 + (k - SDLK_0);
    if (k >= SDLK_F1 && k <= SDLK_F12) return kF1 + (k - SDLK_F1);
    switch (k) {
        case SDLK_ESCAPE: return kEscape;
        case SDLK_BACKSPACE: return kEscape;  // Back, like Escape (the game only handles BACK = 6)
        case SDLK_TAB: return kTab;
        case SDLK_RETURN: return kReturn;
        case SDLK_LSHIFT: return kShift;
        case SDLK_RSHIFT: return kRightShift;
        case SDLK_LCTRL: return kCtrl;
        case SDLK_RCTRL: return kRightCtrl;
        case SDLK_LALT: return kAlt;
        case SDLK_RALT: return kRightAlt;
        case SDLK_LEFT: return kLeft;
        case SDLK_RIGHT: return kRight;
        case SDLK_UP: return kUp;
        case SDLK_DOWN: return kDown;
        case SDLK_SPACE: return kSpace;
        case SDLK_KP_2: return kDigit0 + 2;
        case SDLK_KP_4: return kDigit0 + 4;
        case SDLK_KP_6: return kDigit0 + 6;
        case SDLK_KP_8: return kDigit0 + 8;
        default: return -1;
    }
}

// Controller buttons as the keys the game already understands (south = x, east = z, west = a, north = s).
int pad_key(Uint8 button) {
    using namespace keycode;
    switch (button) {
        case SDL_CONTROLLER_BUTTON_A: return kLetterA + ('x' - 'a');
        case SDL_CONTROLLER_BUTTON_B: return kLetterA + ('z' - 'a');
        case SDL_CONTROLLER_BUTTON_X: return kLetterA + ('a' - 'a');
        case SDL_CONTROLLER_BUTTON_Y: return kLetterA + ('s' - 'a');
        case SDL_CONTROLLER_BUTTON_DPAD_UP: return kUp;
        case SDL_CONTROLLER_BUTTON_DPAD_DOWN: return kDown;
        case SDL_CONTROLLER_BUTTON_DPAD_LEFT: return kLeft;
        case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return kRight;
        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: return kShift;
        case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return kRightShift;
        case SDL_CONTROLLER_BUTTON_START: return kSpace;
        case SDL_CONTROLLER_BUTTON_BACK: return kAlt;
        default: return -1;
    }
}

// Analog triggers as L2/R2 and the left stick as the D-pad, with press/release edges.
void pump_axes(const HostInputSink &sink) {
    if (g_pad == nullptr || !sink.key) return;
    struct AxisKey { SDL_GameControllerAxis axis; bool negative; int key; bool down; };
    static AxisKey keys[] = {
        {SDL_CONTROLLER_AXIS_TRIGGERLEFT, false, keycode::kCtrl, false},
        {SDL_CONTROLLER_AXIS_TRIGGERRIGHT, false, keycode::kRightCtrl, false},
        {SDL_CONTROLLER_AXIS_LEFTX, true, keycode::kLeft, false},
        {SDL_CONTROLLER_AXIS_LEFTX, false, keycode::kRight, false},
        {SDL_CONTROLLER_AXIS_LEFTY, true, keycode::kUp, false},
        {SDL_CONTROLLER_AXIS_LEFTY, false, keycode::kDown, false},
    };
    for (AxisKey &k : keys) {
        const int v = SDL_GameControllerGetAxis(g_pad, k.axis);
        // Hysteresis: press past 16000, release only back inside 8000, so a stick resting near the threshold does not
        // chatter (each edge would move the menu focus again).
        const int threshold = k.down ? 8000 : 16000;
        const bool down = k.negative ? v < -threshold : v > threshold;
        if (down != k.down) {
            k.down = down;
            sink.key(k.key, down);
        }
    }
}

// Window coordinates to surface pixels (the window may be resized or HiDPI-scaled by the compositor).
// The picture keeps its aspect inside the window (bars on the sides or top and bottom when the window's shape differs,
// as in fullscreen on a 16:10 display): window point -> surface pixels.
void to_surface(int wx, int wy, float *x, float *y) {
    int ww = 1, wh = 1;
    SDL_GetWindowSize(g_window, &ww, &wh);
    ww = ww > 0 ? ww : 1;
    wh = wh > 0 ? wh : 1;
    const float scale = std::min(static_cast<float>(ww) / g_surface_w, static_cast<float>(wh) / g_surface_h);
    const float ox = (ww - g_surface_w * scale) / 2, oy = (wh - g_surface_h * scale) / 2;
    *x = (wx - ox) / scale;
    *y = (wy - oy) / scale;
    static const bool trace = std::getenv("VALKYRIE_TRACE_INPUT") != nullptr;
    if (trace) {
        int dw = 0, dh = 0;
#ifdef __APPLE__
        SDL_Metal_GetDrawableSize(g_window, &dw, &dh);
#endif
        std::fprintf(stderr, "input: window point (%d, %d), window %dx%d, drawable %dx%d, surface %dx%d\n", wx, wy, ww,
                     wh, dw, dh, g_surface_w, g_surface_h);
    }
}

}  // namespace

namespace {

// Display preference (fullscreen), kept in display.cfg beside the saves: VALKYRIE_SAVE_DIR, or on macOS
// ~/Library/Application Support/ValkyrieProfileRecomp (as lift/save_path_port.cpp), elsewhere SDL's pref path.
std::string display_cfg_path() {
    if (const char *dir = std::getenv("VALKYRIE_SAVE_DIR"); dir != nullptr && *dir != '\0') {
        return std::string(dir) + "/display.cfg";
    }
#ifdef __APPLE__
    if (const char *home = std::getenv("HOME"); home != nullptr) {
        return std::string(home) + "/Library/Application Support/ValkyrieProfileRecomp/display.cfg";
    }
    return "";
#else
    char *pref = SDL_GetPrefPath("", "ValkyrieProfileRecomp");
    std::string path = pref != nullptr ? std::string(pref) + "display.cfg" : "";
    SDL_free(pref);
    return path;
#endif
}

bool load_fullscreen_pref() {
    const std::string path = display_cfg_path();
    FILE *f = path.empty() ? nullptr : std::fopen(path.c_str(), "r");
    if (f == nullptr) return false;
    int on = 0;
    const bool ok = std::fscanf(f, "fullscreen=%d", &on) == 1;
    std::fclose(f);
    return ok && on != 0;
}

void save_fullscreen_pref(bool on) {
    const std::string path = display_cfg_path();
    FILE *f = path.empty() ? nullptr : std::fopen(path.c_str(), "w");
    if (f == nullptr) return;
    std::fprintf(f, "fullscreen=%d\n", on ? 1 : 0);
    std::fclose(f);
}

}  // namespace

bool host_window_is_fullscreen() {
    return g_window != nullptr && (SDL_GetWindowFlags(g_window) & SDL_WINDOW_FULLSCREEN_DESKTOP) != 0;
}

void host_window_set_fullscreen(bool on) {
    if (g_window == nullptr || on == host_window_is_fullscreen()) return;
    if (SDL_SetWindowFullscreen(g_window, on ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0) {
        std::fprintf(stderr, "SDL_SetWindowFullscreen failed: %s\n", SDL_GetError());
        return;
    }
    save_fullscreen_pref(on);
}

namespace {

#ifdef __APPLE__
// The CAMetalLayer keeps the picture's aspect when the window's shape differs (kCAGravityResizeAspect), instead of
// stretching it.
void keep_layer_aspect(void *layer) {
    if (layer == nullptr) return;
    using SetGravity = void (*)(void *, SEL, CFStringRef);
    reinterpret_cast<SetGravity>(objc_msgSend)(layer, sel_registerName("setContentsGravity:"), CFSTR("resizeAspect"));
}

// SDL resizes the layer's drawable with the window; the game draws a fixed width x height picture, so the drawable
// is put back to that size (the layer then scales it, keeping its aspect).
void pin_drawable_size() {
    if (g_metal_view == nullptr) return;
    void *layer = SDL_Metal_GetLayer(g_metal_view);
    if (layer == nullptr) return;
    int dw = 0, dh = 0;
    SDL_Metal_GetDrawableSize(g_window, &dw, &dh);
    if (dw == g_surface_w && dh == g_surface_h) return;
    using SetSize = void (*)(void *, SEL, CGSize);
    reinterpret_cast<SetSize>(objc_msgSend)(layer, sel_registerName("setDrawableSize:"),
                                            CGSizeMake(g_surface_w, g_surface_h));
}
#else
void pin_drawable_size() {}
#endif

}  // namespace

bool host_window_open(const char *title, int width, int height, void **native_window) {
    // Controller buttons by position, not by label: BUTTON_A is always the south button and BUTTON_B the east one
    // (Nintendo pads otherwise swap them to match their printed letters). East = cancel / Back in the menus.
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }
    // Resizable: the window can be resized and, on macOS, the green title-bar button makes it fullscreen.
    Uint32 flags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;
#ifdef __APPLE__
    flags |= SDL_WINDOW_METAL;
#endif
    g_window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, flags);
    if (g_window == nullptr) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }
    g_surface_w = width;
    g_surface_h = height;
#ifdef __APPLE__
    // ANGLE's Metal backend takes the view's CAMetalLayer as the native window. Without SDL_WINDOW_ALLOW_HIGHDPI the
    // layer stays at 1x, so the drawable is width x height pixels.
    g_metal_view = SDL_Metal_CreateView(g_window);
    *native_window = g_metal_view != nullptr ? SDL_Metal_GetLayer(g_metal_view) : nullptr;
    keep_layer_aspect(*native_window);
#else
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if (!SDL_GetWindowWMInfo(g_window, &info)) {
        std::fprintf(stderr, "SDL_GetWindowWMInfo failed: %s\n", SDL_GetError());
        return false;
    }
#if defined(_WIN32)
    *native_window = info.info.win.window;
#else
    *native_window = reinterpret_cast<void *>(static_cast<uintptr_t>(info.info.x11.window));
#endif
#endif
    if (*native_window == nullptr) {
        std::fprintf(stderr, "no native window handle for EGL\n");
        return false;
    }
    for (int i = 0; i < SDL_NumJoysticks() && g_pad == nullptr; ++i) {
        if (SDL_IsGameController(i)) g_pad = SDL_GameControllerOpen(i);
    }
    if (load_fullscreen_pref()) SDL_SetWindowFullscreen(g_window, SDL_WINDOW_FULLSCREEN_DESKTOP);
    return true;
}

bool host_window_pump(const HostInputSink &sink) {
    SDL_Event e;
    bool open = true;
    pin_drawable_size();  // SDL's Metal view resizes the drawable during its own layout, after the resize event
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                open = false;
                break;
            case SDL_WINDOWEVENT:
                if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e.window.event == SDL_WINDOWEVENT_RESIZED) {
                    pin_drawable_size();
                    // Fullscreen entered or left another way (the green button): remembered like F11.
                    static bool saved = false, saved_state = false;
                    const bool fs = host_window_is_fullscreen();
                    if (!saved || fs != saved_state) {
                        if (saved) save_fullscreen_pref(fs);
                        saved = true;
                        saved_state = fs;
                    }
                }
                break;
            case SDL_KEYDOWN:
            case SDL_KEYUP: {
                if (e.key.repeat) break;
                // Fullscreen on/off: F11, Alt+Return, Cmd+Return or Cmd+Ctrl+F (not passed to the game).
                const SDL_Keycode sym = e.key.keysym.sym;
                const Uint16 mod = e.key.keysym.mod;
                const bool toggle = sym == SDLK_F11 || (sym == SDLK_RETURN && (mod & (KMOD_ALT | KMOD_GUI)) != 0) ||
                                    (sym == SDLK_f && (mod & KMOD_GUI) != 0 && (mod & KMOD_CTRL) != 0);
                if (toggle) {
                    if (e.type == SDL_KEYDOWN) host_window_set_fullscreen(!host_window_is_fullscreen());
                    break;
                }
                const int k = cocos_key(e.key.keysym.sym);
                if (k >= 0 && sink.key) sink.key(k, e.type == SDL_KEYDOWN);
                break;
            }
            case SDL_MOUSEBUTTONDOWN:
            case SDL_MOUSEBUTTONUP: {
                if (e.button.button != SDL_BUTTON_LEFT || e.button.which == SDL_TOUCH_MOUSEID) break;
                float x, y;
                to_surface(e.button.x, e.button.y, &x, &y);
                g_mouse_down = e.type == SDL_MOUSEBUTTONDOWN;
                if (sink.touch) sink.touch(g_mouse_down ? 0 : 2, 0, x, y);
                break;
            }
            case SDL_MOUSEMOTION: {
                if (!g_mouse_down || e.motion.which == SDL_TOUCH_MOUSEID) break;
                float x, y;
                to_surface(e.motion.x, e.motion.y, &x, &y);
                if (sink.touch) sink.touch(1, 0, x, y);
                break;
            }
            case SDL_MOUSEWHEEL: {
                if (e.wheel.which == SDL_TOUCH_MOUSEID || !sink.wheel) break;
                float dy = e.wheel.preciseY;
                if (e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) dy = -dy;
                int mx = 0, my = 0;
                SDL_GetMouseState(&mx, &my);
                float x, y;
                to_surface(mx, my, &x, &y);
                // SDL: positive y = away from the user (scroll up); the sink wants positive = down the list.
                sink.wheel(x / g_surface_w, y / g_surface_h, -dy);
                break;
            }
            case SDL_FINGERDOWN:
            case SDL_FINGERMOTION:
            case SDL_FINGERUP: {
                // Only touchscreens: SDL also reports Mac trackpad contacts as fingers, at trackpad (not window)
                // coordinates, which would land as phantom taps (and cancel keyboard focus).
                if (SDL_GetTouchDeviceType(e.tfinger.touchId) != SDL_TOUCH_DEVICE_DIRECT) break;
                const int phase = e.type == SDL_FINGERDOWN ? 0 : e.type == SDL_FINGERMOTION ? 1 : 2;
                if (sink.touch) {
                    sink.touch(phase, static_cast<int>(e.tfinger.fingerId & 0xffff) + 1, e.tfinger.x * g_surface_w,
                               e.tfinger.y * g_surface_h);
                }
                break;
            }
            case SDL_CONTROLLERDEVICEADDED:
                if (g_pad == nullptr) g_pad = SDL_GameControllerOpen(e.cdevice.which);
                break;
            case SDL_CONTROLLERDEVICEREMOVED:
                if (g_pad != nullptr &&
                    SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(g_pad)) == e.cdevice.which) {
                    SDL_GameControllerClose(g_pad);
                    g_pad = nullptr;
                }
                break;
            case SDL_CONTROLLERBUTTONDOWN:
            case SDL_CONTROLLERBUTTONUP: {
                const int k = pad_key(e.cbutton.button);
                if (k >= 0 && sink.key) sink.key(k, e.type == SDL_CONTROLLERBUTTONDOWN);
                break;
            }
            default:
                break;
        }
    }
    pump_axes(sink);
    pin_drawable_size();
    return open;
}

void host_window_close() {
    if (g_pad != nullptr) SDL_GameControllerClose(g_pad);
#ifdef __APPLE__
    if (g_metal_view != nullptr) SDL_Metal_DestroyView(g_metal_view);
#endif
    if (g_window != nullptr) SDL_DestroyWindow(g_window);
    SDL_Quit();
    g_pad = nullptr;
    g_metal_view = nullptr;
    g_window = nullptr;
}
