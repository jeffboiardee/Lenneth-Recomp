// SDL2 window and input for valkyrie_game. The window supplies the native handle ANGLE renders into; input is
// translated to what the Android build received: touches in surface pixels and cocos2d::EventKeyboard key codes
// (the game maps keys to PS1 pad bits in getKeyboardMask).
#pragma once

#include <functional>
#include <vector>
#include <string>

// Host key code (not a cocos key) for the vp-settings.ini win-battle hotkey / button (cheats.win_battle_key /
// cheats.win_battle_button), handled by game_main's dispatch_key.
constexpr int kHostWinBattleKey = 242;
// Host key code for the fast-forward toggle (F5, or input.controller.fast_forward); L3 toggles it too outside the map.
constexpr int kHostFastForwardKey = 243;

struct HostInputSink {
    // phase: 0 begin, 1 move, 2 end, 3 cancel. x/y are surface pixels, origin top-left (Android convention).
    std::function<void(int phase, int id, float x, float y)> touch;
    // key: cocos2d::EventKeyboard::KeyCode value.
    std::function<void(int key, bool pressed)> key;
    // Mouse wheel: notches (positive = turned down / towards the end of a list) with the pointer at (x, y), fractions
    // of the window (0..1, origin top-left).
    std::function<void(float x, float y, float notches)> wheel;
    // Controller right stick, vertical: wheel notches for this frame (positive = down), for the list on screen.
    std::function<void(float notches)> stick_scroll;
    // Files dropped on the window (one drop, all its files), as paths.
    std::function<void(const std::vector<std::string> &paths)> files_dropped;
    // F9: switch the imported PS1 sound effects on / off.
    std::function<void()> toggle_ps1_sounds;
    // Controller left stick, x / y in -1..1 (negative = left / up), every frame a controller is open. Returns true when
    // the game took it as an analog stick (field, battle, world map); otherwise the host sends it as arrow keys.
    std::function<bool(float x, float y)> left_stick;
    // Called once per frame: true while a controller is connected (for the touch-button fade).
    std::function<void(bool connected)> controller_present;
    // The controller's right stick each frame (-1..1); returning true takes it (it then does not scroll lists).
    std::function<bool(float x, float y)> right_stick;
};

struct HostViewSize {
    int layout_w = 1280, layout_h = 720;    // the game's layout units: 1280x720 extended in one direction
    int surface_w = 1280, surface_h = 720;  // pixels rendered: the layout scaled to the internal resolution
};

// Picks the picture size for an aspect ratio: the game's 1280x720 extended in one direction (1280x960 for 4:3, 1280x800
// for 16:10, 1680x720 for 21:9, 2560x720 for 32:9). `choice` is "auto" (the main display's shape) or "W:H"; empty takes
// VALKYRIE_ASPECT, then the saved choice (display.cfg, F10 or Cmd+Ctrl+A in the window; "auto" when there is none).
// Headless runs (windowed = false) ignore the saved choice and stay 16:9 unless told otherwise. Shapes outside
// 4:3 .. 32:9 are brought to the nearest of those. Returns false (with a message) if `choice` is not understood.
// The internal resolution is the height in pixels of the 16:9 game area (1080: 1920x1080, 1920x1440 for 4:3, 2520x1080
// for 21:9): `resolution` (720 .. 2160), or if empty VALKYRIE_RESOLUTION, then "resolution=" in display.cfg, then 1080.
// Headless runs default to 720.
bool host_view_size(const std::string &choice, const std::string &resolution, bool windowed, HostViewSize *size);
// A message box before the game window opens (game data import). Prints to stderr instead in headless runs
// (VALKYRIE_FRAMES set) or when no box can be shown. ok_cancel: OK and Cancel buttons; returns false on Cancel.
bool host_message_box(bool error, const char *title, const std::string &text, bool ok_cancel = false);

// Opens a window showing a drawable of size.surface pixels; the window itself opens at the layout size on macOS. On success *native_window is the EGLNativeWindowType
// for eglCreateWindowSurface (CAMetalLayer* on macOS, HWND on Windows, X11 Window on Linux).
bool host_window_open(const char *title, const HostViewSize &size, void **native_window);

// Fullscreen (desktop resolution, picture letterboxed to keep its aspect). The choice is saved and restored at the next
// start; F11 / Alt+Return / Cmd+Return / Cmd+Ctrl+F toggle it.
std::string host_window_resolution_pref();  // display.resolution as set ("WxH" or a height)
int host_window_resolution_height();         // ... the height it gives
std::string host_window_aspect_pref();       // display.aspect ("auto" or "W:H")
void host_window_set_resolution_pref(const std::string &text);  // both apply from the next start
void host_window_set_aspect_pref(const std::string &text);
bool host_window_is_fullscreen();
void host_window_set_fullscreen(bool on);

// True while the sink's key callback runs for a controller button or stick (false for the keyboard): tells keyboard
// use apart from controller use (on-screen buttons show for the keyboard and mouse only).
extern bool host_window_key_from_pad;

// Drains pending events into the sink. Returns false once the window was closed.
bool host_window_pump(const HostInputSink &sink);

// Controller rumble, called every frame: the large (low frequency) and small (high frequency) motors, 0..1. Off while the
// window is in the background; stops by itself soon after the calls do.
void host_window_rumble(float low, float high);
// Lets PlayStation controllers rumble over Bluetooth too (SDL leaves it off: it puts them in their extended report mode).
void host_window_allow_rumble();

void host_window_close();
// The window's centre in global screen points (for the frame pacer's display choice). False without a window.
bool host_window_center(int *x, int *y);
// Changes the window's title (main thread).
void host_window_set_title(const char *title);

// Shows the window if it is still hidden (it opens hidden on Windows and macOS): called once the first frame is
// presented.
void host_window_show();
