#include "frame_pacer.h"

#include <atomic>
#include <cmath>
#include <cstdlib>

#ifdef __APPLE__
#include <CoreGraphics/CoreGraphics.h>
#include <CoreVideo/CoreVideo.h>
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <mach/thread_policy.h>
#include <pthread.h>
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dwmapi.h>
#include <timeapi.h>
#endif

namespace {

std::int64_t floor_div(std::int64_t a, std::int64_t b) {
    std::int64_t q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) --q;
    return q;
}

}  // namespace

FramePacerStep frame_pacer_next(std::int64_t prev_target_ns, std::int64_t game_period_ns, std::int64_t now_ns,
                                const FramePacerVsync &vsync) {
    FramePacerStep step{0, game_period_ns, 0, false};
    const bool have_vsync = vsync.valid && vsync.period_ns > 0;
    if (have_vsync) {
        const std::int64_t n = std::llround(static_cast<double>(game_period_ns) / vsync.period_ns);
        if (n >= 1 && std::llabs(n * vsync.period_ns - game_period_ns) * 100 <= game_period_ns) {
            step.period_ns = n * vsync.period_ns;
            step.refreshes = static_cast<int>(n);
        }
    }
    std::int64_t target = prev_target_ns + step.period_ns;
    // Late by half a frame or more: start again from now (the game's dt covers the lost time).
    const bool late = now_ns - target >= step.period_ns / 2;
    if (late) {
        target = now_ns;
        step.reanchored = true;
    }
    if (have_vsync) {
        const std::int64_t p = vsync.period_ns;
        const std::int64_t rel = target - vsync.last_ns;
        // Nearest refresh on schedule; the next one after now when restarting.
        const std::int64_t k = late ? floor_div(rel + p - 1, p) : floor_div(rel + p / 2, p);
        target = vsync.last_ns + k * p;
    }
    step.target_ns = target;
    return step;
}

void FramePacerSwap::add_work(std::int64_t work_ns) {
    // Rises at once, falls back slowly (a quarter of the way per second at 60 fps).
    if (work_ns > work_max_ns) {
        work_max_ns = work_ns;
    } else {
        work_max_ns -= (work_max_ns - work_ns) / 256;
    }
}

std::int64_t FramePacerSwap::hold_until(const FramePacerStep &step, std::int64_t refresh_ns) const {
    if (step.refreshes < 2 || refresh_ns <= 0) return 0;
    // Refreshes the work needs (with a 2 ms margin for the GPU and the compositor), at most the frame's own.
    std::int64_t m = (work_max_ns + 2000000 + refresh_ns - 1) / refresh_ns;
    if (m > step.refreshes) m = step.refreshes;
    if (m < 2) return 0;
    // Swap just after the refresh before the one the picture is meant for.
    return step.target_ns + (m - 1) * refresh_ns + 300000;
}

// VALKYRIE_PACING_TEST_HZ=<hz> (headless tests): a synthetic display refreshing at that rate from time 0.
bool synthetic_vsync(std::int64_t now_ns, FramePacerVsync *v) {
    static const double hz = std::getenv("VALKYRIE_PACING_TEST_HZ") ? std::atof(std::getenv("VALKYRIE_PACING_TEST_HZ")) : 0;
    if (hz < 24 || hz > 500) return false;
    v->valid = true;
    v->period_ns = static_cast<std::int64_t>(1e9 / hz);
    v->last_ns = now_ns - now_ns % v->period_ns;
    return true;
}

#ifdef __APPLE__
namespace {

std::atomic<std::int64_t> g_vsync_ns{0};
std::atomic<std::int64_t> g_refresh_ns{0};
CVDisplayLinkRef g_link = nullptr;
CGDirectDisplayID g_link_display = 0;

std::int64_t host_to_ns(std::uint64_t host) {
    static mach_timebase_info_data_t tb = [] {
        mach_timebase_info_data_t t{};
        mach_timebase_info(&t);
        return t;
    }();
    return static_cast<std::int64_t>(static_cast<__uint128_t>(host) * tb.numer / tb.denom);
}

// Runs on CoreVideo's thread once per refresh: inNow is the most recent vsync.
CVReturn on_display_link(CVDisplayLinkRef, const CVTimeStamp *now, const CVTimeStamp *, CVOptionFlags, CVOptionFlags *,
                         void *) {
    if ((now->flags & kCVTimeStampHostTimeValid) != 0) {
        g_vsync_ns.store(host_to_ns(now->hostTime), std::memory_order_relaxed);
    }
    if ((now->flags & kCVTimeStampVideoRefreshPeriodValid) != 0 && now->videoTimeScale > 0 &&
        now->videoRefreshPeriod > 0) {
        g_refresh_ns.store(static_cast<std::int64_t>(static_cast<double>(now->videoRefreshPeriod) * 1e9 /
                                                     now->videoTimeScale),
                           std::memory_order_relaxed);
    }
    return kCVReturnSuccess;
}

}  // namespace

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"  // CVDisplayLink: still the C API for vsync times
void frame_pacer_start_display_link() {
    if (g_link != nullptr) return;
    if (CVDisplayLinkCreateWithActiveCGDisplays(&g_link) != kCVReturnSuccess || g_link == nullptr) {
        g_link = nullptr;
        return;
    }
    CVDisplayLinkSetOutputCallback(g_link, on_display_link, nullptr);
    if (CVDisplayLinkStart(g_link) != kCVReturnSuccess) {
        CVDisplayLinkRelease(g_link);
        g_link = nullptr;
    }
}

