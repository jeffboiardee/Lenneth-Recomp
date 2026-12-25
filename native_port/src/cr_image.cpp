// The data image from the Crunchyroll libMyGame.so. The recipe and its format: matching/gen_cr_recipe.py.
#include "cr_image.h"

#include <zlib.h>

#include <cstddef>
#include <cstring>

namespace {

#include "cr_image_recipe.inc"

struct Reader {
    const std::vector<unsigned char> &data;
    std::size_t at = 0;
    bool ok = true;

    std::uint64_t number() {
        std::uint64_t v = 0;
        for (int shift = 0; shift < 64; shift += 7) {
            if (at >= data.size()) break;
            const unsigned char b = data[at++];
            v |= static_cast<std::uint64_t>(b & 127) << shift;
            if (b < 128) return v;
        }
        ok = false;
        return 0;
    }
    std::uint64_t delta() {
        const std::uint64_t v = number();
        return (v >> 1) ^ (~(v & 1) + 1);
    }
};

bool fits(std::uint64_t at, std::uint64_t n, std::uint64_t size) { return at <= size && n <= size - at; }

std::uint32_t crc(const std::vector<unsigned char> &v) {
    return static_cast<std::uint32_t>(crc32(0, v.data(), static_cast<uInt>(v.size())));
}

bool apply(const std::vector<unsigned char> &so, const std::vector<unsigned char> &recipe,
           std::vector<unsigned char> *image, std::vector<unsigned char> *relocs) {
    Reader r{recipe};
    const std::uint64_t size = r.number(), lo = r.number(), text_size = r.number();
    if (!r.ok || size > (64u << 20)) return false;
    image->assign(static_cast<std::size_t>(size), 0);
    relocs->clear();

    std::uint64_t at = 0, src = 0;
    for (std::uint64_t i = r.number(); i > 0 && r.ok; --i) {
        at += r.number();
        src += r.delta();
        const std::uint64_t n = r.number();
        if (!fits(at, n, size) || !fits(src, n, so.size())) return false;
        std::memcpy(image->data() + at, so.data() + src, static_cast<std::size_t>(n));
        at += n;
        src += n;
    }
    at = 0;
    for (std::uint64_t i = r.number(); i > 0 && r.ok; --i) {
        at += r.number();
        const std::uint64_t n = r.number();
        if (!fits(at, n, size) || !fits(r.at, n, recipe.size())) return false;
        std::memcpy(image->data() + at, recipe.data() + r.at, static_cast<std::size_t>(n));
        at += n;
        r.at += static_cast<std::size_t>(n);
    }
    at = 0;
    std::uint64_t value = 0;
    for (std::uint64_t i = r.number(); i > 0 && r.ok; --i) {
        at += r.number();
        value += r.delta();
        if (!fits(at, 8, size)) return false;
        for (int b = 0; b < 8; ++b) (*image)[static_cast<std::size_t>(at) + b] = static_cast<unsigned char>(value >> (8 * b));
        // Pointers to data are listed for lift_data_load; .text comes first in the image.
        if (value >= lo + text_size && value < lo + size) {
            for (int b = 0; b < 4; ++b) relocs->push_back(static_cast<unsigned char>(at >> (8 * b)));
        }
    }
    return r.ok;
}

}  // namespace

bool build_image_from_crunchyroll(const std::vector<unsigned char> &so, std::vector<unsigned char> *image,
                                  std::vector<unsigned char> *relocs, std::string *err) {
    std::vector<unsigned char> recipe(kRecipeSize);
    uLongf n = static_cast<uLongf>(recipe.size());
    if (uncompress(recipe.data(), &n, kRecipe, sizeof kRecipe) != Z_OK || n != recipe.size() ||
        !apply(so, recipe, image, relocs) || crc(*image) != kImageCrc || crc(*relocs) != kRelocsCrc) {
        *err = "the data image built from the Crunchyroll libMyGame.so is not right";
        return false;
    }
    return true;
}
