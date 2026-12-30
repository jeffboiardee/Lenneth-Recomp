#include "host_window.h"
#include "vp_settings.h"
#include "app_icon.h"

#ifdef _WIN32
#define SDL_MAIN_HANDLED  // main() is the program's own, not SDL2main's
#endif
#include <SDL.h>
#include <SDL_syswm.h>

#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <cctype>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <objc/message.h>
#include <objc/runtime.h>
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

// cocos2d::EventKeyboard::KeyCode values used by the game (cocos2d-x 3.x enum order). getKeyboardMask (ELF 0x3d4f24)
// maps: arrows / digits 2,4,6,8 = D-pad; x z a s = face buttons (which is confirm depends on the game's button
// setting); SPACE = START; ALT = SELECT; SHIFT/RSHIFT = L1/R1; CTRL/RCTRL = L2/R2; TAB ESC F1 F2 BACKSPACE = menus.
namespace keycode {
constexpr int kEscape = 6, kTab = 8, kReturn = 10, kShift = 12, kRightShift = 13, kCtrl = 14,
              kRightCtrl = 15, kAlt = 16, kRightAlt = 17, kPageUp = 22, kPageDown = 25, kLeft = 26, kRight = 27, kUp = 28, kDown = 29, kF1 = 47, kStickPressLeft = 240, kStickPressRight = 241,
              kSpace = 59, kDigit0 = 76, kLetterA = 124;
}  // namespace keycode
constexpr int kWinBattleKey = kHostWinBattleKey;

bool host_window_key_from_pad = std::getenv("VALKYRIE_FAKE_CONTROLLER") != nullptr;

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
    if (k == SDLK_F5) return kHostFastForwardKey;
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
        case SDLK_PAGEUP: return kPageUp;      // previous page (side arrow), else L1 (game_main.cpp)
        case SDLK_PAGEDOWN: return kPageDown;  // next page (side arrow), else R1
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
        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: return kPageUp;     // L1 / LB: previous page, or the pad's L1
        case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return kPageDown;  // R1 / RB: next page, or the pad's R1
        case SDL_CONTROLLER_BUTTON_START: return kSpace;
        case SDL_CONTROLLER_BUTTON_BACK: return kAlt;
        case SDL_CONTROLLER_BUTTON_LEFTSTICK: return kStickPressLeft;    // L3 (not a cocos key; the game sees none)
        case SDL_CONTROLLER_BUTTON_RIGHTSTICK: return kStickPressRight;  // R3
        default: return -1;
    }
}

// vp-settings.ini input bindings. Actions are the buttons of the game's pad (the keys host_window already sends):
// keyboard keys by SDL name ("X", "Return", "Left Shift", "F8", ...), controller buttons by SDL name ("a", "b", "x",
// "y", "leftshoulder", "lefttrigger", "dpup", "start", "back", ...) or by position ("south", "east", "west", "north").
// An action listed in the file loses its default keys / buttons; the others keep theirs.
struct Action {
    const char *name;
    int code;
};
const Action kActions[] = {
    {"up", keycode::kUp},
    {"down", keycode::kDown},
    {"left", keycode::kLeft},
    {"right", keycode::kRight},
    {"cross", keycode::kLetterA + ('x' - 'a')},
    {"circle", keycode::kLetterA + ('z' - 'a')},
    {"square", keycode::kLetterA + ('a' - 'a')},
    {"triangle", keycode::kLetterA + ('s' - 'a')},
    {"l1", keycode::kPageUp},
    {"r1", keycode::kPageDown},
    {"l2", keycode::kCtrl},
    {"r2", keycode::kRightCtrl},
    {"start", keycode::kSpace},
    {"select", keycode::kAlt},
    {"confirm", keycode::kReturn},  // keyboard: Return, the menus' confirm
    {"back", keycode::kEscape},     // keyboard: Escape / Backspace, BACK
    {"next", keycode::kTab},        // keyboard: Tab, next button
    {"l3", keycode::kStickPressLeft},
    {"r3", keycode::kStickPressRight},
    {"win_battle", kWinBattleKey},
    {"fast_forward", kHostFastForwardKey},
};

int action_code(const std::string &name) {
    for (const Action &a : kActions) {
        if (name == a.name) return a.code;
    }
    return -1;
}

// Physical controller inputs: SDL buttons, then the two triggers.
constexpr int kTriggerLeft = SDL_CONTROLLER_BUTTON_MAX, kTriggerRight = SDL_CONTROLLER_BUTTON_MAX + 1,
              kPhysicalCount = SDL_CONTROLLER_BUTTON_MAX + 2;

