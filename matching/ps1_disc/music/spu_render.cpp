// Renders a capture.py event file (the sound driver's SPU register writes, tick by tick) through a model of the PS1
// SPU after the psx-spx documentation: SPU ADPCM, pitch counter with the hardware's 4-point Gaussian interpolation,
// ADSR envelopes, fixed / sweep volumes, and the reverb unit (22.05 kHz, its documented formula, on a private work
// buffer the size of the reverb area). Output: raw float32 stereo at 44.1 kHz (one SPU sample per output sample).
//
//   spu_render <in.evt> <out.f32> [--loop-tail-seconds S] [--loop START PERIOD]
//     (--loop: loop start and period in ticks in place of the file's; PERIOD 0 = no loop)
//   spu_render --post <in.f32> <out.wav> <gain> <ceiling>
//     applies a gain, a look-ahead peak limiter (no added delay, so loop points stay put) at `ceiling` (linear), and
//     writes 16-bit PCM WAV at 44.1 kHz with TPDF dither.
// Prints one line: "samples N loop_start A loop_end B peak P rms R seam_diff D" (loop values -1 without a loop).
// With a loop, the output is cut at the loop end; the loop region starts S seconds (default 5) after the sequence's
// loop start, so the notes and reverb left over from before the loop have died away and both ends of the region
// sound the same (seam_diff: RMS of the difference over the 0.5 s after each end, relative to the signal's RMS).
// Above 0.01 (a voice that runs on freely across the loop) the last 46 ms before the loop end are crossfaded into
// the audio leading into the loop start.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

const int kGauss[512] = {
#include "../../../native_port/audio/spu_gauss.inc"
};

int clamp16(int v) { return v < -32768 ? -32768 : v > 32767 ? 32767 : v; }

struct Voice {
    const std::uint8_t *ram = nullptr;
    std::uint16_t regs[8] = {};
    bool on = false;
    enum Phase { kOff, kAttack, kDecay, kSustain, kRelease } phase = kOff;
    int env = 0, wait = 0;
    std::uint32_t addr = 0, rep = 0, cnt = 0;
    int hist[4] = {}, p1 = 0, p2 = 0, pos = 0, flags = 0;
    int buf[28] = {};
    // Sweep volume state (per side): current level.
    int vol_cur[2] = {0, 0};

