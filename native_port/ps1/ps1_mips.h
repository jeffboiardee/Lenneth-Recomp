#pragma once

#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>

// A minimal R3000 interpreter for running the PS1 game's sound driver (from the player's own boot executable) on a
// RAM image: 2 MiB of main RAM, the 1 KiB scratchpad and the SPU's registers and 512 KiB of sound RAM. SPU register
// writes are logged with the current tick for the SPU renderer (ps1_spu.h). BIOS calls return 0; functions can be
// replaced by hooks. Port of matching/ps1_disc/music/mips.py.
namespace valkyrie::ps1 {

struct SpuWrite {
    std::uint32_t tick;
    std::uint16_t reg;  // offset from 0x1f801c00
    std::uint16_t value;
};

class Mips {
public:
    using Hook = std::function<std::uint32_t(Mips &)>;

    Mips();

    std::vector<std::uint8_t> ram;     // 2 MiB
    std::vector<std::uint8_t> spuram;  // 512 KiB
    std::uint16_t spu[256] = {};       // registers 0x1f801c00..0x1f801dff
    std::uint32_t r[32] = {};
    std::uint32_t hi = 0, lo = 0;
    std::uint32_t tick = 0;
    std::vector<SpuWrite> log;  // SPU register writes

    void hook(std::uint32_t pc, Hook fn);

    std::uint32_t rd(std::uint32_t addr, int bytes) const;
    void wr(std::uint32_t addr, int bytes, std::uint32_t value);

    // Calls the function at `pc` with up to four arguments; returns v0. Throws std::runtime_error past `limit`
    // instructions or on an instruction the driver does not use.
    std::uint32_t call(std::uint32_t pc, std::initializer_list<std::uint32_t> args, long long limit = 3000000);

private:
    std::uint8_t scratch_[1024] = {};
    std::uint32_t xfer_ = 0;
    std::vector<std::pair<std::uint32_t, Hook>> hooks_;
    std::uint64_t hook_filter_[64] = {};  // a bit per (pc >> 2) & 4095: quick test before the hook search
};

}  // namespace valkyrie::ps1
