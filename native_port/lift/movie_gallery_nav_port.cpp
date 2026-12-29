// Movie Gallery (CMenuLibMovie):
//  - keyboard/controller support: lift/pad_nav_port.cpp asks movie_gallery_nav_is_tile whether a focused button is a
//    movie tile, which it then selects on focus;
//  - the PlayStation opening and ending the launcher's Video page extracted (custom-videos/ps1) as two more tiles in a
//    fourth row, the gallery then scrolling like the game's other long menus (ScrollModule).
//
// The constructor (ELF 0x32fd40, generated/0x42fd40.c) and Action (ELF 0x3302e4, generated/0x4302e4.c) are compiled here
// under their own names and wrapped, so the screen is known while it exists; lift/movie_gallery_nav_dtor_port.cpp does
// the same for the destructor (ELF 0x330190).
// CMenuLibMovie fields used: +0x60 sprite group, +0x80 + 8*i StInfoSSAE* movie tile i (12), +0xe0 title bar, +0xf0
// std::vector<StInfoSSAE*> the tiles as Action checks them, +0x110 the play cursor, +0x118 the selected tile (-1 none),
// +0x128 a movie is open.
// StInfoSSAE fields used: +0x5 / +0x6 touch / active, +0x3c position (float x, y; y up).
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/image_lib_stubs.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "native_port/movie/movie_decoder.h"

std::string valkyrie_ps1_video(const char *which);  // lift/xp_movie_port.cpp