    void decode() {
        static const int kPos[5] = {0, 60, 115, 98, 122}, kNeg[5] = {0, 0, -52, -55, -60};
        const std::uint8_t *b = ram + (addr & 0x7fff0);
        int sh = b[0] & 15, f = (b[0] >> 4) & 7;
        if (sh > 12) sh = 9;
        if (f > 4) f = 4;
        flags = b[1];
        for (int i = 0; i < 28; ++i) {
            int n = (b[2 + i / 2] >> ((i & 1) * 4)) & 15;
            if (n & 8) n -= 16;
            int s = (n << 12) >> sh;
            s += (p1 * kPos[f] + p2 * kNeg[f] + 32) >> 6;
            s = clamp16(s);
            p2 = p1;
            p1 = s;
            buf[i] = s;
        }
        if (flags & 4) rep = addr;
    }
    void key_on() {
        addr = regs[3] * 8u;
        rep = regs[7] * 8u;
        cnt = 0;
        std::memset(hist, 0, sizeof hist);
        p1 = p2 = 0;
        pos = 0;
        decode();
        env = 0;
        phase = kAttack;
        wait = 0;
        on = true;
    }
    void key_off() {
        if (phase != kOff) {
            phase = kRelease;
            wait = 0;
        }
    }
    void next_block() {
        if (flags & 1) {
            addr = rep;
            if (!(flags & 2)) {
                phase = kRelease;
                env = 0;
                on = false;
            }
        } else {
            addr = (addr + 16) & 0x7ffff;
        }
        decode();
    }
    void adsr_step() {
        const int a1 = regs[4], a2 = regs[5];
        bool exp, inc;
        int shift, step;
        switch (phase) {
        case kAttack: exp = a1 >> 15; shift = (a1 >> 10) & 31; step = 7 - ((a1 >> 8) & 3); inc = true; break;
        case kDecay: exp = true; shift = (a1 >> 4) & 15; step = -8; inc = false; break;
        case kSustain: {
            exp = a2 >> 15;
            inc = !((a2 >> 14) & 1);
            shift = (a2 >> 8) & 31;
            const int st = (a2 >> 6) & 3;
            step = inc ? 7 - st : -8 + st;
            break;
        }
        default: exp = (a2 >> 5) & 1; shift = a2 & 31; step = -8; inc = false; break;
        }
        if (wait > 0) {
            --wait;
            return;
        }
        int cyc = 1 << std::max(0, shift - 11);
        int stp = step << std::max(0, 11 - shift);
        if (exp && inc && env > 0x6000) cyc *= 4;
        if (exp && !inc) stp = stp * env >> 15;
        env = std::max(0, std::min(0x7fff, env + stp));
        wait = cyc - 1;
        if (phase == kAttack && env >= 0x7fff) phase = kDecay;
        else if (phase == kDecay && env <= ((a1 & 15) + 1) * 0x800) phase = kSustain;
    }
    // Voice volume for one side: fixed (bit 15 clear: 15-bit signed level x 2) or a sweep (advanced per sample).
    int volume(int side) {
        const int x = regs[side];
        if (!(x & 0x8000)) {
            int v = (x & 0x7fff) << 1;
            if (v & 0x8000) v -= 0x10000;
            vol_cur[side] = v;
            return v;
        }
        // Sweep: bit 14 exponential, 13 decrease, 12 phase (negative), 6-2 shift, 1-0 step. Moves the current level.
        const bool expo = (x >> 14) & 1, dec = (x >> 13) & 1;
        const int shift = (x >> 2) & 31, st = x & 3;
        int step = dec ? -8 + st : 7 - st;
        int s = step << std::max(0, 11 - shift);
        int cur = std::abs(vol_cur[side]);
        if (expo && dec) s = s * cur >> 15;
        if (expo && !dec && cur > 0x6000) s >>= 2;
        // Spread the per-update change over the cycle length (1 << (shift - 11)) samples.
        const int cyc = 1 << std::max(0, shift - 11);
        cur = std::max(0, std::min(0x7fff, cur + s / cyc));
        vol_cur[side] = ((x >> 12) & 1) ? -cur : cur;
        return vol_cur[side];
    }
    // One output sample (before voice volume); advances the voice.
    int sample() {
        if (phase == kOff) return 0;
        if (phase == kRelease && env == 0) {
            phase = kOff;
            on = false;
            return 0;
        }
        const int i = (cnt >> 4) & 0xff;
        const int s = (kGauss[0xff - i] * hist[0] >> 15) + (kGauss[0x1ff - i] * hist[1] >> 15) +
                      (kGauss[0x100 + i] * hist[2] >> 15) + (kGauss[i] * hist[3] >> 15);
        const int out = s * env >> 15;
        adsr_step();
        cnt += std::min<int>(regs[2], 0x3fff);
        while (cnt >= 0x1000) {
            cnt -= 0x1000;
            hist[0] = hist[1];
            hist[1] = hist[2];
            hist[2] = hist[3];
            hist[3] = buf[pos++];
            if (pos == 28) {
                pos = 0;
                if (on) next_block();
                else std::fill(buf, buf + 28, 0);
            }
        }
        return out;
    }
};

// Reverb after psx-spx "SPU Reverb Formula", run at 22.05 kHz on a ring buffer (mBase*8 .. 0x7ffff in halfwords).
struct Reverb {
    std::uint16_t regs[32] = {};
    std::uint16_t mbase = 0;
    std::vector<float> ring;
    std::size_t cur = 0;
    // Half-band resampling filters (39 taps, windowed sinc) for the 44.1 <-> 22.05 kHz steps the hardware also makes.
    std::vector<float> fir;
    std::vector<float> inL, inR;  // 44.1 kHz input history
    float outL[2] = {}, outR[2] = {};
    std::vector<float> upL, upR;  // 22.05 kHz output history for the upsampler
    int phase = 0;

