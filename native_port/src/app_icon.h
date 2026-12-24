#pragma once

#include <cstdint>
#include <vector>

// The app icon (native_port/resources/icon-512.png, made from the logo) as RGBA pixels, for the window icon.
bool valkyrie_app_icon_rgba(std::vector<std::uint8_t> *pixels, int *width, int *height);
