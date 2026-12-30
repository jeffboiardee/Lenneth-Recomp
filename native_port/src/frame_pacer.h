#pragma once

#include <chrono>
#include <cstdint>

// Frame pacing for the windowed loop: when each frame starts.
//
// The loop runs one game update + draw per frame at the director's animation interval (1/30 s, or 1/60 s with the
// 60 fps setting). A plain timer is not locked to the display: its frames land at a drifting phase against the
// display's refresh, so whenever the end of a frame's work sits near a refresh boundary some frames are shown for one
// refresh more and others for one less (stutter). The pacer
//   - rounds the interval to a whole number of display refreshes when it is within 1% of one (1/30 s on a 60 Hz
//     display: 2 refreshes; on 120 Hz: 4), so the frame rate does not drift against the display,
//   - starts each frame just after a refresh (vsync timestamps from CVDisplayLink on macOS), so the work has a whole
//     refresh to finish in before its picture is due,
//   - does not run late frames back to back to catch up: Lib_SceneManager::update already runs extra logic ticks for a
//     long frame (its dt), and both together made the game jump ahead after every hitch.
//   - when the work of a frame can take longer than one refresh (120 Hz displays), holds the swap until just after
//     a fixed refresh within the frame, so every picture is shown the same number of refreshes after its frame began.
//   - runs the loop's thread with a real-time (time-constraint) policy on macOS: with the default policy a 16.7 ms
//     sleep woke 2-4 ms late (timer coalescing; measured 2.2 ms mean, 3.1 ms p95), so frames started at uneven times.
// Without vsync information (headless, other platforms) it is a plain timer with the same catch-up rule.

struct FramePacerVsync {
    bool valid = false;
    std::int64_t last_ns = 0;    // a recent vsync, steady_clock nanoseconds
    std::int64_t period_ns = 0;  // display refresh period
};

struct FramePacerStep {
    std::int64_t target_ns;  // when the next frame should start (steady_clock ns)
    std::int64_t period_ns;  // the frame period used (the interval, or a whole number of refreshes)
    int refreshes;           // refreshes per frame when locked to the display, else 0
    bool reanchored;         // the previous frame ran late and the schedule restarted from now
};

// Pure scheduling step (unit-testable): previous target, the game's period, the current time, vsync information.
FramePacerStep frame_pacer_next(std::int64_t prev_target_ns, std::int64_t game_period_ns, std::int64_t now_ns,
                                const FramePacerVsync &vsync);

// The swap hold: tracks recent work times; hold_until gives when to swap (0 = at once) for a frame that started at
// step.target_ns.
struct FramePacerSwap {
    std::int64_t work_max_ns = 0;
    void add_work(std::int64_t work_ns);
    std::int64_t hold_until(const FramePacerStep &step, std::int64_t refresh_ns) const;
};

// Starts the display link (macOS, windowed only). Safe to call when unsupported: vsync stays invalid.
void frame_pacer_start_display_link();
// Points the display link at the display under the given global point (the window's centre), when it changes.
void frame_pacer_follow_display(int x, int y);
// Latest vsync information from the display link (invalid if there is none or it has stopped updating).
FramePacerVsync frame_pacer_vsync(std::int64_t now_ns);

// Gives the calling thread a real-time policy for frames of period_ns (macOS), or an ordinary one again for 0; false
// if unsupported or refused.
bool frame_pacer_set_realtime(std::int64_t period_ns);

inline std::int64_t frame_pacer_ns(std::chrono::steady_clock::time_point t) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t.time_since_epoch()).count();
}