    Reverb() {
        const int n = 39;
        fir.resize(n);
        double sum = 0;
        for (int i = 0; i < n; ++i) {
            const double x = i - (n - 1) / 2.0;
            const double sinc = x == 0 ? 0.5 : std::sin(M_PI * x / 2) / (M_PI * x);
            const double w = 0.42 - 0.5 * std::cos(2 * M_PI * i / (n - 1)) + 0.08 * std::cos(4 * M_PI * i / (n - 1));
            fir[i] = static_cast<float>(sinc * w);
            sum += fir[i];
        }
        for (float &f : fir) f = static_cast<float>(f / sum);
        inL.assign(n, 0);
        inR.assign(n, 0);
        upL.assign(n, 0);
        upR.assign(n, 0);
    }
    static float sv(std::uint16_t x) { return static_cast<std::int16_t>(x) / 32768.0f; }
    void set_base(std::uint16_t b) {
        if (b == mbase && !ring.empty()) return;
        mbase = b;
        const std::size_t size = 0x40000 - static_cast<std::size_t>(b) * 4;
        ring.assign(std::max<std::size_t>(size, 4), 0.0f);
        cur = 0;
    }
    void step22(float Lin, float Rin, float *Lo, float *Ro) {
        if (ring.empty()) set_base(mbase);
        auto o = [&](int r) { return static_cast<std::size_t>(regs[r]) * 4; };
        const std::size_t n = ring.size();
        auto A = [&](std::size_t off, long d = 0) -> float & {
            return ring[(cur + off + n + static_cast<std::size_t>(d + static_cast<long>(n))) % n];
        };
        auto clip = [](float v) { return std::max(-32768.0f, std::min(32767.0f, v)); };
        enum {
            dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1,
            mLCOMB2, mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF,
            mLAPF1, mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN
        };
        const float iir = sv(regs[vIIR]), wall = sv(regs[vWALL]), apf1 = sv(regs[vAPF1]), apf2 = sv(regs[vAPF2]);
        Lin *= sv(regs[vLIN]);
        Rin *= sv(regs[vRIN]);
        A(o(mLSAME)) = clip((Lin + A(o(dLSAME)) * wall - A(o(mLSAME), -1)) * iir + A(o(mLSAME), -1));
        A(o(mRSAME)) = clip((Rin + A(o(dRSAME)) * wall - A(o(mRSAME), -1)) * iir + A(o(mRSAME), -1));
        A(o(mLDIFF)) = clip((Lin + A(o(dRDIFF)) * wall - A(o(mLDIFF), -1)) * iir + A(o(mLDIFF), -1));
        A(o(mRDIFF)) = clip((Rin + A(o(dLDIFF)) * wall - A(o(mRDIFF), -1)) * iir + A(o(mRDIFF), -1));
        float L = sv(regs[vCOMB1]) * A(o(mLCOMB1)) + sv(regs[vCOMB2]) * A(o(mLCOMB2)) +
                  sv(regs[vCOMB3]) * A(o(mLCOMB3)) + sv(regs[vCOMB4]) * A(o(mLCOMB4));
        float R = sv(regs[vCOMB1]) * A(o(mRCOMB1)) + sv(regs[vCOMB2]) * A(o(mRCOMB2)) +
                  sv(regs[vCOMB3]) * A(o(mRCOMB3)) + sv(regs[vCOMB4]) * A(o(mRCOMB4));
        auto apf = [&](float v, int m, int d, float g) {
            const float t = A(o(m) + n - o(d));
            v = v - g * t;
            A(o(m)) = clip(v);
            return v * g + t;
        };
        L = apf(apf(L, mLAPF1, dAPF1, apf1), mLAPF2, dAPF2, apf2);
        R = apf(apf(R, mRAPF1, dAPF1, apf1), mRAPF2, dAPF2, apf2);
        *Lo = L;
        *Ro = R;
        cur = (cur + 1) % n;
    }
    // One 44.1 kHz input sample pair in, one 44.1 kHz wet output pair out (before vLOUT / vROUT).
    void process(float l, float r, float *ol, float *orr) {
        inL.erase(inL.begin());
        inL.push_back(l);
        inR.erase(inR.begin());
        inR.push_back(r);
        if (phase == 0) {
            float dl = 0, dr = 0;
            for (std::size_t i = 0; i < fir.size(); ++i) {
                dl += fir[i] * inL[i];
                dr += fir[i] * inR[i];
            }
            float wl, wr;
            step22(dl, dr, &wl, &wr);
            upL.erase(upL.begin());
            upL.push_back(wl);
            upR.erase(upR.begin());
            upR.push_back(wr);
        }
        // Upsample: zero-stuffed history filtered by the same half-band (x2 gain).
        float sl = 0, sr = 0;
        const int n = static_cast<int>(fir.size());
        for (int i = 0; i < n; ++i) {
            // tap i sees the zero-stuffed sample at offset (n-1-i) from now; non-zero on even offsets for phase 0.
            const int j = n - 1 - i;  // samples back from now in the zero-stuffed 44.1 kHz stream
            if ((j & 1) != phase) continue;  // non-zero only on the 22.05 kHz sample instants
            const int k = static_cast<int>(upL.size()) - 1 - (j - phase) / 2;
            if (k < 0) continue;
            sl += fir[i] * upL[k];
            sr += fir[i] * upR[k];
        }
        *ol = 2 * sl;
        *orr = 2 * sr;
        phase ^= 1;
    }
};