int physical_from_name(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });
    static const std::pair<const char *, const char *> kAliases[] = {
        {"south", "a"}, {"cross", "a"}, {"east", "b"}, {"circle", "b"}, {"west", "x"}, {"square", "x"},
        {"north", "y"}, {"triangle", "y"}, {"lb", "leftshoulder"}, {"l1", "leftshoulder"},
        {"rb", "rightshoulder"}, {"r1", "rightshoulder"}, {"lt", "lefttrigger"}, {"l2", "lefttrigger"},
        {"rt", "righttrigger"}, {"r2", "righttrigger"}, {"select", "back"}, {"view", "back"},
        {"share", "back"}, {"minus", "back"}, {"options", "start"}, {"menu", "start"}, {"plus", "start"},
        {"l3", "leftstick"}, {"r3", "rightstick"}, {"home", "guide"}, {"ps", "guide"},
        {"up", "dpup"}, {"down", "dpdown"}, {"left", "dpleft"}, {"right", "dpright"},
    };
    for (const auto &a : kAliases) {
        if (name == a.first) name = a.second;
    }
    if (name == "lefttrigger") return kTriggerLeft;
    if (name == "righttrigger") return kTriggerRight;
    const SDL_GameControllerButton b = SDL_GameControllerGetButtonFromString(name.c_str());
    return b == SDL_CONTROLLER_BUTTON_INVALID ? -1 : static_cast<int>(b);
}

struct Bindings {
    std::unordered_map<SDL_Keycode, int> keys;  // keyboard overrides
    std::unordered_set<int> moved_codes;        // actions whose default keys no longer apply
    int pad[kPhysicalCount];                    // controller input -> key code, -1 none
};

const Bindings &bindings() {
    static const Bindings *b = [] {
        auto *out = new Bindings;
        for (int i = 0; i < SDL_CONTROLLER_BUTTON_MAX; ++i) out->pad[i] = pad_key(static_cast<Uint8>(i));
        out->pad[kTriggerLeft] = keycode::kCtrl;
        out->pad[kTriggerRight] = keycode::kRightCtrl;
        if (!vp_settings_present()) return out;

        // Controller: confirm / cancel first (the pad's cross / circle), then the map, which may move them again.
        auto bind_pad = [&](int code, const std::vector<std::string> &names, const char *what) {
            for (int &slot : out->pad) {
                if (slot == code) slot = -1;
            }
            for (const std::string &n : names) {
                const int phys = physical_from_name(n);
                if (phys < 0) {
                    if (!n.empty()) std::fprintf(stderr, "settings: %s: unknown controller button '%s'\n", what, n.c_str());
                    continue;
                }
                out->pad[phys] = code;
            }
        };
        std::vector<std::string> names;
        if (vp_settings_strings("input.confirm_button", &names)) bind_pad(action_code("cross"), names, "input.confirm_button");
        if (vp_settings_strings("input.cancel_button", &names)) bind_pad(action_code("circle"), names, "input.cancel_button");
        for (const std::string &action : vp_settings_keys("input.controller")) {
            const int code = action_code(action);
            const std::string path = "input.controller." + action;
            if (code < 0) {
                std::fprintf(stderr, "settings: %s: unknown action\n", path.c_str());
                continue;
            }
            if (vp_settings_strings(path.c_str(), &names)) bind_pad(code, names, path.c_str());
        }
        if (vp_settings_strings("cheats.win_battle_button", &names)) {
            for (const std::string &n : names) {
                const int phys = physical_from_name(n);
                // R3 is the win button already (and outside battles it cycles the map screen's floors): left as R3.
                if (phys >= 0 && out->pad[phys] != keycode::kStickPressRight) out->pad[phys] = kWinBattleKey;
            }
        }

        auto bind_keys = [&](int code, const std::vector<std::string> &keys, const char *what) {
            out->moved_codes.insert(code);
            for (const std::string &k : keys) {
                const SDL_Keycode sym = SDL_GetKeyFromName(k.c_str());
                if (sym == SDLK_UNKNOWN) {
                    if (!k.empty()) std::fprintf(stderr, "settings: %s: unknown key '%s'\n", what, k.c_str());
                    continue;
                }
                out->keys[sym] = code;
            }
        };
        for (const std::string &action : vp_settings_keys("input.keyboard")) {
            const int code = action_code(action);
            const std::string path = "input.keyboard." + action;
            if (code < 0) {
                std::fprintf(stderr, "settings: %s: unknown action\n", path.c_str());
                continue;
            }
            if (vp_settings_strings(path.c_str(), &names)) bind_keys(code, names, path.c_str());
        }
        if (vp_settings_strings("cheats.win_battle_key", &names)) {
            for (const std::string &k : names) {
                const SDL_Keycode sym = SDL_GetKeyFromName(k.c_str());
                if (sym != SDLK_UNKNOWN) out->keys[sym] = kWinBattleKey;
            }
        }
        return out;
    }();
    return *b;
}

int bound_key(SDL_Keycode sym) {
    const Bindings &b = bindings();
    if (auto it = b.keys.find(sym); it != b.keys.end()) return it->second;
    const int code = cocos_key(sym);
    // Return and Escape also act as the pad's cross / BACK in game_main; only their own actions move them.
    return b.moved_codes.count(code) != 0 ? -1 : code;
}

int bound_pad(Uint8 button) {
    return button < SDL_CONTROLLER_BUTTON_MAX ? bindings().pad[button] : -1;
}

