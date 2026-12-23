// Checks frame_pacer_next (src/frame_pacer.cpp) and simulates the windowed loop against a display: frames start
// when the pacer says (plus sleep overshoot), take a jittery amount of work, and are shown at the first refresh after
// they are ready (one picture per refresh at most). Prints how long each picture stays on screen, in refreshes, for
// the old timer-only loop and for the pacer. `frame_pacer_test` fails if the pacer's checks fail.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <map>
#include <random>

#include "../src/frame_pacer.h"

namespace {

int g_failures = 0;
#define CHECK(c)                                                         \
    do {                                                                 \
        if (!(c)) {                                                      \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #c); \
            ++g_failures;                                                \
        }                                                                \
    } while (0)

constexpr std::int64_t kMs = 1000000;

void unit_checks() {
    FramePacerVsync none;
    // Timer only: target advances by the period.
    auto s = frame_pacer_next(100 * kMs, 33333333, 100 * kMs, none);
    CHECK(s.target_ns == 100 * kMs + 33333333 && !s.reanchored && s.refreshes == 0);
    // Late by more than half a frame: restart from now.
    s = frame_pacer_next(0, 33333333, 60 * kMs, none);
    CHECK(s.reanchored && s.target_ns == 60 * kMs);
    // Slightly late: keep the schedule.
    s = frame_pacer_next(0, 33333333, 40 * kMs, none);
    CHECK(!s.reanchored && s.target_ns == 33333333);
    // 60 Hz display, 1/30 s: two refreshes, on the vsync grid.
    FramePacerVsync v{true, 1000 * kMs + 300000, 16683333};  // 59.94 Hz
    s = frame_pacer_next(1000 * kMs + 300000, 33333333, 1001 * kMs, v);
    CHECK(s.refreshes == 2 && s.period_ns == 2 * 16683333 && s.target_ns == v.last_ns + 2 * 16683333);
    // Off-grid previous target snaps to the nearest refresh.
    s = frame_pacer_next(1000 * kMs + 5 * kMs, 33333333, 1001 * kMs, v);
    CHECK(s.target_ns == v.last_ns + 2 * 16683333);
    // 120 Hz, 1/60 s: two refreshes. 144 Hz, 1/30 s: 4.8 refreshes -> not locked, but snapped to the grid.
    FramePacerVsync v120{true, 0, 8333333};
    CHECK(frame_pacer_next(0, 16666666, 0, v120).refreshes == 2);
    FramePacerVsync v144{true, 0, 6944444};
    s = frame_pacer_next(0, 33333333, 0, v144);
    CHECK(s.refreshes == 0 && s.target_ns % 6944444 == 0);
    // Restart after a stall goes to the next refresh after now.
    s = frame_pacer_next(0, 33333333, 500 * kMs + 1, v120);
    CHECK(s.reanchored && s.target_ns >= 500 * kMs && s.target_ns - 500 * kMs <= 8333333 && s.target_ns % 8333333 == 0);
}

struct SimResult {
    std::map<int, int> shown;  // refreshes on screen -> pictures
    int frames = 0;
};

// old = the loop before the pacer (timer in whole microseconds, catch-up up to 100 ms, no vsync).
SimResult simulate(bool old, double refresh_hz, std::int64_t game_period_ns, double work_ms, double jitter_ms,
                   unsigned seed, int frames) {
    std::mt19937 rng(seed);
    std::normal_distribution<double> work(work_ms, jitter_ms);
    std::exponential_distribution<double> overshoot(1.0 / 0.15);  // ms
    std::uniform_real_distribution<double> uni(0, 1);
    const std::int64_t refresh = static_cast<std::int64_t>(1e9 / refresh_hz);
    const std::int64_t phase = 3 * kMs + 123457;  // the display's vsync phase against the loop's clock
    const auto vsync_at_or_after = [&](std::int64_t t) {
        return phase + ((t - phase + refresh - 1) / refresh) * refresh;
    };
    std::int64_t now = 1000 * kMs, target = now, last_shown = 0;
    std::int64_t prev_shown = -1;
    FramePacerStep step{now, game_period_ns, 0, false};
    FramePacerSwap swap;
    SimResult r;
    const long period_us = static_cast<long>(game_period_ns / 1000);
    for (int f = 0; f < frames; ++f) {
        // frame work and present
        double w = std::max(0.5, work(rng));
        if (uni(rng) < 0.003) w += 40;  // an occasional hitch
        now += static_cast<std::int64_t>(w * kMs);
        if (!old) {
            swap.add_work(static_cast<std::int64_t>(w * kMs));
            const std::int64_t hold = swap.hold_until(step, refresh);
            if (hold > now) now = hold + static_cast<std::int64_t>(overshoot(rng) * kMs);
        }
        const std::int64_t ready = now + kMs;  // compositor margin
        std::int64_t shown = vsync_at_or_after(ready);
        if (shown <= last_shown) shown = last_shown + refresh;
        last_shown = shown;
        // The swap blocks while two pictures are already waiting (drawable pool).
        if (now < shown - 2 * refresh) now = shown - 2 * refresh;
        if (prev_shown >= 0) r.shown[static_cast<int>(std::llround(static_cast<double>(shown - prev_shown) / refresh))]++;
        prev_shown = shown;
        ++r.frames;
        // schedule
        if (old) {
            target += period_us * 1000;
            if (target > now) {
                now = target;
            } else if (now - target > 100 * kMs) {
                target = now;
            }
        } else {
            FramePacerVsync v{true, vsync_at_or_after(now) - refresh, refresh};
            step = frame_pacer_next(target, game_period_ns, now, v);
            target = step.target_ns;
            if (target > now) now = target;
        }
        now += static_cast<std::int64_t>(overshoot(rng) * kMs);
    }
    return r;
}

void report(const char *name, const SimResult &r, int expect) {
    int other = 0, total = 0;
    for (const auto &[k, n] : r.shown) {
        total += n;
        if (k != expect) other += n;
    }
    std::printf("  %-34s off-cadence %5.1f%%  [", name, total ? 100.0 * other / total : 0.0);
    for (const auto &[k, n] : r.shown) std::printf(" %dx:%d", k, n);
    std::printf(" ]\n");
}

}  // namespace

