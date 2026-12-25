#pragma once

#include <cstdint>
#include <string>
#include <vector>

// The one Crunchyroll libMyGame.so (arm64-v8a) the recipe in cr_image_recipe.inc fits.
constexpr std::uint32_t kCrSoCrc = 0xb4144cf5u;
constexpr std::uint64_t kCrSoSize = 15534208u;

// Builds the data image in the Square Enix layout, which the translated code needs, from the Crunchyroll libMyGame.so.
bool build_image_from_crunchyroll(const std::vector<unsigned char> &so, std::vector<unsigned char> *image,
                                  std::vector<unsigned char> *relocs, std::string *err);
