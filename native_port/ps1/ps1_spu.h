#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "native_port/ps1/ps1_mips.h"

// A model of the PS1 SPU after the psx-spx documentation, playing the sound driver's register writes (ps1_mips.h):
// SPU ADPCM, the pitch counter with the hardware's 4-point Gaussian interpolation, ADSR envelopes, fixed / sweep
// volumes and the reverb unit (its documented formula at 22.05 kHz on a private work buffer). Output is stereo
// float at 44.1 kHz (one SPU sample per output sample), interleaved. Port of matching/ps1_disc/music/spu_render.cpp.
namespace valkyrie::ps1 {

struct MusicRender {
    std::vector<float> out;  // interleaved stereo, -1..1, cut at the loop end (or after the song has died away)
    std::size_t samples = 0;
    long loop_start = -1, loop_end = -1;  // sample positions of the loop region (-1 without a loop)
    double peak = 0, rms = 0;
    double seam = -1;  // RMS difference of the 0.5 s after both loop ends, relative to the signal (-1 without a loop)
};

// Renders a captured song: `targets` holds each tick's timer target (tick t lasts targets[t-1] / 4233600 s),
// `spuram` the SPU RAM after the song's upload, `events` the register writes by tick. With `period` > 0 the loop
// region starts `tail_seconds` after tick `loop_start` (so notes and reverb from before it have died away) and is
// `period` ticks long; a seam above 0.01 is crossfaded over 46 ms. Without a loop the output stops once it has
// stayed below -90 dBFS for a second after `end_tick`. False (with `error`) when the capture is too short.
bool render_music(const std::vector<std::uint16_t> &targets, const std::vector<std::uint8_t> &spuram,
                  const std::vector<SpuWrite> &events, std::uint32_t loop_start, std::uint32_t period,
                  std::uint32_t end_tick, double tail_seconds, MusicRender *out, std::string *error);

// Renders a sound effect: tick t's writes take effect at sample floor(t * samples_per_tick); `tail` samples are
// rendered after the last write. The reverb starts from `reverb_regs` (32 registers from 0x1f801dc0), work area
// `reverb_base` and output volume `reverb_volume` (the driver leaves them as the game set them up). Returns
// interleaved stereo in 16-bit units (not clipped).
std::vector<float> render_effect(const std::vector<SpuWrite> &events, const std::vector<std::uint8_t> &spuram,
                                 double samples_per_tick, const std::uint16_t reverb_regs[32],
                                 std::uint16_t reverb_base, std::uint16_t reverb_volume, std::size_t tail);

// Applies `gain`, then a look-ahead peak limiter at `ceiling` (linear; it adds no delay, so loop points stay put),
// and converts to 16-bit PCM with TPDF dither. `max_reduction_db` receives the limiter's deepest cut.
std::vector<std::int16_t> limit_to_pcm16(const std::vector<float> &x, double gain, double ceiling,
                                         double *max_reduction_db = nullptr);

}  // namespace valkyrie::ps1