int main() {
    unit_checks();
    struct Case {
        double hz;
        std::int64_t period;
        int expect;
        const char *name;
    } cases[] = {
        {60.0, 33333333, 2, "60 Hz display, 30 fps"},   {59.94, 33333333, 2, "59.94 Hz display, 30 fps"},
        {60.0, 16666666, 1, "60 Hz display, 60 fps"},   {59.94, 16666666, 1, "59.94 Hz display, 60 fps"},
        {120.0, 33333333, 4, "120 Hz display, 30 fps"}, {120.0, 16666666, 2, "120 Hz display, 60 fps"},
    };
    const double works[][2] = {{4.0, 1.5}, {9.0, 3.0}};
    for (const auto &c : cases) {
        for (const auto &wk : works) {
            std::printf("%s, work %.0f +- %.1f ms (%d refreshes per picture expected):\n", c.name, wk[0], wk[1], c.expect);
            if (wk[0] + 3 * wk[1] > 1000.0 / c.hz * c.expect) std::printf("  (work can exceed a frame)\n");
            report("old timer loop", simulate(true, c.hz, c.period, wk[0], wk[1], 7, 20000), c.expect);
            report("vsync pacer", simulate(false, c.hz, c.period, wk[0], wk[1], 7, 20000), c.expect);
        }
    }
    if (g_failures != 0) {
        std::fprintf(stderr, "%d check(s) failed\n", g_failures);
        return 1;
    }
    std::printf("frame_pacer_test: ok\n");
    return 0;
}