// Analog triggers as L2/R2 and the left stick as the D-pad, with press/release edges.
void pump_axes(const HostInputSink &sink) {
    if (g_pad == nullptr || !sink.key) return;
    host_window_key_from_pad = true;
    struct AxisKey { SDL_GameControllerAxis axis; bool negative; int key; bool down; };
    static AxisKey keys[] = {
        {SDL_CONTROLLER_AXIS_TRIGGERLEFT, false, bindings().pad[kTriggerLeft], false},
        {SDL_CONTROLLER_AXIS_TRIGGERRIGHT, false, bindings().pad[kTriggerRight], false},
        {SDL_CONTROLLER_AXIS_LEFTX, true, keycode::kLeft, false},
        {SDL_CONTROLLER_AXIS_LEFTX, false, keycode::kRight, false},
        {SDL_CONTROLLER_AXIS_LEFTY, true, keycode::kUp, false},
        {SDL_CONTROLLER_AXIS_LEFTY, false, keycode::kDown, false},
    };
    // The left stick as an analog stick where the game reads one (VirtualPad::onGameControllerAxisEvent); the arrow
    // keys it was sending are released first.
    bool analog = false;
    if (sink.left_stick) {
        const float lx = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTX) / 32767.0f;
        const float ly = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTY) / 32767.0f;
        analog = sink.left_stick(std::max(-1.0f, lx), std::max(-1.0f, ly));
    }
    for (AxisKey &k : keys) {
        if (analog && (k.axis == SDL_CONTROLLER_AXIS_LEFTX || k.axis == SDL_CONTROLLER_AXIS_LEFTY)) {
            if (k.down) {
                k.down = false;
                sink.key(k.key, false);
            }
            continue;
        }
        if (k.key < 0) continue;  // a trigger bound to nothing (vp-settings.ini)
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
    // Right stick up/down scrolls the list on screen like the mouse wheel: past a dead zone, faster the further it is
    // pushed (up to kStickMaxNotches per frame, a quarter of a wheel notch).
    bool right_taken = false;
    if (sink.right_stick) {
        const float rx = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_RIGHTX) / 32767.0f;
        const float ry = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_RIGHTY) / 32767.0f;
        right_taken = sink.right_stick(std::max(-1.0f, rx), std::max(-1.0f, ry));
    }
    if (sink.stick_scroll && !right_taken) {
        constexpr int kDeadZone = 8000;
        constexpr float kStickMaxNotches = 0.25f;
        const int v = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_RIGHTY);
        const int mag = v < 0 ? -v : v;
        if (mag > kDeadZone) {
            const float t = std::min(1.0f, static_cast<float>(mag - kDeadZone) / (32767 - kDeadZone));
            sink.stick_scroll((v < 0 ? -1.0f : 1.0f) * t * t * kStickMaxNotches);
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

// Display preferences (fullscreen, aspect ratio, internal resolution), kept in display.cfg beside the saves: VALKYRIE_SAVE_DIR, or on macOS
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

constexpr int kMinResolution = 720, kMaxResolution = 2880;

struct DisplayPrefs {
    bool fullscreen = false;
    bool exclusive = false;        // vp-settings.ini display.window_mode "exclusive": SDL_WINDOW_FULLSCREEN
    std::string aspect = "auto";  // "auto" or "W:H"
    int resolution = 1080;         // height in pixels of the 16:9 game area
};

DisplayPrefs load_cfg_prefs() {
    DisplayPrefs prefs;
    const std::string path = display_cfg_path();
    FILE *f = path.empty() ? nullptr : std::fopen(path.c_str(), "r");
    if (f == nullptr) return prefs;
    char line[64];
    while (std::fgets(line, sizeof line, f) != nullptr) {
        int on = 0;
        char text[32] = {};
        if (std::sscanf(line, "fullscreen=%d", &on) == 1) prefs.fullscreen = on != 0;
        if (std::sscanf(line, "aspect=%31s", text) == 1) prefs.aspect = text;
        if (std::sscanf(line, "resolution=%d", &on) == 1 && on >= kMinResolution && on <= kMaxResolution) {
            prefs.resolution = on;
        }
    }
    std::fclose(f);
    return prefs;
}

// display.cfg, then vp-settings.ini's display section over it: window_mode ("windowed", "borderless" = fullscreen
// on the desktop, "exclusive" = fullscreen that owns the display), resolution (the 16:9 picture's height, 720-2880,
// or "WxH", of which the height counts) and aspect ("auto" or "W:H").
DisplayPrefs load_prefs() {
    DisplayPrefs prefs = load_cfg_prefs();
    std::string text;
    if (vp_settings_string("display.window_mode", &text)) {
        if (text == "windowed" || text == "borderless" || text == "exclusive") {
            prefs.fullscreen = text != "windowed";
            prefs.exclusive = text == "exclusive";
        } else {
            std::fprintf(stderr, "settings: display.window_mode '%s' not one of windowed, borderless, exclusive\n",
                         text.c_str());
        }
    }
    int res = 0;
    if (vp_settings_string("display.resolution", &text)) {
        int w = 0, h = 0;
        if (std::sscanf(text.c_str(), "%dx%d", &w, &h) == 2) {
            res = h;
        } else {
            std::sscanf(text.c_str(), "%d", &res);
        }
    } else {
        vp_settings_int("display.resolution", &res);
    }
    if (res >= kMinResolution && res <= kMaxResolution) {
        prefs.resolution = res;
    } else if (res != 0) {
        std::fprintf(stderr, "settings: display.resolution %d not from %d to %d\n", res, kMinResolution, kMaxResolution);
    }
    if (vp_settings_string("display.aspect", &text) && !text.empty()) prefs.aspect = text;
    return prefs;
}

void save_prefs(const DisplayPrefs &prefs) {
    const std::string path = display_cfg_path();
    FILE *f = path.empty() ? nullptr : std::fopen(path.c_str(), "w");
    if (f == nullptr) {
        std::fprintf(stderr, "cannot save display settings to '%s'\n", path.c_str());
        return;
    }
    std::fprintf(f, "fullscreen=%d\naspect=%s\nresolution=%d\n", prefs.fullscreen ? 1 : 0, prefs.aspect.c_str(),
                 prefs.resolution);
    std::fclose(f);
}

void save_fullscreen_pref(bool on) {
    DisplayPrefs prefs = load_cfg_prefs();
    prefs.fullscreen = on;
    save_prefs(prefs);
    vp_settings_set_string("display.window_mode", !on ? "windowed" : load_prefs().exclusive ? "exclusive" : "borderless");
}

constexpr double kMinAspect = 4.0 / 3.0, kMaxAspect = 32.0 / 9.0;

// "W:H" -> W / H, or 0.
double parse_aspect(const std::string &text) {
    double w = 0, h = 0;
    char end = 0;
    if (std::sscanf(text.c_str(), "%lf:%lf%c", &w, &h, &end) != 2 || !(w > 0) || !(h > 0)) return 0;
    return w / h;
}

// Shape of the main display, less the camera housing strip of notched Macs (a fullscreen window stays below it).
double display_aspect() {
    SDL_Rect r;
    if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0 || SDL_GetDisplayBounds(0, &r) != 0 || r.w <= 0 || r.h <= 0) {
        std::fprintf(stderr, "display size unknown (%s), using 16:9\n", SDL_GetError());
        return 16.0 / 9.0;
    }
    double h = r.h;
#if defined(__APPLE__) && defined(__arm64__)
    struct Insets { double top, left, bottom, right; };
    const auto msg = reinterpret_cast<id (*)(id, SEL)>(objc_msgSend);
    const id screens = msg(reinterpret_cast<id>(objc_getClass("NSScreen")), sel_registerName("screens"));
    const id screen = screens != nullptr ? msg(screens, sel_registerName("firstObject")) : nullptr;
    const SEL insets = sel_registerName("safeAreaInsets");  // macOS 12+
    if (screen != nullptr && class_respondsToSelector(object_getClass(screen), insets)) {
        h -= reinterpret_cast<Insets (*)(id, SEL)>(objc_msgSend)(screen, insets).top;
    }
#endif
    return r.w / h;
}

