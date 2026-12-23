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
// display.filter = 2xsai / eagle2x / hq2x also replaces the palette shader the GPU draws PS1 texture pages with (its
// source is swapped in glShaderSource, once at start): the new shader looks up the palette for the texel and its
// neighbours and applies the pixel-art scaler for the quarter of the texel being drawn, so each PS1 texel is drawn as
// a 2x2 block shaped by its neighbours. Pages are 256x256 palette indices (alpha), the palette a 256x1 texture. The
// direct-colour shader (frame-buffer copies, 16-bit pages) is left as it is.
//
// The hooks pass every register through untouched, and leave lift_sp_pass / lift_x8_pass alone, so setTexClut still
// receives its stack arguments. This file must not include ghidra_shim.h (its variadic glTexParameteri prototype).
#include <cstdint>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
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

// VALKYRIE_TRACE_TEXFILTER: each distinct texture upload size / format the PS1 texture code makes.
using TexImageFn = void (*)(unsigned, int, int, int, int, int, unsigned, unsigned, const void *);
using TexSubImageFn = void (*)(unsigned, int, int, int, int, int, unsigned, unsigned, const void *);
TexImageFn g_orig_tex_image = nullptr;
TexSubImageFn g_orig_tex_sub_image = nullptr;
void trace_upload(const char *what, int w, int h, unsigned fmt) {
    static long seen[64];
    static int n = 0;
    const long key = (static_cast<long>(w) << 32) ^ (static_cast<long>(h) << 16) ^ fmt ^ (what[3] == 'S' ? 1L << 62 : 0);
    for (int i = 0; i < n; ++i)
        if (seen[i] == key) return;
    if (n < 64) seen[n++] = key;
    std::fprintf(stderr, "ps1 texture filter: %s %dx%d format 0x%x (depth %d)\n", what, w, h, fmt, g_depth);
}
void hook_tex_image(unsigned target, int level, int ifmt, int w, int h, int border, unsigned fmt, unsigned type,
                    const void *px) {
    if (g_depth > 0) trace_upload("glTexImage2D", w, h, fmt);
    g_orig_tex_image(target, level, ifmt, w, h, border, fmt, type, px);
}
void hook_tex_sub_image(unsigned target, int level, int x, int y, int w, int h, unsigned fmt, unsigned type,
                        const void *px) {
    if (g_depth > 0) trace_upload("glTexSubImage2D", w, h, fmt);
    g_orig_tex_sub_image(target, level, x, y, w, h, fmt, type, px);
}

// ---- Pixel-art scalers in the palette shader ---------------------------------------------------------------------

enum class Scaler { kNone, kSai2x, kEagle2x, kHq2x };
Scaler g_scaler = Scaler::kNone;

const char kShaderHead[] =
    "#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\n#else\nprecision mediump float;\n#endif\n"
    "varying lowp vec4 vary_col;\nvarying mediump vec2 vary_uv;\n"
    "uniform sampler2D unif_texture1;\nuniform sampler2D unif_texture2;\n"
    "uniform vec4 u_vk_rect;\n"  // the primitive's texels (first x, first y, last x, last y), set per draw
    "const vec2 kPage = vec2(256.0, 256.0);\n"
    // The colour of texel t (integer texel coordinates), kept inside the primitive's own texels so a neighbour never
    // comes from unrelated data beside it in the page: its palette index, then the palette entry.
    "vec4 pal(vec2 t) {\n"
    "  t = clamp(t, u_vk_rect.xy, u_vk_rect.zw);\n"
    "  float a = texture2D(unif_texture1, (t + 0.5) / kPage).a;\n"
    "  return texture2D(unif_texture2, vec2((a * 255.0 + 0.5) / 256.0, 0.0));\n"
    "}\n"
    "bool same(vec4 a, vec4 b) { return all(lessThan(abs(a - b), vec4(1.0 / 512.0))); }\n";

// Eagle: a quarter takes the colour of its corner neighbour when that neighbour and the two beside it agree.
const char kEagleBody[] =
    "void main() {\n"
    "  vec2 p = vary_uv * kPage; vec2 c = floor(p); vec2 d = step(0.5, p - c) * 2.0 - 1.0;\n"
    "  vec4 C = pal(c), H = pal(c + vec2(d.x, 0.0)), V = pal(c + vec2(0.0, d.y)), D = pal(c + d);\n"
    "  vec4 o = (same(H, V) && same(V, D)) ? D : C;\n"
    "  gl_FragColor = o * vary_col;\n"
    "}\n";

