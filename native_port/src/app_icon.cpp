#include "app_icon.h"

#include <png.h>

#include <cstring>

namespace {
const unsigned char kIconPng[] = {
#include "icon_png.inc"
};
}  // namespace

bool valkyrie_app_icon_rgba(std::vector<std::uint8_t> *pixels, int *width, int *height) {
    png_image img;
    std::memset(&img, 0, sizeof img);
    img.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_memory(&img, kIconPng, sizeof kIconPng)) return false;
    img.format = PNG_FORMAT_RGBA;
    pixels->resize(static_cast<std::size_t>(img.width) * img.height * 4);
    if (!png_image_finish_read(&img, nullptr, pixels->data(), 0, nullptr)) return false;
    *width = static_cast<int>(img.width);
    *height = static_cast<int>(img.height);
    return true;
}