// F10 / Cmd+Ctrl+A: asks for the aspect ratio. The game builds its layout once, so it applies from the next start.
void ask_aspect() {
    static const char *const kChoices[] = {"auto", "4:3", "16:10", "16:9", "21:9", "32:9"};
    static const char *const kLabels[] = {"Auto (match the screen)", "4:3", "16:10", "16:9", "21:9", "32:9"};
    constexpr int kCount = 6;
    DisplayPrefs prefs = load_prefs();
    SDL_MessageBoxButtonData buttons[kCount + 1] = {};
    std::string current = prefs.aspect;
    for (int i = 0; i < kCount; ++i) {
        buttons[i].buttonid = i;
        buttons[i].text = kLabels[i];
        if (prefs.aspect == kChoices[i]) {
            buttons[i].flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT;
            current = kLabels[i];
        }
    }
    buttons[kCount].buttonid = kCount;
    buttons[kCount].text = "Cancel";
    buttons[kCount].flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT;
    const std::string text = "Current setting: " + current + "\n\nA new choice takes effect the next time you start the game.";
    SDL_MessageBoxData box = {};
    box.flags = SDL_MESSAGEBOX_INFORMATION;
    box.window = g_window;
    box.title = "Aspect ratio";
    box.message = text.c_str();
    box.numbuttons = kCount + 1;
    box.buttons = buttons;
    int hit = -1;
    if (SDL_ShowMessageBox(&box, &hit) != 0) {
        std::fprintf(stderr, "aspect ratio dialog failed: %s\n", SDL_GetError());
        return;
    }
    if (hit < 0 || hit >= kCount) return;
    DisplayPrefs cfg = load_cfg_prefs();
    cfg.aspect = kChoices[hit];
    save_prefs(cfg);
    vp_settings_set_string("display.aspect", kChoices[hit]);
}

}  // namespace

