#pragma once

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

// Read-only access to the player's own PS1 disc images, for the optional sound import (ps1/ps1_sounds.h).
// Accepts a .cue sheet (its first data track), a raw .bin (2352-byte sectors) or an .iso (2048-byte sectors, or
// raw 2352-byte ones). Sectors are returned as their 2048 bytes of user data (Mode 1, or Mode 2 Form 1).
namespace valkyrie::ps1 {

class DiscImage {
public:
    DiscImage() = default;
    DiscImage(const DiscImage &) = delete;
    DiscImage &operator=(const DiscImage &) = delete;
    ~DiscImage();

    // Opens `path`; on failure returns false and error() says why.
    bool open(const std::string &path);
    const std::string &error() const { return error_; }

    // Reads `count` sectors from `lba` (counted from the start of the track) as user data.
    bool read(std::uint32_t lba, std::uint32_t count, std::vector<unsigned char> *out);

    // Locates a file in the ISO9660 root directory (case-insensitive, version suffix ignored).
    bool find_file(const std::string &name, std::uint32_t *lba, std::uint32_t *size);

private:
    bool open_track(const std::string &path);

    std::FILE *file_ = nullptr;
    std::uint32_t sector_size_ = 2048;  // bytes per sector in the image
    std::uint32_t data_offset_ = 0;     // user data offset inside a sector
    std::string error_;
};

}  // namespace valkyrie::ps1