void frame_pacer_follow_display(int x, int y) {
    if (g_link == nullptr) return;
    CGDirectDisplayID id = 0;
    uint32_t count = 0;
    if (CGGetDisplaysWithPoint(CGPointMake(x, y), 1, &id, &count) != kCGErrorSuccess || count == 0) return;
    if (id == g_link_display) return;
    if (CVDisplayLinkSetCurrentCGDisplay(g_link, id) == kCVReturnSuccess) {
        g_link_display = id;
        g_vsync_ns.store(0, std::memory_order_relaxed);  // wait for this display's own timestamps
    }
}
#pragma clang diagnostic pop

bool frame_pacer_set_realtime(std::int64_t period_ns) {
    static mach_timebase_info_data_t tb = [] {
        mach_timebase_info_data_t t{};
        mach_timebase_info(&t);
        return t;
    }();
    const auto abs = [](std::int64_t ns) {
        return static_cast<uint32_t>(static_cast<__uint128_t>(ns) * tb.denom / tb.numer);
    };
    if (period_ns <= 0) {  // back to an ordinary thread
        thread_standard_policy_data_t standard{};
        return thread_policy_set(pthread_mach_thread_np(pthread_self()), THREAD_STANDARD_POLICY,
                                 reinterpret_cast<thread_policy_t>(&standard), THREAD_STANDARD_POLICY_COUNT) == KERN_SUCCESS;
    }
    // Up to half the period of computing per period, finished within the period; preemptible. Long frames (loads)
    // just lose the policy's priority for a while, as the kernel demotes threads that overrun it.
    thread_time_constraint_policy_data_t policy{abs(period_ns), abs(period_ns / 2), abs(period_ns), 1};
    return thread_policy_set(pthread_mach_thread_np(pthread_self()), THREAD_TIME_CONSTRAINT_POLICY,
                             reinterpret_cast<thread_policy_t>(&policy), THREAD_TIME_CONSTRAINT_POLICY_COUNT) == KERN_SUCCESS;
}

FramePacerVsync frame_pacer_vsync(std::int64_t now_ns) {
    FramePacerVsync v;
    if (synthetic_vsync(now_ns, &v)) return v;
    v.last_ns = g_vsync_ns.load(std::memory_order_relaxed);
    v.period_ns = g_refresh_ns.load(std::memory_order_relaxed);
    // Plausible refresh (24..500 Hz) and a timestamp from the last quarter second (the link pauses when the window is
    // hidden or the display sleeps; the plain timer takes over then).
    v.valid = v.last_ns != 0 && v.period_ns >= 2000000 && v.period_ns <= 42000000 && now_ns - v.last_ns < 250000000;
    return v;
}
#elif defined(_WIN32)
void frame_pacer_start_display_link() {}
void frame_pacer_follow_display(int, int) {}

bool frame_pacer_set_realtime(std::int64_t period_ns) {
    if (period_ns <= 0) return SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL) != 0;
    // Sleeps end on 1 ms steps instead of 15.6 ms, and the loop runs ahead of ordinary threads.
    static const bool timer = timeBeginPeriod(1) == TIMERR_NOERROR;
    return SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST) != 0 && timer;
}

FramePacerVsync frame_pacer_vsync(std::int64_t now_ns) {
    FramePacerVsync v;
    if (synthetic_vsync(now_ns, &v)) return v;
    // The compositor's last vertical blank and refresh period, in performance counter ticks (steady_clock's source).
    DWM_TIMING_INFO info{};
    info.cbSize = sizeof info;
    LARGE_INTEGER freq, now;
    if (FAILED(DwmGetCompositionTimingInfo(nullptr, &info)) || !QueryPerformanceFrequency(&freq) ||
        !QueryPerformanceCounter(&now)) {
        return v;
    }
    const double ns = 1e9 / static_cast<double>(freq.QuadPart);
    v.period_ns = static_cast<std::int64_t>(static_cast<double>(info.qpcRefreshPeriod) * ns);
    const std::int64_t age = now.QuadPart - static_cast<std::int64_t>(info.qpcVBlank);
    v.last_ns = now_ns - static_cast<std::int64_t>(static_cast<double>(age) * ns);
    v.valid = v.period_ns >= 2000000 && v.period_ns <= 42000000 && std::llabs(now_ns - v.last_ns) < 250000000;
    return v;
}
#else
void frame_pacer_start_display_link() {}
void frame_pacer_follow_display(int, int) {}
bool frame_pacer_set_realtime(std::int64_t) { return false; }
FramePacerVsync frame_pacer_vsync(std::int64_t now_ns) {
    FramePacerVsync v;
    synthetic_vsync(now_ns, &v);
    return v;
}
#endif
