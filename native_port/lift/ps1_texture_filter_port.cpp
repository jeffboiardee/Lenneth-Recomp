// PS1 texture filtering follows display.filter.
//
// The emulated PS1 GPU (xpLibgpu) draws at 1440x816 and samples the PS1 texture pages as GL textures. When the draw
// state asks for it and the page is drawn scaled up, XpTexClutMgr_Impl::setTexClut (ELF 0x3e8018) gives the page
// GL_LINEAR; XpTexClutMgr::setGlTexFilter(bool) (0x3e776c) and XpTexClutMgr_Impl::setGlTexFilter() (0x3e7718) do the
// same. This is the Android remaster's smoothing of the field backgrounds: each PS1 texel becomes a soft-edged block,
// before display.filter (which only stretches the finished picture to the window) applies. The GL_LINEAR those three
// functions ask for is turned into GL_NEAREST, so PS1 texels keep hard edges, whatever display.filter is;
// display.ps1_textures = bilinear in vp-settings.ini keeps the original smoothing.
//
// The hooks pass every register through untouched, and leave lift_sp_pass / lift_x8_pass alone, so setTexClut still
// receives its stack arguments. This file must not include ghidra_shim.h (its variadic glTexParameteri prototype).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "native_port/lift/fn_table.h"
#include "native_port/src/vp_settings.h"

extern "C" void glTexParameteri(unsigned int target, unsigned int pname, int param);

namespace {

struct lift_x01 {
    std::uint64_t a, b;
};
using RegFn = lift_x01 (*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                           std::uint64_t, std::uint64_t, double, double, double, double, double, double, double, double);

constexpr unsigned kTexMagFilter = 0x2800, kTexMinFilter = 0x2801;
constexpr int kNearest = 0x2600, kLinear = 0x2601;

void *g_orig_set_tex_clut = nullptr;
void *g_orig_set_filter = nullptr;
void *g_orig_impl_set_filter = nullptr;
void (*g_orig_tex_parameteri)(unsigned, unsigned, int) = nullptr;
int g_depth = 0;         // inside one of the three functions (the GPU runs on the main thread)
bool g_nearest = true;   // display.ps1_textures is not "bilinear"
long g_linear_asked = 0;  // GL_LINEAR requests seen (VALKYRIE_TRACE_TEXFILTER)

#define PASS_ARGS                                                                                                    \
    std::uint64_t a0, std::uint64_t a1, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4, std::uint64_t a5,      \
        std::uint64_t a6, std::uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5,        \
        double d6, double d7
#define PASS_CALL(fn) reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7)

lift_x01 hook_set_tex_clut(PASS_ARGS) {
    ++g_depth;
    const lift_x01 r = PASS_CALL(g_orig_set_tex_clut);
    --g_depth;
    return r;
}

lift_x01 hook_set_filter(PASS_ARGS) {
    ++g_depth;
    const lift_x01 r = PASS_CALL(g_orig_set_filter);
    --g_depth;
    return r;
}

lift_x01 hook_impl_set_filter(PASS_ARGS) {
    ++g_depth;
    const lift_x01 r = PASS_CALL(g_orig_impl_set_filter);
    --g_depth;
    return r;
}

void hook_tex_parameteri(unsigned target, unsigned pname, int param) {
    if (g_depth > 0 && (pname == kTexMinFilter || pname == kTexMagFilter) && param == kLinear) {
        ++g_linear_asked;
        if (g_nearest) param = kNearest;
    }
    g_orig_tex_parameteri(target, pname, param);
}

bool install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end() || it->second == nullptr) {
        std::fprintf(stderr, "ps1 texture filter: nothing registered at 0x%lx\n", vaddr);
        return false;
    }
    *orig = it->second;
    it->second = hook;
    return true;
}

}  // namespace

// Every frame, from valkyrie_settings_frame (lift/vp_settings_game_port.cpp): installs the hooks once, and follows
// display.ps1_textures if the ini changes while the game runs.
void valkyrie_ps1_texture_filter_frame() {
    static bool installed = false;
    if (!installed) {
        installed = true;
        void *orig_gl = nullptr;
        if (install(0x2cca10UL, &orig_gl, reinterpret_cast<void *>(&hook_tex_parameteri))) {  // glTexParameteri
            g_orig_tex_parameteri = reinterpret_cast<void (*)(unsigned, unsigned, int)>(orig_gl);
            install(0x3e8018UL, &g_orig_set_tex_clut, reinterpret_cast<void *>(&hook_set_tex_clut));
            install(0x3e776cUL, &g_orig_set_filter, reinterpret_cast<void *>(&hook_set_filter));
            install(0x3e7718UL, &g_orig_impl_set_filter, reinterpret_cast<void *>(&hook_impl_set_filter));
        }
    }
    // VALKYRIE_TRACE_TEXFILTER=1: every 600 frames, how many GL_LINEAR requests the PS1 texture code made.
    static const bool trace = std::getenv("VALKYRIE_TRACE_TEXFILTER") != nullptr;
    static int frame = 0;
    if (trace && ++frame % 600 == 0)
        std::fprintf(stderr, "ps1 texture filter: frame %d, %ld GL_LINEAR requests (%s)\n", frame, g_linear_asked,
                     g_nearest ? "made nearest" : "kept");
    std::string v;
    g_nearest = !(vp_settings_string("display.ps1_textures", &v) && (v == "bilinear" || v == "linear"));
}
