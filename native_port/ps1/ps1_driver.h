#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "native_port/ps1/ps1_mips.h"
#include "native_port/ps1/vp_disc.h"

// The game's own sound driver, booted from the player's disc: the boot executable's driver code runs in the MIPS
// interpreter (ps1_mips.h) on VALKYRIE.BIN's resident tone table, sample bank and effect programs. Used to render the
// system sound effects and to capture the music for the SPU renderer (ps1_spu.h). Ports of
// matching/ps1_disc/music/ps1drv.py + capture.py and scripts/undub/jp_sfx/driver.py; matching/ps1_disc/README.md has
// the addresses and formats.
namespace valkyrie::ps1 {

// The driver after its init, with the resident bank loaded (bank slot 6, SPU 0x1010).
struct DriverState {
    Mips cpu;
    std::uint16_t reverb_preset[32] = {};  // libspu's Studio Large preset in the boot executable
};

// Boots the driver. `effect_tempo` sets the field's tick rate (94 Hz), as the effect renders assume. False with
// `error` when the disc's data is not what the driver expects.
bool boot_driver(VpDisc &disc, bool effect_tempo, DriverState *out, std::string *error);

// Renders system sound effect `se` (Android soundData ID 172 + se) from a booted state: stereo 44.1 kHz in 16-bit
// units, trimmed to the sound. Empty when the effect plays nothing (it needs a bank the game loads elsewhere).
std::vector<float> render_system_effect(const DriverState &booted, int se);

// One song run through the driver, tick by tick, with the loop found from the sequencer state.
struct SongCapture {
    std::vector<std::uint16_t> targets;  // per tick: the timer target (tick length = target / 4233600 s)
    std::vector<std::uint8_t> spuram;    // SPU RAM after the song's upload
    std::vector<SpuWrite> events;
    std::uint32_t ticks = 0, end_tick = 0;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> candidates;  // (loop start, period), shortest first
};

// Captures music file `file_no` of VALKYRIE.BIN (2212..2291). `hint_seconds` is the Android version's loop length
// (0 if none), which helps find songs whose whole state never repeats.
bool capture_song(VpDisc &disc, int file_no, double hint_seconds, SongCapture *out, std::string *error);

}  // namespace valkyrie::ps1