// 2xSaI (Kreed): from the 4x4 neighbourhood I E F J / G A B K / H C D L / M N O P, A's 2x2 block is A (top left),
// product (top right), product1 (bottom left) and product2 (bottom right); the quarter being drawn picks one.
const char kSaiBody[] =
    "vec4 i2(vec4 a, vec4 b) { return (a + b) * 0.5; }\n"
    "vec4 i4(vec4 a, vec4 b, vec4 c, vec4 d) { return (a + b + c + d) * 0.25; }\n"
    "float res(vec4 a, vec4 b, vec4 c, vec4 d) {\n"
    "  float x = 0.0, y = 0.0, r = 0.0;\n"
    "  if (same(a, c)) x += 1.0; else if (same(b, c)) y += 1.0;\n"
    "  if (same(a, d)) x += 1.0; else if (same(b, d)) y += 1.0;\n"
    "  if (x <= 1.0) r += 1.0;\n"
    "  if (y <= 1.0) r -= 1.0;\n"
    "  return r;\n"
    "}\n"
    "void main() {\n"
    "  vec2 p = vary_uv * kPage; vec2 c = floor(p); vec2 q = step(0.5, p - c);\n"
    "  if (q.x == 0.0 && q.y == 0.0) { gl_FragColor = pal(c) * vary_col; return; }\n"
    "  vec4 I = pal(c + vec2(-1.0, -1.0)), E = pal(c + vec2(0.0, -1.0)), F = pal(c + vec2(1.0, -1.0)), J = pal(c + vec2(2.0, -1.0));\n"
    "  vec4 G = pal(c + vec2(-1.0, 0.0)), A = pal(c), B = pal(c + vec2(1.0, 0.0)), K = pal(c + vec2(2.0, 0.0));\n"
    "  vec4 H = pal(c + vec2(-1.0, 1.0)), C = pal(c + vec2(0.0, 1.0)), D = pal(c + vec2(1.0, 1.0)), L = pal(c + vec2(2.0, 1.0));\n"
    "  vec4 M = pal(c + vec2(-1.0, 2.0)), N = pal(c + vec2(0.0, 2.0)), O = pal(c + vec2(1.0, 2.0)), P = pal(c + vec2(2.0, 2.0));\n"
    "  vec4 pr, pr1, pr2;\n"
    "  if (same(A, D) && !same(B, C)) {\n"
    "    pr = ((same(A, E) && same(B, L)) || (same(A, C) && same(A, F) && !same(B, E) && same(B, J))) ? A : i2(A, B);\n"
    "    pr1 = ((same(A, G) && same(C, O)) || (same(A, B) && same(A, H) && !same(G, C) && same(C, M))) ? A : i2(A, C);\n"
    "    pr2 = A;\n"
    "  } else if (same(B, C) && !same(A, D)) {\n"
    "    pr = ((same(B, F) && same(A, H)) || (same(B, E) && same(B, D) && !same(A, F) && same(A, I))) ? B : i2(A, B);\n"
    "    pr1 = ((same(C, H) && same(A, F)) || (same(C, G) && same(C, D) && !same(A, H) && same(A, I))) ? C : i2(A, C);\n"
    "    pr2 = B;\n"
    "  } else if (same(A, D) && same(B, C)) {\n"
    "    if (same(A, B)) { pr = A; pr1 = A; pr2 = A; }\n"
    "    else {\n"
    "      pr1 = i2(A, C); pr = i2(A, B);\n"
    "      float r = res(A, B, G, E) + res(B, A, K, F) + res(B, A, H, N) + res(A, B, L, O);\n"
    "      pr2 = r > 0.0 ? A : (r < 0.0 ? B : i4(A, B, C, D));\n"
    "    }\n"
    "  } else {\n"
    "    pr2 = i4(A, B, C, D);\n"
    "    if (same(A, C) && same(A, F) && !same(B, E) && same(B, J)) pr = A;\n"
    "    else if (same(B, E) && same(B, D) && !same(A, F) && same(A, I)) pr = B;\n"
    "    else pr = i2(A, B);\n"
    "    if (same(A, B) && same(A, H) && !same(G, C) && same(C, M)) pr1 = A;\n"
    "    else if (same(C, G) && same(C, D) && !same(A, H) && same(A, I)) pr1 = C;\n"
    "    else pr1 = i2(A, C);\n"
    "  }\n"
    "  vec4 o = (q.y == 0.0) ? pr : ((q.x == 0.0) ? pr1 : pr2);\n"
    "  gl_FragColor = o * vary_col;\n"
    "}\n";

