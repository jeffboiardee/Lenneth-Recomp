#include "host_window.h"

#include <SDL.h>
#include <SDL_syswm.h>

#include <cstdio>
#include <cstdlib>
#include <unordered_map>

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
void to_surface(int wx, int wy, float *x, float *y) {
    int ww = 1, wh = 1;
    SDL_GetWindowSize(g_window, &ww, &wh);
    *x = static_cast<float>(wx) * g_surface_w / (ww > 0 ? ww : 1);
    *y = static_cast<float>(wy) * g_surface_h / (wh > 0 ? wh : 1);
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

bool host_window_open(const char *title, int width, int height, void **native_window) {
    // Controller buttons by position, not by label: BUTTON_A is always the south button and BUTTON_B the east one
    // (Nintendo pads otherwise swap them to match their printed letters). East = cancel / Back in the menus.
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }
    Uint32 flags = SDL_WINDOW_SHOWN;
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
    return true;
}

bool host_window_pump(const HostInputSink &sink) {
    SDL_Event e;
    bool open = true;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                open = false;
                break;
            case SDL_KEYDOWN:
            case SDL_KEYUP: {
                if (e.key.repeat) break;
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
                int mx = 0, my = 0, ww = 1, wh = 1;
                SDL_GetMouseState(&mx, &my);
                SDL_GetWindowSize(SDL_GetWindowFromID(e.wheel.windowID), &ww, &wh);
                // SDL: positive y = away from the user (scroll up); the sink wants positive = down the list.
                sink.wheel(static_cast<float>(mx) / ww, static_cast<float>(my) / wh, -dy);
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
