// Achievement notices: "Achievement unlocked: ..." in the bottom-centre "Auto saving" bar (hidden in this port as the
// game's autosave mark).
//
// A notice is our own copy of the field's autosave mark (FieldScene::init, ELF 0x31c078, FieldScene +0x20): SSAE
// "vpad_autosave" from SSBP 6 (vpad.ssbp; parts vpad_autosave_bg / _icon / _txt), its animation added and selected
// (ChangeAnime(0, false)), at (640, 360), here on the game layer's node so it lives across scenes. Its text art and
// save icon are hidden and our text drawn on the bar (StInfoSSAE::AddFont / SetString, through
// valkyrie_label_button_ex). Shown as the field shows the mark (SetDisp(true), Play(true)) for kShowFrames, then
// hidden; notices that come together are shown one after another.
//
// options.achievement_notice in vp-settings.ini (Options > Display & Voices > Achievement Notices) switches them off.
// VALKYRIE_TEST_NOTICE=<frame>:<text> (tests) shows one at that frame of the settings hook.
//
// The fast-forward level (valkyrie_speed_notice) takes the bottom bar at once for kSpeedShown of real time (game frames
// pass faster then); a notice it interrupts shows again afterwards. Not affected by options.achievement_notice.
//
// Banners (valkyrie_banner, e.g. "Instant Victory!" for the Instant Victory button): a second pair of the same marks,
// raised to the top of the screen by kBannerLift, shown at once for kBannerFrames (a new banner replaces the one shown).
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/src/vp_settings.h"

int valkyrie_label_button_ex(void *btn, const char *anchor, const char *hide, const char *text, int size, unsigned colour,
                             bool edge, unsigned shadow, int align, int dx, int dy, bool drop_shadow);
void valkyrie_hide_part(void *btn, const char *part);
float valkyrie_layout_width();  // src/game_main.cpp: 1280, or wider for a wider aspect ratio
extern "C" void CSprSSBP_StInfoSSAE_SetString(long, const char *, ...);