// HQ2x-style: HQ2x's YUV similarity test (thresholds 48 / 7 / 6 of 255) and its blend weights, with the rule set
// reduced to the quarter's three neighbours (side H, side V, corner D): a cut corner (H like V, unlike the centre)
// blends 2:3:3, two different sides 2:1:1, one different side or a different corner 3:1.
const char kHqBody[] =
    "bool far(vec4 a, vec4 b) {\n"
    "  vec3 ka = vec3(0.299, 0.587, 0.114);\n"
    "  float y = dot(a.rgb - b.rgb, ka);\n"
    "  float u = dot(a.rgb - b.rgb, vec3(-0.169, -0.331, 0.5));\n"
    "  float v = dot(a.rgb - b.rgb, vec3(0.5, -0.419, -0.081));\n"
    "  return abs(y) > 48.0 / 255.0 || abs(u) > 7.0 / 255.0 || abs(v) > 6.0 / 255.0 || abs(a.a - b.a) > 0.5;\n"
    "}\n"
    "void main() {\n"
    "  vec2 p = vary_uv * kPage; vec2 c = floor(p); vec2 d = step(0.5, p - c) * 2.0 - 1.0;\n"
    "  vec4 C = pal(c), H = pal(c + vec2(d.x, 0.0)), V = pal(c + vec2(0.0, d.y)), D = pal(c + d);\n"
    "  bool fh = far(C, H), fv = far(C, V);\n"
    "  vec4 o;\n"
    "  if (fh && fv) o = far(H, V) ? (C * 2.0 + H + V) * 0.25 : (C * 2.0 + H * 3.0 + V * 3.0) * 0.125;\n"
    "  else if (fh) o = (C * 3.0 + H) * 0.25;\n"
    "  else if (fv) o = (C * 3.0 + V) * 0.25;\n"
    "  else o = far(C, D) ? (C * 3.0 + D) * 0.25 : C;\n"
    "  gl_FragColor = o * vary_col;\n"
    "}\n";

std::string scaler_shader(Scaler s) {
    std::string src = kShaderHead;
    src += s == Scaler::kEagle2x ? kEagleBody : s == Scaler::kSai2x ? kSaiBody : kHqBody;
    return src;
}

using ShaderSourceFn = void (*)(unsigned, int, const char *const *, const int *);
ShaderSourceFn g_orig_shader_source = nullptr;
unsigned g_our_shader = 0;  // the shader object our source went into

void hook_shader_source(unsigned shader, int count, const char *const *strings, const int *lengths) {
    if (g_scaler != Scaler::kNone && strings != nullptr) {
        std::string src;
        for (int i = 0; i < count; ++i) {
            if (strings[i] == nullptr) continue;
            src += (lengths != nullptr && lengths[i] >= 0) ? std::string(strings[i], lengths[i]) : std::string(strings[i]);
        }
        if (src.find("unif_texture1") != std::string::npos && src.find("unif_texture2") != std::string::npos) {
            static std::string ours;
            ours = scaler_shader(g_scaler);
            const char *one = ours.c_str();
            std::fprintf(stderr, "ps1 texture filter: palette shader replaced (%s)\n",
                         g_scaler == Scaler::kEagle2x ? "Eagle2x" : g_scaler == Scaler::kSai2x ? "2xSaI" : "HQ2x");
            g_orig_shader_source(shader, 1, &one, nullptr);
            g_our_shader = shader;
            return;
        }
    }
    g_orig_shader_source(shader, count, strings, lengths);
}

// The program our shader is linked into, the program in use, and u_vk_rect's location in ours.
extern "C" {
void glUniform4f(int location, float x, float y, float z, float w);
int glGetUniformLocation(unsigned program, const char *name);
}
unsigned g_our_program = 0, g_current_program = 0;
int g_rect_loc = -2;  // -2: not looked up yet
using AttachShaderFn = void (*)(unsigned, unsigned);
using UseProgramFn = void (*)(unsigned);
AttachShaderFn g_orig_attach_shader = nullptr;
UseProgramFn g_orig_use_program = nullptr;
void *g_orig_draw_prim_tex = nullptr;

void hook_attach_shader(unsigned program, unsigned shader) {
    if (shader != 0 && shader == g_our_shader) g_our_program = program;
    g_orig_attach_shader(program, shader);
}

void hook_use_program(unsigned program) {
    g_current_program = program;
    g_orig_use_program(program);
}