namespace {
constexpr int kTiles = 12;
constexpr unsigned long kAutoBind = 0x2e56bcUL;  // CSprSSBP::AutoBindAnimationFromTbl(tbl, out, n, ScrollModule*, opt)
constexpr std::size_t kEntrySize = 0x128;        // StSSAETbl
constexpr int kFirstTileEntry = 3, kTableEntries = 17;

struct Extra {
    const char *which, *title;
    int slot;  // the game's tile (and movie) it stands for: opening 0, ending 11
    long still;                     // the video frame shown on the tile
    unsigned char *tile = nullptr;
    void *picture = nullptr;        // cocos2d::Sprite over the tile
};

unsigned char *g_movie = nullptr;  // the live CMenuLibMovie, or null
bool g_default_pending = false;    // the first tile waits to be focused (and so selected) by default
unsigned char *g_scroll = nullptr;  // ScrollModule*, only with PlayStation tiles
std::vector<Extra> g_extras;
int g_selected_extra = -1;          // index into g_extras of the selected tile, or -1
bool g_building = false;            // inside the constructor

unsigned char *tile(int i) {
    unsigned char *p;
    std::memcpy(&p, g_movie + 0x80 + 8 * i, sizeof p);
    return p;
}

template <typename T>
T rd(const unsigned char *p, std::size_t off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

bool trace() {
    static const bool on = std::getenv("VALKYRIE_SCROLL_TRACE") != nullptr;
    return on;
}

void create_scroll() {
    g_scroll = static_cast<unsigned char *>(lift_new(0x108));
    // Centre (screen, y down), priority, size: the panel the four columns of tiles sit in.
    lift_call_args<long>(0x3b3d40UL, g_scroll, 10100L, 0L, 640.0f, 431.0f, 1060.0f, 432.0f);
}

// The constructor's tile binding: with PlayStation videos there, the twelve tiles go into the scrolling list.
// The binder fills out[0..count): for each slot it takes the table's entry with that number (the entry's first byte),
// searching to the first entry without a name (+0x8), and nulls the slots it does not find.
void bind_entries(unsigned long mgr, const unsigned char *table, void **out, int count, void *scroll, unsigned long opt) {
    lift_call_args<long>(kAutoBind, mgr, table, out, static_cast<long>(count), scroll, opt);
}
void gallery_bind(uint64_t mgr, uint64_t table, uint64_t out, uint64_t count, uint64_t scroll, uint64_t opt) {
    const auto *entries = reinterpret_cast<const unsigned char *>(table);
    void **const slots = reinterpret_cast<void **>(out);
    if (g_scroll == nullptr || count != kTableEntries) {
        bind_entries(mgr, entries, slots, static_cast<int>(count), reinterpret_cast<void *>(scroll), opt);
        return;
    }
    // Two tables of the screen's entries, each ending in an empty one: the tiles (into the list) and everything else.
    static unsigned char tiles[kTiles + 1][kEntrySize], rest[kTableEntries - kTiles + 1][kEntrySize];
    std::memset(tiles, 0, sizeof tiles);
    std::memset(rest, 0, sizeof rest);
    auto is_tile = [](int i) { return i >= kFirstTileEntry && i < kFirstTileEntry + kTiles; };
    for (int i = 0, t = 0, r = 0; i < kTableEntries; ++i)
        std::memcpy(is_tile(i) ? tiles[t++] : rest[r++], entries + i * kEntrySize, kEntrySize);
    void *in_list[kTableEntries], *outside[kTableEntries];
    bind_entries(mgr, rest[0], outside, kTableEntries, nullptr, opt);
    bind_entries(mgr, tiles[0], in_list, kTableEntries, g_scroll, opt);
    for (int i = 0; i < kTableEntries; ++i) slots[i] = is_tile(i) ? in_list[i] : outside[i];
    // The extra tiles: copies of the first tiles' entries (their frames and touch areas), pictures of their own on top.
    static unsigned char copies[2][2][kEntrySize];
    for (std::size_t i = 0; i < g_extras.size(); ++i) {
        std::memset(copies[i], 0, sizeof copies[i]);
        std::memcpy(copies[i][0], entries + (kFirstTileEntry + i) * kEntrySize, kEntrySize);
        copies[i][0][0] = 0;  // slot 0 of the one-sprite array
        void *made = nullptr;
        bind_entries(mgr, copies[i][0], &made, 1, g_scroll, opt);
        g_extras[i].tile = static_cast<unsigned char *>(made);
    }
}
}  // namespace

namespace movie_gallery_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace movie_gallery_generated

// In the generated constructor only, the tile binding call goes through gallery_bind.
template <class R, typename... A>
static inline R movie_gallery_call(unsigned long target, A... args) {
    if constexpr (sizeof...(A) >= 6) {
        if (target == kAutoBind && g_building) {
            [](auto x0, auto x1, auto x2, auto x3, auto x4, auto x5, auto...) {
                gallery_bind(static_cast<uint64_t>(x0), static_cast<uint64_t>(x1), static_cast<uint64_t>(x2),
                             static_cast<uint64_t>(x3), static_cast<uint64_t>(x4), static_cast<uint64_t>(x5));
            }(args...);
            return R();
        }
    }
    return lift_call_args<R>(target, args...);
}

#define lift_call_args movie_gallery_call
#define lift_fn_register movie_gallery_generated::no_register
#include "native_port/lift/generated/0x42fd40.c"
#undef lift_fn_register
#undef lift_call_args

// lift/movie_gallery_nav_action_port.cpp
lift_x01 movie_gallery_action_generated(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
                                        double, double, double, double, double, double, double, double);

namespace {

float pos_x(const unsigned char *ssae) { return rd<float>(ssae, 0x3c); }
float pos_y(const unsigned char *ssae) { return rd<float>(ssae, 0x40); }
void set_pos(unsigned char *ssae, float x, float y) { lift_call_args<long>(0x2e5d8cUL, ssae, x, y); }
void set_disp(unsigned char *ssae, bool on) { lift_fcall(0x2e7670UL, ssae, static_cast<long>(on)); }
bool released(unsigned char *ssae) { return (lift_fcall(0x2e8094UL, ssae) & 1) != 0; }
void set_touch(unsigned char *ssae, bool on) {
    ssae[0x5] = on ? 1 : 0;
    if (on) ssae[0x6] = 1;
}

unsigned char **buttons() { return rd<unsigned char **>(g_movie, 0xf0); }

template <class R, class... A>
R vcall(void *object, std::size_t slot, A... args) {
    const unsigned long vtable = *static_cast<const unsigned long *>(object);
    return reinterpret_cast<R (*)(void *, A...)>(lift_resolve(*reinterpret_cast<const unsigned long *>(vtable + slot)))(
        object, args...);
}

// A sprite of one frame of the video, filling the tile: the middle 16:9 of the 4:3 picture the 428x240 video holds.
void *make_picture(const std::string &path, long frame) {
    valkyrie::movie::MovieDecoder decoder;
    if (!decoder.open_file(path)) return nullptr;
    decoder.advance_to(frame);
    const std::uint8_t *rgba = decoder.rgba();
    const int w = 320, h = 180;
    if (rgba == nullptr || decoder.width() < w || decoder.height() < h) return nullptr;
    std::vector<std::uint8_t> crop(static_cast<std::size_t>(w) * h * 4);
    const int left = (decoder.width() - w) / 2, top = (decoder.height() - h) / 2;
    for (int y = 0; y < h; ++y)
        std::memcpy(&crop[static_cast<std::size_t>(y) * w * 4],
                    rgba + (static_cast<std::size_t>(top + y) * decoder.width() + left) * 4, static_cast<std::size_t>(w) * 4);
    void *texture = lift_new(0x70);
    lift_call_args<long>(0x7821b8UL, texture);  // Texture2D::Texture2D
    const float content[2] = {float(w), float(h)};
    void *sprite = nullptr;
    if (lift_call_args<long>(0x782450UL, texture, static_cast<const void *>(crop.data()), static_cast<long>(crop.size()),
                             2L /* RGBA8888 */, static_cast<long>(w), static_cast<long>(h),
                             static_cast<const void *>(content)) != 0)
        sprite = reinterpret_cast<void *>(lift_call_args<long>(0x714528UL, texture));  // Sprite::createWithTexture
    lift_call_args<long>(0x74f474UL, texture);  // Ref::release: the sprite holds its own reference
    if (sprite != nullptr) vcall<void>(sprite, 0x90 /* setScale(x, y) */, 254.0f / w, 144.0f / h);
    return sprite;
}

// Each picture lies over its tile, wherever the list has scrolled it. The menu's sprites are placed on the game's
// 720-high canvas whatever the picture's height (y up: 719 - the tile's y, as ScrollModule does).
void move_pictures() {
    for (const Extra &e : g_extras)
        if (e.picture != nullptr)
            vcall<void>(e.picture, 0xb8 /* setPosition */, pos_x(e.tile), 719.0f - pos_y(e.tile));
}

// After the constructor: the extra tiles go a row below the grid (the grid's rows are 144 apart) and the list learns
// every tile's place.
void place_extras() {
    for (std::size_t i = 0; i < g_extras.size(); ++i) {
        unsigned char *t = g_extras[i].tile;
        if (t == nullptr) continue;
        lift_fcall(0x2e5930UL, t, static_cast<long>(rd<int>(g_movie, 0x60)));  // SetGroup
        lift_fcall(0x2e7644UL, t, 10120L);                                     // SetPrio
        lift_fcall(0x2e5dacUL, t, 0L, 0L);                                     // ChangeAnime: unlocked
        set_touch(t, true);
        set_pos(t, pos_x(t), pos_y(t) + 3 * 144.0f);
    }
    // The bar first: adding the buttons sizes its scrubber (and shows it) once they reach past the panel.
    ScrollModule_addScrollBar(reinterpret_cast<ScrollModule *>(g_scroll), 10100, 0.0f);
    for (int i = 0; i < kTiles; ++i) ScrollModule_addButton(g_scroll, tile(i));
    for (Extra &e : g_extras)
        if (e.tile != nullptr) ScrollModule_addButton(g_scroll, e.tile);
    void *clip = reinterpret_cast<void *>(ScrollModule_getClipNode(reinterpret_cast<ScrollModule *>(g_scroll)));
    for (Extra &e : g_extras) {
        if (e.tile == nullptr || clip == nullptr) continue;
        e.picture = make_picture(valkyrie_ps1_video(e.which), e.still);
        if (e.picture != nullptr) vcall<void>(clip, 0x200 /* addChild(node, z) */, e.picture, 10121);
    }
    move_pictures();
    if (trace()) {
        for (int i = 0; i < kTiles; ++i)
            std::fprintf(stderr, "gallery: tile %d at %.0f, %.0f\n", i, pos_x(tile(i)), pos_y(tile(i)));
        for (const Extra &e : g_extras)
            if (e.tile != nullptr) std::fprintf(stderr, "gallery: %s at %.0f, %.0f\n", e.which, pos_x(e.tile), pos_y(e.tile));
        std::fprintf(stderr, "gallery: scroll max %.0f\n", rd<float>(g_scroll, 0xe0));
    }
}

lift_x01 movie_gallery_ctor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                            uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                            double d7) {
    g_extras.clear();
    g_selected_extra = -1;
    g_scroll = nullptr;
    if (!valkyrie_ps1_video("opening").empty()) g_extras.push_back({"opening", "PS1 Opening", 0, 90});
    if (!valkyrie_ps1_video("final").empty()) g_extras.push_back({"final", "PS1 Ending", 11, 225});
    if (!g_extras.empty()) create_scroll();
    g_building = true;
    const lift_x01 r = asm_32fd40(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    g_building = false;
    g_movie = reinterpret_cast<unsigned char *>(a0);
    g_default_pending = true;
    if (g_scroll != nullptr) place_extras();
    return r;
}

lift_x01 movie_gallery_action(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                              uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                              double d7) {
    auto original = [&] { return movie_gallery_action_generated(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); };
    if (g_scroll == nullptr || reinterpret_cast<unsigned char *>(a0) != g_movie) return original();
    const bool playing = g_movie[0x128] != 0;
    int pressed_extra = -1, pressed_tile = -1;
    if (!playing) {
        lift_fcall(0x3b5280UL, g_scroll);  // ScrollModule::update (wrapped: mouse wheel, stick)
        for (std::size_t i = 0; i < g_extras.size(); ++i)
            if (g_extras[i].tile != nullptr && released(g_extras[i].tile)) pressed_extra = static_cast<int>(i);
        for (int i = 0; i < kTiles; ++i)
            if (released(tile(i))) pressed_tile = i;
    }
    // The game picks tiles from its own list: a PlayStation tile stands in the place of the movie it plays.
    unsigned char **list = buttons();
    unsigned char *held = nullptr;
    if (pressed_extra >= 0) {
        held = list[g_extras[pressed_extra].slot];
        list[g_extras[pressed_extra].slot] = g_extras[pressed_extra].tile;
    }
    // Which entry is selected while the game loads its movie (movie_gallery_ps1_selected).
    const int was = g_selected_extra;
    if (pressed_extra >= 0) g_selected_extra = pressed_extra;
    else if (pressed_tile >= 0) g_selected_extra = -1;
    const lift_x01 r = original();
    if (held != nullptr) list[g_extras[pressed_extra].slot] = held;
    if (g_movie == nullptr) return r;
    const int selected = rd<int>(g_movie, 0x118);
    if (pressed_extra >= 0) {
        lift_fcall(0x2e7a24UL, rd<unsigned char *>(g_movie, 0xe0), 5L, g_extras[pressed_extra].title);  // SetString
    }
    if (pressed_extra >= 0 || pressed_tile >= 0 || was != g_selected_extra) {
        // One tile is selected (its touch off, the cursor over it); every other unlocked one takes touches again.
        for (int i = 0; i < kTiles; ++i) {
            const bool mine = g_selected_extra < 0 && i == selected;
            if (mine) set_touch(tile(i), false);
            else if (i != selected || g_selected_extra >= 0) {
                if (tile(i)[0x6] != 0 || i == selected) set_touch(tile(i), true);
            }
        }
        for (std::size_t i = 0; i < g_extras.size(); ++i)
            if (g_extras[i].tile != nullptr) set_touch(g_extras[i].tile, static_cast<int>(i) != g_selected_extra);
    }
    move_pictures();
    // The play cursor follows the selected tile as the list scrolls, and hides outside the panel.
    unsigned char *cursor = rd<unsigned char *>(g_movie, 0x110);
    if (g_movie[0x128] == 0 && selected >= 0 && cursor != nullptr) {
        const unsigned char *on = g_selected_extra >= 0 ? g_extras[g_selected_extra].tile : tile(selected);
        set_pos(cursor, pos_x(on), pos_y(on));
        set_disp(cursor, pos_y(on) > 215.0f && pos_y(on) < 647.0f);  // the panel, 431 +- 216
    }
    return r;
}
}  // namespace

// From the destructor wrapper.
void movie_gallery_nav_gone(const void *menu) {
    if (menu != g_movie) return;
    g_movie = nullptr;
    g_selected_extra = -1;
    if (g_scroll != nullptr) {
        lift_fcall(0x3b40c0UL, g_scroll);  // ScrollModule::~ScrollModule
        lift_delete(g_scroll);
        g_scroll = nullptr;
    }
    g_extras.clear();
}

const char *movie_gallery_ps1_selected() {
    if (g_movie == nullptr) return nullptr;
    return g_selected_extra >= 0 ? g_extras[g_selected_extra].which : "";
}

// The button navigation should focus by default when the gallery opens (its first tile), until taken; else null.
const void *movie_gallery_nav_default() { return g_movie != nullptr && g_default_pending ? tile(0) : nullptr; }
void movie_gallery_nav_default_taken() { g_default_pending = false; }

// True when ssae is one of the movie tiles: focusing one taps it (selects it: play overlay and title), as a first tap
// does; confirm taps it again, which plays it.
bool movie_gallery_nav_is_tile(const void *ssae) {
    if (g_movie == nullptr || ssae == nullptr) return false;
    for (int i = 0; i < kTiles; ++i) {
        if (tile(i) == ssae) return true;
    }
    for (const Extra &e : g_extras) {
        if (e.tile == ssae) return true;
    }
    return false;
}

static lift_fn_register lift_reg_movie_gallery_ctor(0x32fd40UL, reinterpret_cast<void *>(&movie_gallery_ctor));
static lift_fn_register lift_reg_movie_gallery_action(0x3302e4UL, reinterpret_cast<void *>(&movie_gallery_action));
