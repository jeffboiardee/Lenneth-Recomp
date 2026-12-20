// SDL2 window and input for valkyrie_game. The window supplies the native handle ANGLE renders into; input is
// translated to what the Android build received: touches in surface pixels and cocos2d::EventKeyboard key codes
// (the game maps keys to PS1 pad bits in getKeyboardMask).
#pragma once

#include <functional>

struct HostInputSink {
    // phase: 0 begin, 1 move, 2 end, 3 cancel. x/y are surface pixels, origin top-left (Android convention).
    std::function<void(int phase, int id, float x, float y)> touch;
    // key: cocos2d::EventKeyboard::KeyCode value.
    std::function<void(int key, bool pressed)> key;
    // Mouse wheel: notches (positive = turned down / towards the end of a list) with the pointer at (x, y), fractions
    // of the window (0..1, origin top-left).
    std::function<void(float x, float y, float notches)> wheel;
};

// Opens a window whose drawable is width x height pixels. On success *native_window is the EGLNativeWindowType
// for eglCreateWindowSurface (CAMetalLayer* on macOS, HWND on Windows, X11 Window on Linux).
bool host_window_open(const char *title, int width, int height, void **native_window);

// Fullscreen (desktop resolution, picture letterboxed to keep its aspect). The choice is saved and restored at the next
// start; F11 / Alt+Return / Cmd+Return / Cmd+Ctrl+F toggle it.
bool host_window_is_fullscreen();
void host_window_set_fullscreen(bool on);

// Drains pending events into the sink. Returns false once the window was closed.
bool host_window_pump(const HostInputSink &sink);

void host_window_close();
