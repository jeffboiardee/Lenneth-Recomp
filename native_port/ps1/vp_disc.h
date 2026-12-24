#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "native_port/ps1/disc_image.h"

// One Valkyrie Profile PS1 disc image (the player's own): which release and disc it is, its boot executable and the
// file table of VALKYRIE.BIN, the archive that holds the game's data. Used by the PS1 audio import (ps1_import.h).
namespace valkyrie::ps1 {

enum class Region { kUnknown, kUS, kJapan };

class VpDisc {
public:
    struct Entry {
        std::uint32_t lba = 0, sectors = 0;  // sectors = 0: no file
    };

    // Opens a .cue / .bin / .iso / .chd image and checks that it is a Valkyrie Profile disc (US SLUS-01156 /
    // SLUS-01179, Japan SLPM-86379 / SLPM-86380). On failure returns false and error() says why.
    bool open(const std::string &path);
    const std::string &error() const { return error_; }

    Region region() const { return region_; }
    int disc_number() const { return disc_; }  // 1 or 2
    const std::string &exe_name() const { return exe_name_; }
    const std::vector<unsigned char> &exe() const { return exe_; }  // the boot executable (PS-X EXE)
    std::uint32_t valkyrie_bin_lba() const { return vb_lba_; }
    const std::vector<Entry> &files() const { return toc_; }

    // Reads `count` sectors from `lba` (2048-byte user data each).
    bool sectors(std::uint32_t lba, std::uint32_t count, std::vector<unsigned char> *out);
    // Reads VALKYRIE.BIN file `n` (whole sectors). False when the file is not on this disc.
    bool file(int n, std::vector<unsigned char> *out);

private:
    DiscImage image_;
    Region region_ = Region::kUnknown;
    int disc_ = 0;
    std::string exe_name_;
    std::vector<unsigned char> exe_;
    std::uint32_t vb_lba_ = 0;
    std::vector<Entry> toc_;
    std::string error_;
};

// tri-Ace SLZ (types 1 and 2): 16-byte header "SLZ", type, u32 packed size, u32 unpacked size, u32 next. Returns
// the unpacked bytes (empty when the header is not SLZ).
std::vector<unsigned char> slz_decode(const unsigned char *data, std::size_t size);

}  // namespace valkyrie::ps1
