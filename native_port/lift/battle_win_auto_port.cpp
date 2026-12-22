// The victory screens (CMenuBattleWinMain: "Purify Completion", then the experience tally) go on by themselves: each
// waits for a tap (CMenuManager::IsButtonAny) and gave no cue that it does. The first moves on after 4 seconds, the
// second after 3 (and so the battle ends); a tap or key still moves on at once.
//
// CMenuBattleWinMain::Action (ELF 0x34d1ec) runs the screen by its state (+264); the two prompts are the states in
// which it asks IsButtonAny (ELF 0x3278a0). While Action runs in one of them, the time spent in that state is measured
// on the 60 Hz frame clock (valkyrie_movie_frames: Action itself runs twice per frame) and IsButtonAny answers yes once
// it is up.
// The screen's confirm click (CMenuManager::SoundPlay(2), ELF 0x327878, which Action plays when a prompt moves on) is
// muted, whether the prompt moved on by itself or by a tap.
// VALKYRIE_TRACE_BATTLEWIN=1 logs the states and the questions.
//
// valkyrie_battle_input_ready() gates the Auto-Victory button: the battle field counts as assembled once the battle
// menu's UI is up (CMenuBattleMain +0x68) and its intro flag (+0x204) has cleared, and then 90 more frames have passed
// (the HUD and command icons are still sliding in until then). VALKYRIE_TRACE_BATTLE_INPUT=1 logs the changes.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;
long valkyrie_movie_frames();  // lift/xp_movie_port.cpp: 60 Hz ticks presented

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                  \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double, \
        double, double, double, double, double, double, double

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1 = 0, uint64_t a2 = 0, uint64_t a3 = 0, uint64_t a4 = 0,
                   uint64_t a5 = 0, uint64_t a6 = 0, uint64_t a7 = 0) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "battle win: nothing registered at 0x%lx\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = hook;
}

const bool g_trace = std::getenv("VALKYRIE_TRACE_BATTLEWIN") != nullptr;

void *g_orig_action = nullptr;
void *g_orig_any = nullptr;

bool g_in_action = false;
int g_state = -1;      // CMenuBattleWinMain +264 at the start of this Action
int g_last_state = -1;
long g_since = 0;      // the 60 Hz tick this state began
int g_prompt = 0;      // prompts asked so far on this screen (1: Purify Completion, 2: experience)
int g_prompt_state = -1;
const void *g_screen = nullptr;

constexpr long kTicksPerSecond = 60;
constexpr long kFirstWait = 4 * kTicksPerSecond;
constexpr long kSecondWait = 3 * kTicksPerSecond;

lift_x01 hook_action(LIFT_ARGS) {
    const void *self = reinterpret_cast<const void *>(a0);
    if (self != g_screen) {
        g_screen = self;
        g_prompt = 0;
        g_prompt_state = -1;
        g_last_state = -1;
    }
    std::int32_t st = 0;
    std::memcpy(&st, static_cast<const unsigned char *>(self) + 264, 4);
    if (st != g_last_state) {
        if (g_trace) std::fprintf(stderr, "battle win: state %d (0x%x)\n", st, st);
        g_last_state = st;
        g_since = valkyrie_movie_frames();
    }
    g_state = st;
    g_in_action = true;
    const lift_x01 r = call_orig(g_orig_action, a0, a1, a2, a3, a4, a5, a6, a7);
    g_in_action = false;
    return r;
}

lift_x01 hook_any(LIFT_ARGS) {
    lift_x01 r = call_orig(g_orig_any, a0, a1, a2, a3, a4, a5, a6, a7);
    if (!g_in_action) return r;
    if (g_state != g_prompt_state) {  // a new prompt
        g_prompt_state = g_state;
        ++g_prompt;
        if (g_trace) std::fprintf(stderr, "battle win: prompt %d in state %d\n", g_prompt, g_state);
    }
    const long wait = g_prompt <= 1 ? kFirstWait : kSecondWait;
    const long waited = valkyrie_movie_frames() - g_since;
    if ((r.a & 1) == 0 && waited >= wait) {
        if (g_trace) std::fprintf(stderr, "battle win: prompt %d moves on after %ld ticks\n", g_prompt, waited);
        r.a = 1;
    }
    return r;
}

void *g_orig_sound = nullptr;
lift_x01 hook_sound(LIFT_ARGS) {
    if (g_in_action && static_cast<std::int32_t>(a0) == 2) return lift_x01{0, 0};
    return call_orig(g_orig_sound, a0, a1, a2, a3, a4, a5, a6, a7);
}

int g_tick = 0;
}  // namespace

// The battle field is assembled once its UI is up (CMenuBattleMain +0x68 set, +0x204 cleared) and the party has walked
// in and the TARGET / turn display shows, which takes kSettleTicks more.
constexpr int kSettleTicks = 90;
static int g_ready_since = -1;  // tick the battle UI was first seen up, without a break since

// Every frame (lift/vp_settings_game_port.cpp, valkyrie_cheats_frame).
void valkyrie_battle_input_tick() {
    ++g_tick;
    unsigned char *mgr = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xb23fa0));  // CMenuManager::s_pInstance
    unsigned char *bm = mgr != nullptr && mgr[0x34] != 0 ? *reinterpret_cast<unsigned char **>(mgr + 0x10) : nullptr;
    std::int32_t ui = 0;
    if (bm != nullptr) std::memcpy(&ui, bm + 0x68, 4);
    const bool up = bm != nullptr && ui != 0 && bm[0x204] == 0;
    static const bool trace = std::getenv("VALKYRIE_TRACE_BATTLE_INPUT") != nullptr;
    if (trace && up != (g_ready_since >= 0)) std::fprintf(stderr, "battle input: field %s at tick %d\n", up ? "up" : "down", g_tick);
    if (!up) g_ready_since = -1;
    else if (g_ready_since < 0) g_ready_since = g_tick;
}
// True when the battle field is assembled and takes commands (the Auto-Victory button works from then on).
bool valkyrie_battle_input_ready() { return g_ready_since >= 0 && g_tick - g_ready_since >= kSettleTicks; }

void valkyrie_battle_win_auto_install() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    install(0x34d1ecUL, &g_orig_action, reinterpret_cast<void *>(&hook_action));  // CMenuBattleWinMain::Action
    install(0x3278a0UL, &g_orig_any, reinterpret_cast<void *>(&hook_any));        // CMenuManager::IsButtonAny
    install(0x327878UL, &g_orig_sound, reinterpret_cast<void *>(&hook_sound));    // CMenuManager::SoundPlay
}