bool host_message_box(bool error, const char *title, const std::string &text, bool ok_cancel) {
    std::fprintf(stderr, "%s: %s\n", title, text.c_str());
    // Headless runs and the launcher's imports (VALKYRIE_NO_DIALOGS) answer OK without asking.
    if (std::getenv("VALKYRIE_FRAMES") != nullptr || std::getenv("VALKYRIE_NO_DIALOGS") != nullptr) return true;
    SDL_MessageBoxButtonData buttons[2] = {};
    buttons[0].buttonid = 1;
    buttons[0].text = "OK";
    buttons[0].flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT;
    buttons[1].buttonid = 0;
    buttons[1].text = "Cancel";
    buttons[1].flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT;
    if (!ok_cancel) buttons[0].flags |= SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT;
    SDL_MessageBoxData box = {};
    box.flags = error ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_INFORMATION;
    box.title = title;
    box.message = text.c_str();
    box.numbuttons = ok_cancel ? 2 : 1;
    box.buttons = buttons;
    int hit = 1;
    if (SDL_ShowMessageBox(&box, &hit) != 0) return true;
    return hit == 1;
}

bool host_view_size(const std::string &choice, const std::string &resolution, bool windowed, HostViewSize *size) {
    std::string text = choice;
    if (text.empty()) {
        if (const char *env = std::getenv("VALKYRIE_ASPECT"); env != nullptr) text = env;
    }
    const bool asked = !text.empty();
    if (!asked) text = windowed ? load_prefs().aspect : "16:9";
    double aspect = text == "auto" ? display_aspect() : parse_aspect(text);
    if (aspect == 0) {
        std::fprintf(stderr, "aspect ratio '%s' not understood: use auto, 4:3, 16:10, 16:9, 21:9, 32:9 or another W:H\n",
                     text.c_str());
        if (asked) return false;
        aspect = display_aspect();  // a damaged display.cfg must not keep the game from starting
    }
    aspect = std::clamp(aspect, kMinAspect, kMaxAspect);
    constexpr double kBase = 16.0 / 9.0;
    size->layout_w = aspect > kBase ? static_cast<int>(720 * aspect + 0.5) : 1280;
    size->layout_h = aspect < kBase ? static_cast<int>(1280 / aspect + 0.5) : 720;

    std::string res_text = resolution;
    if (res_text.empty()) {
        if (const char *env = std::getenv("VALKYRIE_RESOLUTION"); env != nullptr) res_text = env;
    }
    int res = windowed ? load_prefs().resolution : 720;
    if (!res_text.empty()) {
        char end = 0;
        if (std::sscanf(res_text.c_str(), "%d%c", &res, &end) != 1 || res < kMinResolution || res > kMaxResolution) {
            std::fprintf(stderr, "resolution '%s' not understood: use a height from %d to %d, e.g. 1080\n",
                         res_text.c_str(), kMinResolution, kMaxResolution);
            return false;
        }
    }
    size->surface_w = (size->layout_w * res + 360) / 720;
    size->surface_h = (size->layout_h * res + 360) / 720;
    std::fprintf(stderr, "aspect ratio %s: picture %dx%d, rendered at %dx%d\n", text.c_str(), size->layout_w,
                 size->layout_h, size->surface_w, size->surface_h);
    return true;
}

// The display settings as they apply at the next start (Options > Display & Voices): display.resolution ("WxH" or
// a height) and display.aspect ("auto" or "W:H"), written to vp-settings.ini and display.cfg.
std::string host_window_resolution_pref() {
    std::string text;
    if (vp_settings_string("display.resolution", &text) && !text.empty()) return text;
    return std::to_string(load_prefs().resolution);
}
int host_window_resolution_height() { return load_prefs().resolution; }
std::string host_window_aspect_pref() { return load_prefs().aspect; }
void host_window_set_resolution_pref(const std::string &text) {
    vp_settings_set_string("display.resolution", text);
    DisplayPrefs cfg = load_cfg_prefs();
    cfg.resolution = load_prefs().resolution;
    save_prefs(cfg);
}
void host_window_set_aspect_pref(const std::string &text) {
    vp_settings_set_string("display.aspect", text);
    DisplayPrefs cfg = load_cfg_prefs();
    cfg.aspect = text;
    save_prefs(cfg);
}

bool host_window_is_fullscreen() {
    return g_window != nullptr && (SDL_GetWindowFlags(g_window) & SDL_WINDOW_FULLSCREEN_DESKTOP) != 0;
}

namespace {
// Exclusive fullscreen at the desktop's own mode (the window is smaller than the display).
Uint32 fullscreen_flag(bool on) {
    if (!on) return 0;
    if (!load_prefs().exclusive) return SDL_WINDOW_FULLSCREEN_DESKTOP;
    SDL_DisplayMode mode;
    const int display = std::max(0, SDL_GetWindowDisplayIndex(g_window));
    if (SDL_GetDesktopDisplayMode(display, &mode) == 0) SDL_SetWindowDisplayMode(g_window, &mode);
    return SDL_WINDOW_FULLSCREEN;
}
}  // namespace