namespace {

constexpr unsigned long kSetDisp = 0x2e7670UL;      // StInfoSSAE::SetDisp(bool)
constexpr unsigned long kSetScale = 0x2e7658UL;     // StInfoSSAE::SetScale(float, float)
constexpr unsigned long kChangeAnime = 0x2e5dacUL;  // StInfoSSAE::ChangeAnime(int, bool)
constexpr unsigned long kCssbpManagerCtor = 0x2e3b88UL;
constexpr unsigned long kGetSsbp = 0x2e3ee0UL;
constexpr unsigned long kCreateSsae = 0x2e5280UL;
constexpr unsigned long kAddAnime = 0x2e5940UL;
constexpr unsigned long kSetPrio = 0x2e7644UL;
constexpr unsigned long kSetPos = 0x2e5d8cUL;
constexpr unsigned long kSetFrame = 0x2e7630UL;     // StInfoSSAE::SetFrame(int)
constexpr unsigned long kAdjustFrame = 0x2e4864UL;  // StInfoSSAE::adjustFrame()
constexpr unsigned long kPlay = 0x2e74d0UL;         // StInfoSSAE::Play(bool)

// The bar's own text art and save icon (hidden: our text takes their place) and the part our text is anchored to.
const char *const kTextArt = "vpad_autosave_txt";
const char *const kIcon = "vpad_autosave_icon";
const char *const kBackground = "vpad_autosave_bg";
const char *const kAnchor = "part_1";
constexpr int kFontSize = 24;
constexpr unsigned kColour = 0xffffffffu;
constexpr int kShowFrames = 180;  // how long a notice shows (game frames)
// The bar is sized for "Auto saving": it is stretched across to fit the text (about kCharWidth design pixels a
// character at kFontSize) with the text squeezed back by the same factor, so only the bar widens.
constexpr float kCharWidth = 11.5f, kBarWidth = 300.0f;
constexpr float kBannerLift = 560.0f;  // design pixels up from the notice's place (the bottom centre) to the top
constexpr int kBannerFrames = 120;
constexpr int kBannerFontSize = 30;

template <typename T>
T *got(unsigned long vaddr) {
    return *reinterpret_cast<T **>(&LIFT_DATA_AT(vaddr));
}

const bool g_trace = std::getenv("VALKYRIE_TRACE_NOTICE") != nullptr;
std::deque<std::string> g_queue;
std::string g_notice_text;  // the notice on the bar now
int g_speed_level = -1;     // a fast-forward level still to be shown (0: take the message away), -1: nothing new
bool g_speed_shown = false;
std::chrono::steady_clock::time_point g_speed_until;
constexpr std::chrono::milliseconds kSpeedShown{2000};

// One place a text is shown: the bar and the label over it.
struct Mark {
    float lift;     // design pixels above the notice's place
    int font_size;
    int prio;
    void *bar = nullptr;    // the bar: its background only, stretched to fit the text
    void *label = nullptr;  // a second copy, unstretched, every part hidden: carries our text
    int text = -1;          // our text slot on label
    int wait = 0;           // frames until the text shown is hidden (and, for notices, the next may play)
};
Mark g_notice{0.0f, kFontSize, 0x278a};
Mark g_banner{kBannerLift, kBannerFontSize, 0x278c};

void dump_parts(const void *ssae) {
    const auto *b = static_cast<const unsigned char *>(ssae);
    int n = 0;
    std::memcpy(&n, b + 0x4c8, 4);
    std::fprintf(stderr, "notice: bar parts:");
    for (int k = 0; k < n && k < 64; ++k) {
        const char *name = nullptr;
        std::memcpy(&name, b + 0x4d0 + 8 * k, sizeof name);
        std::fprintf(stderr, " %s", name != nullptr ? name : "-");
    }
    std::fprintf(stderr, "\n");
}

// A copy of the autosave mark on the game layer's node (the game layer exists from the first scene on), hidden.
void *make_mark(int prio, float lift) {
    unsigned char *game_layer = got<unsigned char>(0xac4868);  // s_game_layer
    if (game_layer == nullptr) return nullptr;
    void *parent = *reinterpret_cast<void **>(game_layer + 0x18);
    if (parent == nullptr) return nullptr;
    void **manager_slot = got<void *>(0xac35b8);  // CSSBPManager::s_pInstance
    if (*manager_slot == nullptr) {
        void *m = lift_new(0x2e0);
        lift_fcall(kCssbpManagerCtor, m);
        *manager_slot = m;
    }
    void *ssbp = reinterpret_cast<void *>(lift_fcall(kGetSsbp, *manager_slot, 6));
    void *anim = reinterpret_cast<void *>(
        lift_fcall(kCreateSsae, ssbp, reinterpret_cast<const char *>(&LIFT_DATA_AT(0x8ca9eb)), 0, parent));
    if (anim == nullptr) return nullptr;
    lift_fcall(kAddAnime, anim, reinterpret_cast<const char *>(&LIFT_DATA_AT(0x8ca90d)), 0);
    lift_fcall(kChangeAnime, anim, 0, 0);
    lift_fcall(kSetPrio, anim, prio);
    using SetPos = void (*)(void *, float, float);
    // Centred on the screen at any aspect ratio (the layout is 1280 wide at 16:9, wider beyond); y down: a lift raises it.
    reinterpret_cast<SetPos>(lift_resolve(kSetPos))(anim, valkyrie_layout_width() * 0.5f, 360.0f - lift);
    lift_fcall(kSetDisp, anim, 0);
    if (g_trace) dump_parts(anim);
    return anim;
}

bool marks(Mark &m) {
    if (m.bar == nullptr) m.bar = make_mark(m.prio, m.lift);
    if (m.label == nullptr && m.bar != nullptr) m.label = make_mark(m.prio + 1, m.lift);
    return m.bar != nullptr && m.label != nullptr;
}

void start(void *m) {
    lift_fcall(kSetDisp, m, 1);
    lift_fcall(kSetFrame, m, 0);
    lift_fcall(kAdjustFrame, m);
    lift_fcall(kPlay, m, 1);
}

bool play(Mark &m, const std::string &text) {
    if (!marks(m)) return false;
    if (m.text < 0) {
        m.text = valkyrie_label_button_ex(m.label, kAnchor, nullptr, text.c_str(), m.font_size, kColour, false,
                                          0xff000000u, 1, 0, 0, false);
    } else {
        CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(m.label),
                                      reinterpret_cast<const char *>(static_cast<long>(m.text)), "%s", text.c_str());
    }
    for (const char *part : {kTextArt, kIcon}) valkyrie_hide_part(m.bar, part);
    for (const char *part : {kTextArt, kIcon, kBackground}) valkyrie_hide_part(m.label, part);
    const float chars = static_cast<float>(text.size()) * static_cast<float>(m.font_size) / kFontSize;
    float sx = chars * kCharWidth / kBarWidth + 0.3f;
    if (sx < 1.0f) sx = 1.0f;
    using SetScale = void (*)(void *, float, float);
    reinterpret_cast<SetScale>(lift_resolve(kSetScale))(m.bar, sx, 1.0f);
    start(m.bar);
    start(m.label);
    std::fprintf(stderr, "notice: %s\n", text.c_str());
    return true;
}

