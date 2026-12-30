// TimeStretch: a tone played faster comes out shorter, at the same pitch and level, without jumps.
#include <cmath>
#include <cstdio>
#include <vector>

#include "native_port/audio/time_stretch.h"

int main() {
    constexpr int kRate = 48000, kIn = kRate * 4;
    constexpr double kHz = 440.0, kPi = 3.14159265358979;
    const double step = 0.5 * 2.0 * kPi * kHz / kRate;  // the largest sample-to-sample change of the tone
    int failures = 0;
    // speed, then the speed after half a second of output (tests switching).
    const double cases[][2] = {{1.0, 1.0}, {1.29, 1.29}, {1.5, 1.5}, {2.24, 2.24}, {3.0, 3.0}, {3.0, 1.0}, {1.0, 3.0}};
    for (const auto &c : cases) {
        valkyrie::audio::TimeStretch ts;
        int pos = 0;
        auto pull = [&](float &l, float &r) {
            if (pos >= kIn) return false;
            l = r = static_cast<float>(0.5 * std::sin(2.0 * kPi * kHz * pos++ / kRate));
            return true;
        };
        std::vector<float> out;
        float l = 0, r = 0;
        while (ts.next(out.size() < kRate / 2 ? c[0] : c[1], kRate, pull, l, r)) out.push_back(l);
        int crossings = 0;
        double energy = 0, jump = 0;
        for (std::size_t i = 1; i < out.size(); ++i) {
            crossings += out[i - 1] < 0 && out[i] >= 0;
            energy += out[i] * out[i];
            jump = std::fmax(jump, std::fabs(out[i] - out[i - 1]));
        }
        const double seconds = static_cast<double>(out.size()) / kRate;
        const double hz = crossings / seconds, rms = std::sqrt(energy / out.size());
        const double half = 0.5 * c[0];  // input seconds used by the first half second
        const double want = 0.5 + (4.0 - half) / c[1];
        // The last read-ahead plays unstretched when the source ends, so the length may run a little over.
        const bool ok = std::fabs(seconds - want) < 0.08 && std::fabs(hz - kHz) < 5 && std::fabs(rms - 0.3536) < 0.02 &&
                        jump < step * 1.5;
        std::printf("speed %.2f then %.2f: %.2f s (want %.2f), %.1f Hz, rms %.3f, largest step %.4f %s\n", c[0], c[1],
                    seconds, want, hz, rms, jump, ok ? "ok" : "FAIL");
        failures += !ok;
    }
    return failures != 0;
}