void host_window_set_fullscreen(bool on) {
    if (g_window == nullptr || on == host_window_is_fullscreen()) return;
    if (SDL_SetWindowFullscreen(g_window, fullscreen_flag(on)) != 0) {
        std::fprintf(stderr, "SDL_SetWindowFullscreen failed: %s\n", SDL_GetError());
        return;
    }
    save_fullscreen_pref(on);
}

namespace {

#ifdef __APPLE__
// The picture has its own CAMetalLayer, a sublayer of the window's view. ANGLE sizes its surface from the layer's
// bounds at every swap (setting drawableSize does not last), so the bounds stay width x height and a transform scales
// and centres the layer in the window, with black bars where the shapes differ.
id g_picture_layer = nullptr;

template <typename R, typename... Args>
R objc_send(id obj, const char *sel, Args... args) {
    return reinterpret_cast<R (*)(id, SEL, Args...)>(objc_msgSend)(obj, sel_registerName(sel), args...);
}

void fit_picture() {
    if (g_picture_layer == nullptr) return;
    int ww = 0, wh = 0;
    SDL_GetWindowSize(g_window, &ww, &wh);
    static int last_w = 0, last_h = 0;
    if (ww <= 0 || wh <= 0) return;
    // Checked every frame: macOS also moves the layer itself when the view is resized.
    const CGRect bounds = CGRectMake(0, 0, g_surface_w, g_surface_h);
    if (ww == last_w && wh == last_h &&
        CGPointEqualToPoint(objc_send<CGPoint>(g_picture_layer, "position"), CGPointZero) &&
        CGRectEqualToRect(objc_send<CGRect>(g_picture_layer, "bounds"), bounds)) {
        return;
    }
    last_w = ww;
    last_h = wh;
    const CGFloat scale = std::min(static_cast<CGFloat>(ww) / g_surface_w, static_cast<CGFloat>(wh) / g_surface_h);
    const id transaction = reinterpret_cast<id>(objc_getClass("CATransaction"));
    objc_send<void>(transaction, "begin");
    objc_send<void, BOOL>(transaction, "setDisableActions:", YES);  // no resize animation
    objc_send<void, CGRect>(g_picture_layer, "setBounds:", bounds);
    objc_send<void, CGPoint>(g_picture_layer, "setPosition:", CGPointZero);
    // The layer is anchored at the window's corner and centred by the transform alone: a position changed while the
    // window switches to fullscreen is not shown (the layer reports the new one but is drawn at the old one).
    objc_send<void, CGAffineTransform>(g_picture_layer, "setAffineTransform:",
                                       CGAffineTransformMake(scale, 0, 0, scale, (ww - g_surface_w * scale) / 2,
                                                             (wh - g_surface_h * scale) / 2));
    objc_send<void>(transaction, "commit");
}

void *create_picture_layer() {
    const id view_layer = static_cast<id>(SDL_Metal_GetLayer(g_metal_view));
    if (view_layer == nullptr) return nullptr;
    g_picture_layer = objc_send<id>(reinterpret_cast<id>(objc_getClass("CAMetalLayer")), "new");
    objc_send<void, CGPoint>(g_picture_layer, "setAnchorPoint:", CGPointMake(0, 0));
    objc_send<void, CGFloat>(g_picture_layer, "setContentsScale:", 1.0);
    objc_send<void, CGColorRef>(view_layer, "setBackgroundColor:", CGColorGetConstantColor(kCGColorBlack));
    objc_send<void, id>(view_layer, "addSublayer:", g_picture_layer);
    fit_picture();
    return g_picture_layer;
}
#elif defined(_WIN32)
// The picture is drawn into its own child window, whose surface keeps the internal resolution (EGL_FIXED_SIZE_ANGLE in
// src/game_main.cpp) and is stretched to the child's size. The child is kept centred in the picture's shape, with the
// black window behind it as bars. It is disabled, so the mouse goes to the SDL window.
HWND g_picture_hwnd = nullptr;

HWND sdl_hwnd() {
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    return SDL_GetWindowWMInfo(g_window, &info) ? info.info.win.window : nullptr;
}

void fit_picture() {
    if (g_picture_hwnd == nullptr) return;
    RECT r;
    if (!GetClientRect(GetParent(g_picture_hwnd), &r)) return;
    const int ww = r.right, wh = r.bottom;
    static int last_w = 0, last_h = 0;
    if (ww <= 0 || wh <= 0 || (ww == last_w && wh == last_h)) return;
    last_w = ww;
    last_h = wh;
    const double scale = std::min(static_cast<double>(ww) / g_surface_w, static_cast<double>(wh) / g_surface_h);
    const int w = std::max(1, static_cast<int>(g_surface_w * scale + 0.5));
    const int h = std::max(1, static_cast<int>(g_surface_h * scale + 0.5));
    SetWindowPos(g_picture_hwnd, nullptr, (ww - w) / 2, (wh - h) / 2, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(GetParent(g_picture_hwnd), nullptr, TRUE);
}

void *create_picture_window() {
    const HWND parent = sdl_hwnd();
    if (parent == nullptr) return nullptr;
    WNDCLASSA cls{};
    cls.style = CS_OWNDC;
    cls.lpfnWndProc = DefWindowProcA;
    cls.hInstance = GetModuleHandleA(nullptr);
    cls.lpszClassName = "ValkyriePicture";
    RegisterClassA(&cls);
    SetClassLongPtrA(parent, GCLP_HBRBACKGROUND, reinterpret_cast<LONG_PTR>(GetStockObject(BLACK_BRUSH)));
    SetWindowLongPtrA(parent, GWL_STYLE, GetWindowLongPtrA(parent, GWL_STYLE) | WS_CLIPCHILDREN);
    g_picture_hwnd = CreateWindowExA(WS_EX_NOPARENTNOTIFY, cls.lpszClassName, "", WS_CHILD | WS_VISIBLE | WS_DISABLED, 0,
                                     0, g_surface_w, g_surface_h, parent, nullptr, cls.hInstance, nullptr);
    fit_picture();
    return g_picture_hwnd;
}
#else
void fit_picture() {}
#endif

}  // namespace

bool host_window_open(const char *title, const HostViewSize &size, void **native_window) {
    // Controller buttons by position, not by label: BUTTON_A is always the south button and BUTTON_B the east one
    // (Nintendo pads otherwise swap them to match their printed letters). East = cancel / Back in the menus.
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
#ifdef _WIN32
    SDL_SetMainReady();
#endif
    int rumble = 100;
    vp_settings_int("input.rumble_intensity", &rumble);
    if (rumble > 0) host_window_allow_rumble();
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }
    // Resizable: the window can be resized and, on macOS, the green title-bar button makes it fullscreen.
    // Windows and macOS: hidden until the first frame is presented (host_window_show), so no empty white window shows
    // while the game loads. Linux shows it at once: its GL context comes from the window itself (Wayland needs it
    // shown).
#if defined(_WIN32) || defined(__APPLE__)
    Uint32 flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE;
#else
    Uint32 flags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;
#endif
#ifdef __APPLE__
    flags |= SDL_WINDOW_METAL;
#elif defined(__linux__)
    // Linux: SDL makes an OpenGL ES 2.0 context through the system EGL (X11 or Wayland alike); src/game_main.cpp
    // create_context takes it over.
    flags |= SDL_WINDOW_OPENGL;
    SDL_SetHint(SDL_HINT_OPENGL_ES_DRIVER, "1");
    SDL_SetHint(SDL_HINT_VIDEO_X11_FORCE_EGL, "1");
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
#endif
    int window_w = size.surface_w, window_h = size.surface_h;
#if defined(__APPLE__) || defined(_WIN32)
    // The window opens at the layout size whatever the internal resolution is (the layer scales the picture).
    // A picture larger than the desktop (32:9 on a laptop) opens in a smaller window of the same shape; the layer
    // scales it. Elsewhere the surface follows the window, so the window keeps the picture's size.
    window_w = size.layout_w;
    window_h = size.layout_h;
    SDL_Rect usable;
    if (SDL_GetDisplayUsableBounds(0, &usable) == 0) {
        constexpr int kTitleBar = 32;
        const double fit = std::min({1.0, static_cast<double>(usable.w) / size.layout_w,
                                     static_cast<double>(usable.h - kTitleBar) / size.layout_h});
        window_w = static_cast<int>(size.layout_w * fit);
        window_h = static_cast<int>(size.layout_h * fit);
    }
#endif
    g_window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, window_w, window_h, flags);
    if (g_window == nullptr) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }
#if !defined(_WIN32)  // Windows: SDL uses the program's own icon (win/valkyrie_game.rc), drawn for each size
    {  // the app icon (taskbar, title bar, window switcher)
        std::vector<std::uint8_t> rgba;
        int w = 0, h = 0;
        if (valkyrie_app_icon_rgba(&rgba, &w, &h)) {
            if (SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom(rgba.data(), w, h, 32, w * 4, SDL_PIXELFORMAT_RGBA32)) {
                SDL_SetWindowIcon(g_window, icon);
                SDL_FreeSurface(icon);
            }
        }
    }
#endif
    g_surface_w = size.surface_w;
    g_surface_h = size.surface_h;
#ifdef __APPLE__
    // ANGLE's Metal backend takes a CAMetalLayer as the native window.
    g_metal_view = SDL_Metal_CreateView(g_window);
    *native_window = g_metal_view != nullptr ? create_picture_layer() : nullptr;
#elif defined(__linux__)
    SDL_GLContext gl = SDL_GL_CreateContext(g_window);
    if (gl == nullptr || SDL_GL_MakeCurrent(g_window, gl) != 0) {
        std::fprintf(stderr, "OpenGL ES 2.0 context failed: %s\n", SDL_GetError());
        return false;
    }
    *native_window = g_window;  // the context is current: create_context reads its EGL display and surface