void hide(Mark &m) {
    if (m.bar != nullptr) lift_fcall(kSetDisp, m.bar, 0);
    if (m.label != nullptr) lift_fcall(kSetDisp, m.label, 0);
}

bool enabled() {
    bool on = true;
    vp_settings_bool("options.achievement_notice", &on);
    return on;
}

void test_notice() {
    static const char *spec = std::getenv("VALKYRIE_TEST_NOTICE");
    if (spec == nullptr) return;
    static long frame = 0;
    ++frame;
    const char *colon = std::strchr(spec, ':');
    if (colon != nullptr && std::atol(spec) == frame) g_queue.emplace_back(colon + 1);
}

}  // namespace

// From lib_game_center_port.cpp on a new unlock.
void valkyrie_achievement_notice(const std::string &text) {
    if (!enabled()) return;
    g_queue.push_back(text);
}

// A banner at the top of the screen, shown at once (lift/vp_settings_game_port.cpp: the Instant Victory button).
void valkyrie_banner(const std::string &text) {
    if (play(g_banner, text)) g_banner.wait = kBannerFrames;
}

// Fast-forward level 1-3, or 0 for off (src/game_main.cpp); shown from the next game frame.
void valkyrie_speed_notice(int level) { g_speed_level = level; }

namespace {

void speed_frame() {
    if (g_speed_level >= 0) {
        const int level = g_speed_level;
        g_speed_level = -1;
        if (!g_speed_shown && g_notice.wait > 0 && level > 0) {
            g_queue.push_front(g_notice_text);  // shown again when the bar is free
            g_notice.wait = 0;
        }
        if (level > 0) {
            g_speed_shown = play(g_notice, "Fast-forward x" + std::to_string(level));
            g_speed_until = std::chrono::steady_clock::now() + kSpeedShown;
        } else if (g_speed_shown) {
            g_speed_until = std::chrono::steady_clock::now();
        }
    }
    if (g_speed_shown && std::chrono::steady_clock::now() >= g_speed_until) {
        g_speed_shown = false;
        hide(g_notice);
    }
}

}  // namespace

// Once per game frame (lift/vp_settings_game_port.cpp).
void valkyrie_achievement_notice_frame() {
    test_notice();
    if (g_banner.wait > 0 && --g_banner.wait == 0) hide(g_banner);
    if (g_notice.wait > 0 && --g_notice.wait == 0) hide(g_notice);
    speed_frame();
    if (g_speed_shown || g_notice.wait > 0 || g_queue.empty()) return;
    g_notice_text = g_queue.front();
    g_queue.pop_front();
    play(g_notice, g_notice_text);
    g_notice.wait = kShowFrames;
}