std::uint32_t rd32(const std::vector<std::uint8_t> &b, std::size_t &p) {
    std::uint32_t v;
    std::memcpy(&v, b.data() + p, 4);
    p += 4;
    return v;
}

int post(const char *in, const char *outp, double gain, double ceiling) {
    std::FILE *f = std::fopen(in, "rb");
    if (!f) return 1;
    std::vector<float> x;
    {
        float tmp[8192];
        for (std::size_t n; (n = std::fread(tmp, sizeof(float), 8192, f)) > 0;) x.insert(x.end(), tmp, tmp + n);
        std::fclose(f);
    }
    const std::size_t n = x.size() / 2;
    const int W = 96;  // ~2 ms look-ahead / attack
    // Gain each sample needs, a minimum over +-W, a centred box average of W+1 (stays below the need at every peak),
    // then a slow release (~150 ms) that only ever lowers the gain further.
    std::vector<float> need(n), m(n), g(n);
    for (std::size_t k = 0; k < n; ++k) {
        const double a = std::max(std::fabs(x[2 * k]), std::fabs(x[2 * k + 1])) * gain;
        need[k] = a > ceiling ? static_cast<float>(ceiling / a) : 1.0f;
    }
    for (std::size_t k = 0; k < n; ++k) {
        float v = 1.0f;
        const std::size_t a = k >= static_cast<std::size_t>(W) ? k - W : 0, b = std::min(n - 1, k + W);
        for (std::size_t j = a; j <= b; ++j) v = std::min(v, need[j]);
        m[k] = v;
    }
    double acc = 0;
    std::vector<double> pre(n + 1, 0.0);
    for (std::size_t k = 0; k < n; ++k) pre[k + 1] = pre[k] + m[k];
    const double rel = 1.0 - std::exp(-1.0 / (0.15 * 44100));
    double cur = 1.0;
    for (std::size_t k = 0; k < n; ++k) {
        const std::size_t a = k >= static_cast<std::size_t>(W / 2) ? k - W / 2 : 0, b = std::min(n, k + W / 2 + 1);
        acc = (pre[b] - pre[a]) / static_cast<double>(b - a);
        cur = std::min(acc, cur + (1.0 - cur) * rel);
        g[k] = static_cast<float>(cur);
    }
    std::FILE *o = std::fopen(outp, "wb");
    if (!o) return 1;
    auto w32 = [&](std::uint32_t v) { std::fwrite(&v, 4, 1, o); };
    auto w16 = [&](std::uint16_t v) { std::fwrite(&v, 2, 1, o); };
    const std::uint32_t bytes = static_cast<std::uint32_t>(n * 4);
    std::fwrite("RIFF", 1, 4, o); w32(36 + bytes); std::fwrite("WAVEfmt ", 1, 8, o);
    w32(16); w16(1); w16(2); w32(44100); w32(44100 * 4); w16(4); w16(16);
    std::fwrite("data", 1, 4, o); w32(bytes);
    std::uint32_t seed = 0x12345678u;
    auto rnd = [&]() { seed = seed * 1664525u + 1013904223u; return (seed >> 8) / 16777216.0; };
    std::vector<std::int16_t> pcm(n * 2);
    int clipped = 0;
    double reduced = 1.0;
    for (std::size_t k = 0; k < n; ++k) {
        reduced = std::min(reduced, static_cast<double>(g[k]));
        for (int c = 0; c < 2; ++c) {
            const double v = x[2 * k + c] * gain * g[k] * 32767.0 + (rnd() - rnd());
            const long q = std::lround(v);
            if (q > 32767 || q < -32768) ++clipped;
            pcm[2 * k + c] = static_cast<std::int16_t>(q > 32767 ? 32767 : q < -32768 ? -32768 : q);
        }
    }
    std::fwrite(pcm.data(), 2, pcm.size(), o);
    std::fclose(o);
    std::printf("post: gain %.3f, limiter max reduction %.2f dB, clipped %d\n", gain, 20 * std::log10(reduced), clipped);
    return 0;
}

}  // namespace