// XpTexClutMgr_Impl::drawPrimTex(mode, count) (ELF 0x3e930c) draws one primitive (up to 4 vertices, 20 bytes each at
// this + 0xf4c60: position 2 floats, colour 4 bytes, UV 2 floats at +12). Before it draws with our shader, u_vk_rect
// gets the texels its UVs cover.
lift_x01 hook_draw_prim_tex(PASS_ARGS) {
    if (g_our_program != 0 && g_current_program == g_our_program) {
        if (g_rect_loc == -2) g_rect_loc = glGetUniformLocation(g_our_program, "u_vk_rect");
        const auto *v = reinterpret_cast<const unsigned char *>(a0) + 0xf4c60;
        const int n = static_cast<int>(a2) < 4 ? static_cast<int>(a2) : 4;
        if (g_rect_loc >= 0 && n > 0) {
            float u0 = 1e9f, v0 = 1e9f, u1 = -1e9f, v1 = -1e9f;
            for (int i = 0; i < n; ++i) {
                float uv[2];
                std::memcpy(uv, v + 20 * i + 12, sizeof uv);
                u0 = std::min(u0, uv[0]); u1 = std::max(u1, uv[0]);
                v0 = std::min(v0, uv[1]); v1 = std::max(v1, uv[1]);
            }
            // UVs sit on texel edges: the last texel covered is the one just inside the far edge.
            const float x0 = std::floor(u0 * 256.0f + 0.01f), y0 = std::floor(v0 * 256.0f + 0.01f);
            const float x1 = std::max(x0, std::ceil(u1 * 256.0f - 0.01f) - 1.0f);
            const float y1 = std::max(y0, std::ceil(v1 * 256.0f - 0.01f) - 1.0f);
            glUniform4f(g_rect_loc, x0, y0, x1, y1);
        }
    }
    return PASS_CALL(g_orig_draw_prim_tex);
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

// From src/game_main.cpp before the game starts (the GPU compiles its shaders early), and again from the frame hook.
void valkyrie_ps1_texture_filter_install() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    {
        std::string f;
        if (vp_settings_string("display.filter", &f)) {
            if (f == "2xsai") g_scaler = Scaler::kSai2x;
            else if (f == "eagle2x") g_scaler = Scaler::kEagle2x;
            else if (f == "hq2x") g_scaler = Scaler::kHq2x;
        }
        void *o = nullptr;
        if (g_scaler != Scaler::kNone && install(0x2d7650UL, &o, reinterpret_cast<void *>(&hook_shader_source))) {
            g_orig_shader_source = reinterpret_cast<ShaderSourceFn>(o);  // glShaderSource
            if (install(0x2d3460UL, &o, reinterpret_cast<void *>(&hook_attach_shader)))  // glAttachShader
                g_orig_attach_shader = reinterpret_cast<AttachShaderFn>(o);
            if (install(0x2cbb30UL, &o, reinterpret_cast<void *>(&hook_use_program)))  // glUseProgram
                g_orig_use_program = reinterpret_cast<UseProgramFn>(o);
            install(0x3e930cUL, &g_orig_draw_prim_tex, reinterpret_cast<void *>(&hook_draw_prim_tex));
        }
    }
    {
        void *orig_gl = nullptr;
        if (install(0x2cca10UL, &orig_gl, reinterpret_cast<void *>(&hook_tex_parameteri))) {  // glTexParameteri
            g_orig_tex_parameteri = reinterpret_cast<void (*)(unsigned, unsigned, int)>(orig_gl);
            install(0x3e8018UL, &g_orig_set_tex_clut, reinterpret_cast<void *>(&hook_set_tex_clut));
            install(0x3e776cUL, &g_orig_set_filter, reinterpret_cast<void *>(&hook_set_filter));
            install(0x3e7718UL, &g_orig_impl_set_filter, reinterpret_cast<void *>(&hook_impl_set_filter));
            if (std::getenv("VALKYRIE_TRACE_TEXFILTER") != nullptr) {
                void *o = nullptr;
                if (install(0x2b9fc0UL, &o, reinterpret_cast<void *>(&hook_tex_image)))
                    g_orig_tex_image = reinterpret_cast<TexImageFn>(o);
                if (install(0x2d2820UL, &o, reinterpret_cast<void *>(&hook_tex_sub_image)))
                    g_orig_tex_sub_image = reinterpret_cast<TexSubImageFn>(o);
            }
        }
    }
}

// Every frame, from valkyrie_settings_frame (lift/vp_settings_game_port.cpp): follows display.ps1_textures if the
// ini changes while the game runs.
void valkyrie_ps1_texture_filter_frame() {
    valkyrie_ps1_texture_filter_install();
    // VALKYRIE_TRACE_TEXFILTER=1: every 600 frames, how many GL_LINEAR requests the PS1 texture code made.
    static const bool trace = std::getenv("VALKYRIE_TRACE_TEXFILTER") != nullptr;
    static int frame = 0;
    if (trace && ++frame % 600 == 0)
        std::fprintf(stderr, "ps1 texture filter: frame %d, %ld GL_LINEAR requests (%s)\n", frame, g_linear_asked,
                     g_nearest ? "made nearest" : "kept");
    std::string v;
    g_nearest = !(vp_settings_string("display.ps1_textures", &v) && (v == "bilinear" || v == "linear"));
}
