// Voice Collection (CMenuLibVoice) layout:
//  - each character card's name (text part 0, a left-aligned FLabel) is moved left to line up with the "Completion"
//    caption drawn in the card art below it (35 px to its left as converted);
//  - the card's text (name, "Completion", the number and "%") is nudged right, clear of the ornament at the card's
//    left end: each time ss::Player::setFrame poses a card's parts (lift/ss_player_set_frame_port.cpp calls
//    voice_collection_after_pose), the part nodes holding them (local z 6 "Completion", 7 "%", 10 the name label's
//    part, 11 the number label's part) move right by kTextShift.
//
// The constructor (ELF 0x33bbd4, generated/0x43bbd4.c) is compiled here under its own name and wrapped, and the
// destructor (lift/voice_collection_dtor_port.cpp) forgets the cards.
// CMenuLibVoice fields used: +0x98 / +0xa0 std::vector<CHARA_BUTTON> (16 bytes each, +0 StInfoSSAE* card);
// StInfoSSAE +0x8d8 text part 0's FLabel*.
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

#include <cstdio>
#include <cstdlib>
#include <unordered_set>

namespace voice_collection_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace voice_collection_generated
#define lift_fn_register voice_collection_generated::no_register
#include "native_port/lift/generated/0x43bbd4.c"
#undef lift_fn_register

namespace {
constexpr float kNameShift = -35.0f;
constexpr float kTextShift = 24.0f;

const void *g_voice = nullptr;                   // the live CMenuLibVoice, or null
std::unordered_set<const void *> g_cards;        // its cards (StInfoSSAE*)
std::unordered_set<const void *> g_players;      // their ss::Player nodes

template <class R, class... A>
R vcall(void *obj, std::size_t off, A... a) {
    const unsigned long fn = *reinterpret_cast<unsigned long *>(*reinterpret_cast<unsigned char **>(obj) + off);
    return reinterpret_cast<R (*)(void *, A...)>(lift_resolve(fn))(obj, a...);
}
constexpr std::size_t kVtGetLocalZOrder = 0x30, kVtGetPosition = 0xa8, kVtSetPosition = 0xb8, kVtGetChildren = 0x230;

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

lift_x01 voice_collection_ctor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                               uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                               double d7) {
    const lift_x01 r = asm_33bbd4(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    const auto *menu = reinterpret_cast<const unsigned char *>(a0);
    g_voice = menu;
    g_cards.clear();
    g_players.clear();
    const auto *b = rd<const unsigned char *>(menu, 0x98), *e = rd<const unsigned char *>(menu, 0xa0);
    static const bool trace = std::getenv("VALKYRIE_NAV_TRACE") != nullptr;
    if (trace) std::fprintf(stderr, "voice: %ld cards\n", b != nullptr && e > b ? static_cast<long>((e - b) / 16) : -1L);
    for (; b != nullptr && b < e && e - b <= 16 * 64; b += 16) {
        const auto *card = rd<const unsigned char *>(b, 0);
        if (card == nullptr) continue;
        g_cards.insert(card);
        if (const auto *sprite = rd<const unsigned char *>(card, 0x30)) g_players.insert(rd<const void *>(sprite, 0x48));
        if (auto *name = rd<FLabel *>(card, 0x8d8)) FLabel_addPosition(name, kNameShift, 0.0f);
    }
    return r;
}
}  // namespace

// From the destructor wrapper.
void voice_collection_gone(const void *menu) {
    if (menu != g_voice) return;
    g_voice = nullptr;
    g_cards.clear();
    g_players.clear();
}

// After ss::Player::setFrame posed a player's parts (lift/ss_player_set_frame_port.cpp): nudges a voice card's text
// parts (see the top of the file).
void voice_collection_after_pose(void *player) {
    if (g_voice == nullptr || g_players.count(player) == 0) return;
    auto *children = vcall<void **>(player, kVtGetChildren);  // cocos2d::Vector<Node*>: std::vector begin / end
    void **b = reinterpret_cast<void **>(children[0]), **e = reinterpret_cast<void **>(children[1]);
    for (; b != nullptr && b < e; ++b) {
        void *node = *b;
        const int z = vcall<int>(node, kVtGetLocalZOrder);
        if (z != 6 && z != 7 && z != 10 && z != 11) continue;
        const float *pos = vcall<const float *>(node, kVtGetPosition);
        vcall<void>(node, kVtSetPosition, pos[0] + kTextShift, pos[1]);
    }
}

static lift_fn_register lift_reg_voice_collection_ctor(0x33bbd4UL, reinterpret_cast<void *>(&voice_collection_ctor));