int main(int argc, char **argv) {
    if (argc >= 6 && std::string(argv[1]) == "--post") return post(argv[2], argv[3], std::atof(argv[4]), std::atof(argv[5]));
    if (argc < 3) {
        std::fprintf(stderr, "usage: spu_render <in.evt> <out.f32> [--loop-tail-seconds S]\n");
        return 2;
    }
    double tail_s = 5.0;
    for (int i = 3; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--loop-tail-seconds") tail_s = std::atof(argv[i + 1]);
    std::FILE *f = std::fopen(argv[1], "rb");
    if (!f) return 1;
    std::vector<std::uint8_t> b;
    {
        std::uint8_t tmp[1 << 16];
        for (std::size_t n; (n = std::fread(tmp, 1, sizeof tmp, f)) > 0;) b.insert(b.end(), tmp, tmp + n);
        std::fclose(f);
    }
    if (b.size() < 24 || std::memcmp(b.data(), "VPEV", 4) != 0) return 1;
    std::size_t p = 4;
    rd32(b, p);
    const std::uint32_t ticks = rd32(b, p);
    std::uint32_t loop_start = rd32(b, p), period = rd32(b, p);
    const std::uint32_t end_tick = rd32(b, p);
    for (int i = 3; i + 2 < argc; ++i) {
        if (std::string(argv[i]) == "--loop") {
            loop_start = static_cast<std::uint32_t>(std::atol(argv[i + 1]));
            period = static_cast<std::uint32_t>(std::atol(argv[i + 2]));
        }
    }
    std::vector<std::uint16_t> targets(ticks);
    std::memcpy(targets.data(), b.data() + p, ticks * 2);
    p += ticks * 2;
    std::vector<std::uint8_t> ram(b.begin() + p, b.begin() + p + 0x80000);
    p += 0x80000;
    const std::uint32_t nev = rd32(b, p);
    struct Ev { std::uint32_t tick; std::uint16_t reg, val; };
    std::vector<Ev> ev(nev);
    for (std::uint32_t i = 0; i < nev; ++i) {
        std::memcpy(&ev[i].tick, b.data() + p, 4);
        std::memcpy(&ev[i].reg, b.data() + p + 4, 2);
        std::memcpy(&ev[i].val, b.data() + p + 6, 2);
        p += 8;
    }

    // Sample position of each tick start (tick t lasts targets[t-1] / 96 samples: 4233600 / 44100 = 96).
    std::vector<double> tick_pos(ticks + 2, 0.0);
    for (std::uint32_t t = 1; t <= ticks; ++t) tick_pos[t + 1] = tick_pos[t] + targets[t - 1] / 96.0;
    const double rate_hz = 4233600.0 / targets.back();
    const std::uint32_t tail_ticks = static_cast<std::uint32_t>(tail_s * rate_hz);
    long loop_a = -1, loop_b = -1;
    std::size_t total;
    if (period) {
        const std::uint32_t ta = loop_start + tail_ticks, tb = ta + period;
        if (tb + 1 > ticks) {
            std::fprintf(stderr, "capture too short for the loop tail\n");
            return 1;
        }
        loop_a = static_cast<long>(std::lround(tick_pos[ta]));
        loop_b = static_cast<long>(std::lround(tick_pos[tb]));
        total = static_cast<std::size_t>(std::lround(tick_pos[ticks]));  // render past the end for the seam check
    } else {
        total = static_cast<std::size_t>(std::lround(tick_pos[ticks]));
    }

    Voice v[24];
    for (Voice &x : v) x.ram = ram.data();
    Reverb rv;
    std::uint32_t eon = 0;
    std::uint16_t vlout = 0, vrout = 0;
    std::vector<float> out(total * 2, 0.0f);
    std::size_t ei = 0;
    std::uint32_t tick = 0;
    double next = 0;
    int warn_noise = 0, warn_pmod = 0;
    for (std::size_t k = 0; k < total; ++k) {
        while (k >= next && tick <= ticks) {
            for (; ei < nev && ev[ei].tick == tick; ++ei) {
                const std::uint16_t o = ev[ei].reg, val = ev[ei].val;
                if (o < 0x180) {
                    v[o >> 4].regs[(o & 15) >> 1] = val;
                } else if (o == 0x188 || o == 0x18a) {
                    const std::uint32_t bits = static_cast<std::uint32_t>(val) << (o == 0x18a ? 16 : 0);
                    for (int i = 0; i < 24; ++i)
                        if (bits >> i & 1) v[i].key_on();
                } else if (o == 0x18c || o == 0x18e) {
                    const std::uint32_t bits = static_cast<std::uint32_t>(val) << (o == 0x18e ? 16 : 0);
                    for (int i = 0; i < 24; ++i)
                        if (bits >> i & 1) v[i].key_off();
                } else if (o == 0x198) {
                    eon = (eon & ~0xffffu) | val;
                } else if (o == 0x19a) {
                    eon = (eon & 0xffffu) | static_cast<std::uint32_t>(val) << 16;
                } else if (o == 0x184) {
                    vlout = val;
                } else if (o == 0x186) {
                    vrout = val;
                } else if (o == 0x1a2) {
                    rv.set_base(val);
                } else if (o >= 0x1c0 && o < 0x200) {
                    rv.regs[(o - 0x1c0) >> 1] = val;
                } else if ((o == 0x194 || o == 0x196) && val) {
                    ++warn_noise;
                } else if ((o == 0x190 || o == 0x192) && val) {
                    ++warn_pmod;
                }
            }
            ++tick;
            next = tick_pos[std::min<std::uint32_t>(tick + 1, ticks + 1)];
        }
        float l = 0, r = 0, wl = 0, wr = 0;
        for (int i = 0; i < 24; ++i) {
            if (v[i].phase == Voice::kOff) continue;
            const int s = v[i].sample();
            const float a = static_cast<float>(s * v[i].volume(0) >> 15), c = static_cast<float>(s * v[i].volume(1) >> 15);
            l += a;
            r += c;
            if (eon >> i & 1) {
                wl += a;
                wr += c;
            }
        }
        float ol, orr;
        rv.process(wl, wr, &ol, &orr);
        out[2 * k] = (l + ol * Reverb::sv(vlout)) / 32768.0f;
        out[2 * k + 1] = (r + orr * Reverb::sv(vrout)) / 32768.0f;
    }
    if (warn_noise || warn_pmod)
        std::fprintf(stderr, "note: noise writes %d, pitch-modulation writes %d (not modelled)\n", warn_noise, warn_pmod);

    std::size_t n_out = total;
    double seam = -1;
    if (period) {
        // Seam check: the 0.5 s after the loop start vs the 0.5 s after the loop end.
        const std::size_t w = 22050;
        double d = 0, s = 0;
        for (std::size_t i = 0; i < w && loop_b + static_cast<long>(i) < static_cast<long>(total); ++i) {
            for (int c = 0; c < 2; ++c) {
                const double x = out[2 * (loop_a + i) + c], y = out[2 * (loop_b + i) + c];
                d += (x - y) * (x - y);
                s += x * x;
            }
        }
        seam = s > 0 ? std::sqrt(d / s) : 0;
        n_out = static_cast<std::size_t>(loop_b);
        if (seam > 0.01) {
            // The two ends differ (a voice running on across the loop): crossfade the last 46 ms before the loop end
            // into the audio that leads into the loop start, so the jump back is continuous.
            const long F = 2048;
            for (long i = 0; i < F && loop_a - F + i >= 0; ++i) {
                const float wgt = static_cast<float>(i + 1) / F;
                for (int c = 0; c < 2; ++c) {
                    float &y = out[2 * (loop_b - F + i) + c];
                    y = y * (1 - wgt) + out[2 * (loop_a - F + i) + c] * wgt;
                }
            }
        }
    } else {
        // No loop: stop once the output has stayed below -90 dBFS for a second after the sequence ended.
        const std::size_t from = static_cast<std::size_t>(std::lround(tick_pos[std::min(end_tick + 1, ticks)]));
        std::size_t last = from;
        for (std::size_t k = from; k < total; ++k)
            if (std::fabs(out[2 * k]) > 3e-5f || std::fabs(out[2 * k + 1]) > 3e-5f) last = k;
        n_out = std::min(total, last + 4410);
    }
    double peak = 0, sq = 0;
    for (std::size_t i = 0; i < n_out * 2; ++i) {
        peak = std::max(peak, static_cast<double>(std::fabs(out[i])));
        sq += static_cast<double>(out[i]) * out[i];
    }
    std::FILE *o = std::fopen(argv[2], "wb");
    if (!o) return 1;
    std::fwrite(out.data(), sizeof(float), n_out * 2, o);
    std::fclose(o);
    std::printf("samples %zu loop_start %ld loop_end %ld peak %.6f rms %.6f seam_diff %.4f\n", n_out, loop_a, loop_b,
                peak, std::sqrt(sq / std::max<std::size_t>(1, n_out * 2)), seam);
    return 0;
}
