#include "native_port/ps1/ps1_driver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <optional>
#include <string_view>
#include <unordered_map>

#include "native_port/ps1/ps1_spu.h"

namespace valkyrie::ps1 {
namespace {

// Boot executable addresses (SLUS-01156 / 01179 and SLPM-86379 / 86380 carry the same driver bytes).
constexpr std::uint32_t kCtx = 0x800964b4u;           // the driver context the game uses
constexpr std::uint32_t kInit = 0x80014a6cu;          // init(ctx)
constexpr std::uint32_t kSePrograms = 0x80014620u;    // register the effect programs (ctx, block)
constexpr std::uint32_t kTick = 0x80015398u;          // tick(ctx), run at 4233600 / u16[ctx+0x58] Hz
constexpr std::uint32_t kTempo = 0x80015294u;         // tick rate from the tempo at ctx+0x53
constexpr std::uint32_t kPlaySe = 0x80019b70u;        // play(ctx, se, pan, vol)
constexpr std::uint32_t kSendWave = 0x80019060u;      // send_wave(ctx, wave, 0, 0)
constexpr std::uint32_t kStartMusic = 0x8001a5f8u;    // start_music(ctx, sequence)
constexpr std::uint32_t kSpuSetAddr = 0x8001d940u;    // libspu SpuSetTransferStartAddr(addr)
constexpr std::uint32_t kSpuWrite = 0x8001d8e0u;      // libspu SpuWrite(data, size)
constexpr std::uint32_t kMalloc = 0x80013104u;
constexpr std::uint32_t kFree = 0x8001336cu;
constexpr std::uint32_t kCritEnter = 0x80024b70u;
constexpr std::uint32_t kCritExit = 0x80024b60u;
constexpr std::uint32_t kReverbPreset = 0x2bdb8u;     // libspu Studio Large (RAM offset)
constexpr std::uint32_t kEffectVolume = 0x7e40u;      // what the game's SE wrapper passes at full SE volume
constexpr int kEffectMaxTicks = 1400;                 // ticks before treating an effect as a loop
constexpr std::uint8_t kFieldTempo = 0x3a;            // the driver's tick rate in the field (94 Hz)

constexpr std::uint32_t kTracks = (kCtx + 0x9c) & 0x1fffff;  // 24 sequencer track records
constexpr std::uint32_t kTrackSize = 0x58;
constexpr std::uint32_t kSeqAddr = 0x80140000u;
constexpr std::uint32_t kWaveAddr = 0x80100000u;
constexpr double kTailSeconds = 5.0;
constexpr std::uint32_t kMaxTicks = 120000;  // ~19 min at 104 Hz

std::uint32_t u32(const unsigned char *p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
std::uint16_t u16(const unsigned char *p) {
    std::uint16_t v;
    std::memcpy(&v, p, 2);
    return v;
}

void put(std::vector<std::uint8_t> &ram, std::uint32_t addr, const unsigned char *data, std::size_t n) {
    const std::size_t at = addr & 0x1fffff;
    if (at >= ram.size()) return;
    std::memcpy(ram.data() + at, data, std::min(n, ram.size() - at));
}

using Ptrs = std::array<std::uint32_t, 24>;
using Loop = std::pair<std::uint32_t, std::uint32_t>;  // (start, period)

// (start, period) of a loop whose length in seconds is within `tol` of `hint` and over which most tracks' read
// pointers repeat for a whole period, or nothing. ptrs[t-1] / cum[t] are the read pointers after tick t and the time
// at its end (cum[0] = 0).
std::optional<Loop> hinted_loop(const std::vector<Ptrs> &ptrs, const std::vector<double> &cum, double hint,
                                double tol = 0.01) {
    const std::size_t t = ptrs.size();
    if (hint <= 0 || cum[t] < 2 * hint * (1 + tol)) return std::nullopt;
    const double lo = hint * (1 - tol), hi = hint * (1 + tol);
    std::size_t j = t - 1;
    while (j > 0 && cum[t] - cum[j] < lo) --j;
    struct Best {
        std::size_t ok_count;
        double closeness;
        std::size_t per;
        std::vector<int> ok;
    };
    std::optional<Best> best;
    while (j > 0 && cum[t] - cum[j] <= hi) {
        const std::size_t per = t - j;
        if (2 * per > t) break;
        std::vector<int> active, ok;
        for (int i = 0; i < 24; ++i) {
            bool varies = false;
            for (std::size_t k = t - per + 1; k < t && !varies; ++k) varies = ptrs[k][i] != ptrs[t - per][i];
            if (!varies) continue;
            active.push_back(i);
            bool same = true;
            for (std::size_t k = 0; k < per && same; ++k) same = ptrs[t - per + k][i] == ptrs[t - 2 * per + k][i];
            if (same) ok.push_back(i);
        }
        const double closeness = -std::fabs(cum[t] - cum[j] - hint);
        if (!active.empty() && 2 * ok.size() >= active.size() &&
            (!best || ok.size() > best->ok_count || (ok.size() == best->ok_count && closeness > best->closeness))) {
            best = Best{ok.size(), closeness, per, ok};
        }
        --j;
    }
    if (!best) return std::nullopt;
    const std::size_t per = best->per;
    std::size_t start = t - 2 * per + 1;
    auto same_at = [&](std::size_t a) {
        for (int i : best->ok)
            if (ptrs[a][i] != ptrs[a + per][i]) return false;
        return true;
    };
    while (start > 1 && same_at(start - 2)) --start;
    return Loop{static_cast<std::uint32_t>(start), static_cast<std::uint32_t>(per)};
}

// (start, period) of the loop most tracks share when their parts cycle at different lengths (so the whole state
// repeats only after their LCM), from each track's own period over the second half of the capture; or nothing.
std::optional<Loop> majority_loop(const std::vector<Ptrs> &ptrs) {
    const std::size_t t = ptrs.size(), h = t / 2;
    std::vector<std::pair<int, std::size_t>> pers;  // (track, period)
    std::size_t active = 0;
    for (int i = 0; i < 24; ++i) {
        bool varies = false;
        for (std::size_t k = h + 1; k < t && !varies; ++k) varies = ptrs[k][i] != ptrs[h][i];
        if (!varies) continue;
        ++active;
        for (std::size_t per = 2; per < t / 4; ++per) {
            bool same = true;
            for (std::size_t k = h; k < t && same; ++k) same = ptrs[k - per][i] == ptrs[k][i];
            if (same) {
                pers.emplace_back(i, per);
                break;
            }
        }
    }
    if (pers.empty()) return std::nullopt;
    std::vector<std::size_t> periods;
    for (const auto &p : pers) periods.push_back(p.second);
    std::sort(periods.begin(), periods.end());
    periods.erase(std::unique(periods.begin(), periods.end()), periods.end());
    std::size_t best_per = 0;
    std::vector<int> best_ok;
    bool have = false;
    for (std::size_t per : periods) {
        std::vector<int> ok;
        for (const auto &p : pers)
            if (per % p.second == 0) ok.push_back(p.first);
        if (!have || ok.size() > best_ok.size()) {
            best_per = per;
            best_ok = ok;
            have = true;
        }
    }
    if (2 * best_ok.size() < active) return std::nullopt;
    std::size_t start = t - 2 * best_per + 1;
    auto same_at = [&](std::size_t a) {
        for (int i : best_ok)
            if (ptrs[a][i] != ptrs[a + best_per][i]) return false;
        return true;
    };
    while (start > 1 && same_at(start - 2)) --start;
    return Loop{static_cast<std::uint32_t>(start), static_cast<std::uint32_t>(best_per)};
}

}  // namespace

bool boot_driver(VpDisc &disc, bool effect_tempo, DriverState *out, std::string *error) {
    const std::vector<unsigned char> &exe = disc.exe();
    if (exe.size() < 0x800) {
        *error = "boot executable too short";
        return false;
    }
    const std::uint32_t taddr = u32(exe.data() + 0x18), tsize = u32(exe.data() + 0x1c);
    Mips &c = out->cpu;
    c = Mips();
    put(c.ram, taddr, exe.data() + 0x800, std::min<std::size_t>(tsize, exe.size() - 0x800));
    const bool jp = disc.region() == Region::kJapan;
    const std::uint32_t tt = jp ? 0x23800 : 0x24000, pr = jp ? 0x38000 : 0x39000;
    std::vector<unsigned char> blob;
    if (!disc.sectors(disc.valkyrie_bin_lba(), pr / 2048 + 8, &blob)) {
        *error = "cannot read VALKYRIE.BIN";
        return false;
    }
    const std::vector<unsigned char> prog = slz_decode(blob.data() + pr, blob.size() - pr);
    if (prog.empty()) {
        *error = "the effect programs are not where the driver expects them";
        return false;
    }
    auto heap = std::make_shared<std::uint32_t>(0x80180000u);
    c.hook(kMalloc, [heap](Mips &cc) {
        const std::uint32_t n = (cc.r[4] + 15) & ~15u;
        const std::uint32_t p = *heap;
        *heap += n;
        return p;
    });
    c.hook(kFree, [](Mips &) { return 0u; });
    c.call(kInit, {kCtx}, 50000000);
    std::memcpy(c.spuram.data() + 0x1010, blob.data() + tt + 0x550, pr - (tt + 0x550));
    constexpr std::uint32_t kProgAddr = 0x801f6ff0u;
    put(c.ram, kProgAddr, prog.data(), prog.size());
    c.call(kSePrograms, {kCtx, kProgAddr});
    // The resident tone table into the driver's bank slot 6 (ctx+0x1d40), sample offsets moved to SPU 0x1010.
    const std::uint32_t n = (u16(blob.data() + tt + 4) - 12) / 28;
    const std::uint32_t t = (kCtx + 0x1d40) & 0x1fffff;
    for (std::uint32_t i = 0; i < n; ++i) {
        unsigned char e[28];
        std::memcpy(e, blob.data() + tt + 0xc + 28 * i, 28);
        const std::uint32_t st = u32(e + 12) + 0x1010, lp = u32(e + 16) + 0x1010;
        std::memcpy(e + 12, &st, 4);
        std::memcpy(e + 16, &lp, 4);
        std::memcpy(c.ram.data() + t + 28 * i, e, 28);
    }
    std::memset(c.ram.data() + t + 28 * n, 0xff, 4);
    if (effect_tempo) {
        c.ram[(kCtx + 0x53) & 0x1fffff] = kFieldTempo;
        c.call(kTempo, {kCtx});
    }
    std::memcpy(out->reverb_preset, c.ram.data() + kReverbPreset, sizeof out->reverb_preset);
    return true;
}

std::vector<float> render_system_effect(const DriverState &booted, int se) {
    Mips c;  // a fresh CPU on the booted memory (no hooks: playing an effect allocates nothing)
    c.ram = booted.cpu.ram;
    c.spuram = booted.cpu.spuram;
    std::memcpy(c.spu, booted.cpu.spu, sizeof c.spu);
    const std::uint32_t slot = c.call(kPlaySe, {kCtx, static_cast<std::uint32_t>(se), 0, kEffectVolume});
    if (slot == 0) return {};
    const std::uint32_t sa = kCtx + 0x112c + 0x34 * (slot - 1);
    for (int tk = 1; tk < kEffectMaxTicks; ++tk) {
        c.tick = static_cast<std::uint32_t>(tk);
        c.call(kTick, {kCtx});
        if (c.rd(sa, 4) == 0) break;
    }
    const double rate = 4233600.0 / std::max<std::uint32_t>(1, c.rd(kCtx + 0x58, 2));
    // Only the voice and key registers: the reverb stays as the game set it up (the preset below).
    std::vector<SpuWrite> events;
    for (const SpuWrite &w : c.log) {
        if (w.reg == 0x184 || w.reg == 0x186 || w.reg == 0x1a2 || (w.reg >= 0x1c0 && w.reg < 0x200)) continue;
        events.push_back(w);
    }
    std::vector<float> out =
        render_effect(events, booted.cpu.spuram, 44100.0 / rate, booted.reverb_preset, 0xf204, 0x6400, 44100 * 2);
    std::size_t first = out.size() / 2, last = 0;
    for (std::size_t k = 0; k < out.size() / 2; ++k) {
        if (std::max(std::fabs(out[2 * k]), std::fabs(out[2 * k + 1])) >= 1.0f) {
            first = std::min(first, k);
            last = k;
        }
    }
    if (first > last) return {};
    return std::vector<float>(out.begin() + 2 * first, out.begin() + 2 * (last + 1));
}

bool capture_song(VpDisc &disc, int file_no, double hint_s, SongCapture *cap, std::string *error) {
    std::vector<unsigned char> data;
    if (!disc.file(file_no, &data)) {
        *error = "file " + std::to_string(file_no) + " is not on this disc";
        return false;
    }
    const std::uint32_t woff = u32(data.data());
    if (!(woff >= 16 && woff < data.size()) || std::memcmp(data.data() + 4, "SLZ", 3) != 0) {
        *error = "file " + std::to_string(file_no) + " is not a music file";
        return false;
    }
    auto st = std::make_unique<DriverState>();
    if (!boot_driver(disc, false, st.get(), error)) return false;
    Mips &c = st->cpu;
    put(c.ram, kWaveAddr, data.data(), data.size());
    const std::vector<unsigned char> seq = slz_decode(data.data() + 4, data.size() - 4);
    put(c.ram, kSeqAddr, seq.data(), seq.size());
    auto addr = std::make_shared<std::uint32_t>(0);
    c.hook(kSpuSetAddr, [addr](Mips &cc) {
        *addr = cc.r[4];
        return 0u;
    });
    c.hook(kSpuWrite, [addr](Mips &cc) {
        const std::uint32_t src = cc.r[4] & 0x1fffff, size = cc.r[5];
        for (std::uint32_t i = 0; i < size; ++i) cc.spuram[(*addr + i) & 0x7ffff] = cc.ram[(src + i) & 0x1fffff];
        return size;
    });
    c.hook(kCritEnter, [](Mips &) { return 0u; });
    c.hook(kCritExit, [](Mips &) { return 0u; });
    c.call(kSendWave, {kCtx, kWaveAddr + woff, 0, 0}, 50000000);
    cap->spuram = c.spuram;
    c.call(kStartMusic, {kCtx, kSeqAddr}, 50000000);

    std::vector<std::uint16_t> &targets = cap->targets;
    targets.clear();
    std::vector<Ptrs> ptrs;
    std::vector<double> cum{0.0};
    std::unordered_map<std::size_t, std::uint32_t> seen;  // state hash -> first tick
    std::optional<Loop> hinted;
    std::uint32_t hinted_tick = 0;
    std::optional<std::uint32_t> loop0, period0, end_tick;
    std::uint32_t last_change = 0;
    std::string prev, blk;
    std::uint32_t t = 0, stop_at = kMaxTicks;
    while (t < stop_at) {
        ++t;
        c.tick = t;
        c.call(kTick, {kCtx}, 50000000);
        targets.push_back(static_cast<std::uint16_t>(c.rd(kCtx + 0x58, 2)));
        cum.push_back(cum.back() + targets.back() / 4233600.0);
        blk.assign(reinterpret_cast<const char *>(c.ram.data() + kTracks), 24 * kTrackSize);
        Ptrs p;
        for (int i = 0; i < 24; ++i) p[i] = u32(reinterpret_cast<const unsigned char *>(blk.data()) + kTrackSize * i + 4);
        ptrs.push_back(p);
        if (blk != prev) last_change = t;
        prev = blk;
        if (loop0 || end_tick) continue;
        const double hz = 4233600.0 / std::max<std::uint16_t>(1, targets.back());
        if (t - last_change > 5 * hz) {  // nothing has changed for 5 s: the song has ended
            end_tick = last_change;
            stop_at = t + static_cast<std::uint32_t>(8 * hz);
            continue;
        }
        if (hint_s > 0 && !hinted && t % 1024 == 0 && cum[t] >= 2 * hint_s * 1.01) {
            hinted = hinted_loop(ptrs, cum, hint_s);
            if (hinted) {  // keep looking a while for an exact repeat of the whole state, which loops seamlessly
                hinted_tick = t;
                stop_at = std::min(kMaxTicks, t + static_cast<std::uint32_t>(std::max(120.0, 1.5 * hint_s) * hz));
            }
        }
        if (!hinted && t % 8192 == 0 && t >= 16384) {  // do most tracks loop on their own?
            hinted = majority_loop(ptrs);
            if (hinted) {
                hinted_tick = t;
                stop_at = std::min(kMaxTicks, t + static_cast<std::uint32_t>(120.0 * hz));
            }
        }
        const std::size_t key = std::hash<std::string_view>{}(blk);
        const auto it = seen.find(key);
        if (it != seen.end() && t - it->second >= hz) {
            const std::uint32_t first = it->second;
            bool frozen = true;  // the read pointers have not moved since: an effect or vibrato after the last note
            for (std::uint32_t j = first - 1; j < t && frozen; ++j) frozen = ptrs[j] == ptrs[first - 1];
            if (frozen) {
                std::uint32_t last_ptr = 1;
                for (std::uint32_t j = 0; j < t; ++j)
                    if (j == 0 || ptrs[j] != ptrs[j - 1]) last_ptr = j + 1;
                end_tick = last_ptr;
                stop_at = t + static_cast<std::uint32_t>(8 * hz);
            } else {
                loop0 = first;
                period0 = t - first;
                stop_at = t + static_cast<std::uint32_t>((kTailSeconds + 1.5) * hz);
                if (hint_s > 0 && !hinted) {  // run on far enough to check the Android loop length too
                    stop_at = std::max(stop_at, *loop0 + static_cast<std::uint32_t>(2 * hint_s * 1.01 * hz) + 8 +
                                                    static_cast<std::uint32_t>((kTailSeconds + 1.5) * hz));
                }
            }
        } else if (it == seen.end()) {
            seen.emplace(key, t);
        }
    }
    if (loop0 && !hinted && hint_s > 0) hinted = hinted_loop(ptrs, cum, hint_s);
    if (!loop0 && !end_tick && hinted) {
        loop0 = hinted->first;
        period0 = hinted->second;
        const std::uint32_t needed =
            hinted_tick + static_cast<std::uint32_t>((kTailSeconds + 1.5) * 4233600.0 / std::max<std::uint16_t>(1, targets.back()));
        if (t < needed) {
            *error = "capture too short after the loop";
            return false;
        }
    }
    if (!loop0 && !end_tick) {
        *error = "no loop or end within " + std::to_string(kMaxTicks) + " ticks";
        return false;
    }
    auto backoff = [&](std::uint32_t start, std::uint32_t per) {
        while (start > 1 && ptrs[start - 2] == ptrs[start - 2 + per]) --start;
        return start;
    };
    std::vector<Loop> cands;
    if (loop0) {
        for (std::uint32_t k : {4u, 3u, 2u}) {
            if (*period0 % k != 0) continue;
            const std::uint32_t pk = *period0 / k;
            bool ok = true;
            for (std::uint32_t j = *loop0; j < *loop0 + pk && ok; ++j) ok = ptrs[j - 1] == ptrs[j - 1 + pk];
            if (ok) {
                cands.emplace_back(backoff(*loop0, pk), pk);
                cands.emplace_back(*loop0, pk);
                break;
            }
        }
        cands.emplace_back(backoff(*loop0, *period0), *period0);
        cands.emplace_back(*loop0, *period0);
        std::vector<Loop> unique;
        for (const Loop &x : cands)
            if (std::find(unique.begin(), unique.end(), x) == unique.end()) unique.push_back(x);
        cands = unique;
        if (hinted) {  // the fallback when none loops seamlessly: last
            cands.erase(std::remove(cands.begin(), cands.end(), *hinted), cands.end());
            cands.push_back(*hinted);
        }
    }
    cap->events = std::move(c.log);
    cap->ticks = t;
    cap->end_tick = end_tick.value_or(0);
    cap->candidates = std::move(cands);
    return true;
}

}  // namespace valkyrie::ps1