#else
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if (!SDL_GetWindowWMInfo(g_window, &info)) {
        std::fprintf(stderr, "SDL_GetWindowWMInfo failed: %s\n", SDL_GetError());
        return false;
    }
#if defined(_WIN32)
    *native_window = create_picture_window();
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
    if (load_prefs().fullscreen) SDL_SetWindowFullscreen(g_window, fullscreen_flag(true));
    return true;
}

// Files of the drop in progress (SDL_DROPBEGIN .. SDL_DROPCOMPLETE).
std::vector<std::string> g_dropped;

void host_window_show() {
    if (g_window == nullptr || !(SDL_GetWindowFlags(g_window) & SDL_WINDOW_HIDDEN)) return;
    SDL_ShowWindow(g_window);
    SDL_RaiseWindow(g_window);
}

void host_window_set_title(const char *title) {
    if (g_window != nullptr) SDL_SetWindowTitle(g_window, title);
}

bool host_window_center(int *x, int *y) {
    if (g_window == nullptr) return false;
    int wx = 0, wy = 0, ww = 0, wh = 0;
    SDL_GetWindowPosition(g_window, &wx, &wy);
    SDL_GetWindowSize(g_window, &ww, &wh);
    *x = wx + ww / 2;
    *y = wy + wh / 2;
    return true;
}

bool host_window_pump(const HostInputSink &sink) {
    SDL_Event e;
    bool open = true;
    fit_picture();
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                open = false;
                break;
            case SDL_DROPBEGIN:
                g_dropped.clear();
                break;
            case SDL_DROPFILE:
                if (e.drop.file != nullptr) {
                    g_dropped.emplace_back(e.drop.file);
                    SDL_free(e.drop.file);
                }
                break;
            case SDL_DROPCOMPLETE:
                if (!g_dropped.empty() && sink.files_dropped) sink.files_dropped(g_dropped);
                g_dropped.clear();
                break;
            case SDL_WINDOWEVENT:
                if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e.window.event == SDL_WINDOWEVENT_RESIZED) {
                    fit_picture();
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
                // F9: the imported PS1 sound effects on / off.
                if (sym == SDLK_F9) {
                    if (e.type == SDL_KEYDOWN && e.key.repeat == 0 && sink.toggle_ps1_sounds) sink.toggle_ps1_sounds();
                    break;
                }
                // Aspect ratio: F10 or Cmd+Ctrl+A.
                if (sym == SDLK_F10 || (sym == SDLK_a && (mod & KMOD_GUI) != 0 && (mod & KMOD_CTRL) != 0)) {
                    if (e.type == SDL_KEYDOWN) ask_aspect();
                    break;
                }
                const int k = bound_key(e.key.keysym.sym);
                host_window_key_from_pad = false;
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
                const int k = bound_pad(e.cbutton.button);
                host_window_key_from_pad = true;
                if (k >= 0 && sink.key) sink.key(k, e.type == SDL_CONTROLLERBUTTONDOWN);
                break;
            }
            default:
                break;
        }
    }
    pump_axes(sink);
    if (sink.controller_present) sink.controller_present(g_pad != nullptr);
    fit_picture();
    return open;
}

void host_window_allow_rumble() {
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS4_RUMBLE, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS5_RUMBLE, "1");
}

void host_window_rumble(float low, float high) {
    if (g_pad == nullptr) return;
    if (g_window == nullptr || !(SDL_GetWindowFlags(g_window) & SDL_WINDOW_INPUT_FOCUS)) low = high = 0;
    const auto level = [](float v) { return static_cast<Uint16>(std::max(0.0f, std::min(1.0f, v)) * 65535.0f); };
    const Uint16 l = level(low), h = level(high);
    // Sent on a change, and again while it lasts: each lasts kHoldMs at most, so a stalled game cannot leave it on.
    constexpr Uint32 kHoldMs = 400, kRepeatMs = 150;
    static Uint16 last_l = 0, last_h = 0;
    static Uint32 sent = 0;
    const Uint32 now = SDL_GetTicks();
    const bool changed = l != last_l || h != last_h;
    if (!changed && ((l == 0 && h == 0) || now - sent < kRepeatMs)) return;
    last_l = l;
    last_h = h;
    sent = now;
    SDL_GameControllerRumble(g_pad, l, h, l != 0 || h != 0 ? kHoldMs : 0);
}

void host_window_close() {
    if (g_pad != nullptr) SDL_GameControllerClose(g_pad);
#ifdef __APPLE__
    g_picture_layer = nullptr;  // still used by the EGL surface; the process is about to exit
    if (g_metal_view != nullptr) SDL_Metal_DestroyView(g_metal_view);
#endif
    if (g_window != nullptr) SDL_DestroyWindow(g_window);
    SDL_Quit();
    g_pad = nullptr;
    g_metal_view = nullptr;
    g_window = nullptr;
}
