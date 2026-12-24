// PS1 texture filtering follows display.filter.
//
// The emulated PS1 GPU (xpLibgpu) draws at 1440x816 and samples the PS1 texture pages as GL textures. When the draw
// state asks for it and the page is drawn scaled up, XpTexClutMgr_Impl::setTexClut (ELF 0x3e8018) gives the page
// GL_LINEAR; XpTexClutMgr::setGlTexFilter(bool) (0x3e776c) and XpTexClutMgr_Impl::setGlTexFilter() (0x3e7718) do the
// same. This is the Android remaster's smoothing of the field backgrounds: each PS1 texel becomes a soft-edged block,
// before display.filter (which only stretches the finished picture to the window) applies. The GL_LINEAR those three
// functions ask for is turned into GL_NEAREST, so PS1 texels keep hard edges, except with display.filter = bilinear
// (which smooths both the PS1 textures and the stretch) or display.ps1_textures = bilinear in vp-settings.ini.
//
// display.filter = 2xsai / eagle2x / hq2x shape the PS1 texture pages in the palette shader the GPU draws them with.
// Its source is swapped in glShaderSource once at start for one holding the original shader (mode 0, unchanged) and
// the three scalers, picked per draw by the u_vk_mode uniform, so a change from the menu applies at once. A scaler
// looks up the palette for the texel and its neighbours and shapes the quarter of the texel being drawn, so each PS1
// texel is drawn as a 2x2 block shaped by its neighbours. Pages are 256x256 palette indices (alpha), the palette a 256x1 texture. The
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
#include <unordered_set>

#include "native_port/lift/data_image.h"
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
using TexParameteriFn = void (*)(unsigned, unsigned, int);
TexParameteriFn g_orig_tex_parameteri = nullptr;
int g_depth = 0;         // inside one of the three functions (the GPU runs on the main thread)
bool g_nearest = true;       // the texture being set up keeps hard texels (decided per setTexClut call)
bool g_base_nearest = true;  // the backgrounds' choice: display.filter is not "bilinear" (nor ps1_textures)

// Character Scaling (display.char_filter): characters' own choice, or "same" (the Filtering & Scaling choice). A draw is a
// character's when its palette (setTexClut's CLUT id) was written this frame or the last by the character primitive
// builders (see char_prim below); the backgrounds' tiles each have palettes of their own.
enum class CharFilter { kSame, kNearest, kBilinear, kSai2x, kEagle2x, kHq2x };
CharFilter g_char_filter = CharFilter::kSame;
std::unordered_set<std::uint32_t> g_char_cluts[2];  // this frame's and the last frame's character palettes
int g_char_cur = 0;
bool is_char(std::uint64_t clut) {
    const auto c = static_cast<std::uint32_t>(clut & 0xffff);
    return g_char_cluts[0].count(c) != 0 || g_char_cluts[1].count(c) != 0;
}
CharFilter char_filter_setting() {
    std::string v;
    if (!vp_settings_string("display.char_filter", &v)) return CharFilter::kSame;
    if (v == "nearest") return CharFilter::kNearest;
    if (v == "bilinear" || v == "linear") return CharFilter::kBilinear;
    if (v == "2xsai") return CharFilter::kSai2x;
    if (v == "eagle2x") return CharFilter::kEagle2x;
    if (v == "hq2x") return CharFilter::kHq2x;
    return CharFilter::kSame;
}
bool char_own(std::uint64_t clut) { return g_char_filter != CharFilter::kSame && is_char(clut); }
long g_linear_asked = 0;  // GL_LINEAR requests seen (VALKYRIE_TRACE_TEXFILTER)

#define PASS_ARGS                                                                                                    \
    std::uint64_t a0, std::uint64_t a1, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4, std::uint64_t a5,      \
        std::uint64_t a6, std::uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5,        \
        double d6, double d7
#define PASS_CALL(fn) reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7)

// The texture set up for the next draws (setTexClut's arguments): for telling layers apart (VALKYRIE_TRACE_PRIMS,
// VALKYRIE_TINT_PAGES).
struct TexState {
    std::uint64_t page = 0, mode = 0, flag = 0, clut = 0, tex = 0, a7 = 0;
} g_tex;
lift_x01 hook_set_tex_clut(PASS_ARGS) {
    g_tex = TexState{a2, a3, a4, a5, a6, a7};
    // Characters with a choice of their own keep hard texels: bilinear is blended in the shader (vk_bil).
    g_nearest = char_own(a2) ? true : g_base_nearest;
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
    "uniform float u_vk_mode;\n"  // 0 the original, 1 2xSaI, 2 Eagle2x, 3 HQ2x, 4 bilinear
    "uniform vec4 u_vk_tint;\n"   // debug (VALKYRIE_TINT_PAGES): a colour over the draw, alpha the share
    "const vec2 kPage = vec2(256.0, 256.0);\n"
    // The colour of texel t (integer texel coordinates), kept inside the primitive's own texels so a neighbour never
    // comes from unrelated data beside it in the page: its palette index, then the palette entry.
    "vec4 pal(vec2 t) {\n"
    "  t = clamp(t, u_vk_rect.xy, u_vk_rect.zw);\n"
    "  float a = texture2D(unif_texture1, (t + 0.5) / kPage).a;\n"
    "  return texture2D(unif_texture2, vec2((a * 255.0 + 0.5) / 256.0, 0.0));\n"
    "}\n"
    "bool same(vec4 a, vec4 b) { return all(lessThan(abs(a - b), vec4(1.0 / 512.0))); }\n";

// The game's own palette shader (its main, as in the ELF).
const char kOrigBody[] =
    "void vk_orig() {\n"
    "  lowp vec4 color2 = texture2D(unif_texture1, vary_uv.xy);\n"
    "  mediump float x = (color2[3] * 255.0 + 0.5) / 256.0;\n"
    "  mediump vec2 uv = vec2(x, 0.0);\n"
    "  lowp vec4 color = texture2D(unif_texture2, uv);\n"
    "  gl_FragColor = color * vary_col;\n"
    "}\n";

// Eagle: a quarter takes the colour of its corner neighbour when that neighbour and the two beside it agree.
const char kEagleBody[] =
    "void vk_eagle() {\n"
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
    "void vk_sai() {\n"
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
    "void vk_hq() {\n"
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

// Bilinear after the palette lookup (Character Scaling bilinear): GL_LINEAR on the page would blend palette indices.
// Only opaque texels are blended (a PS1 texel of all zeroes is transparent), and the outline is the nearest texel's,
// so a transparent neighbour neither darkens nor widens the edge.
const char kBilBody[] =
    "float op(vec4 t) { return any(greaterThan(t, vec4(0.0))) ? 1.0 : 0.0; }\n"
    "void vk_bil() {\n"
    "  vec2 p = vary_uv * kPage; vec4 N = pal(floor(p));\n"
    "  if (op(N) == 0.0) { gl_FragColor = N * vary_col; return; }\n"
    "  vec2 q = p - 0.5; vec2 c = floor(q); vec2 f = q - c;\n"
    "  vec4 A = pal(c), B = pal(c + vec2(1.0, 0.0)), C = pal(c + vec2(0.0, 1.0)), D = pal(c + vec2(1.0, 1.0));\n"
    "  float wa = (1.0 - f.x) * (1.0 - f.y) * op(A), wb = f.x * (1.0 - f.y) * op(B);\n"
    "  float wc = (1.0 - f.x) * f.y * op(C), wd = f.x * f.y * op(D), w = wa + wb + wc + wd;\n"
    "  vec4 o = w > 0.0 ? (A * wa + B * wb + C * wc + D * wd) / w : N;\n"
    "  gl_FragColor = vec4(o.rgb, N.a) * vary_col;\n"
    "}\n";

std::string scaler_shader() {
    std::string src = kShaderHead;
    src += kOrigBody;
    src += kSaiBody;
    src += kEagleBody;
    src += kHqBody;
    src += kBilBody;
    src += "void main() {\n"
           "  if (u_vk_mode < 0.5) vk_orig();\n"
           "  else if (u_vk_mode < 1.5) vk_sai();\n"
           "  else if (u_vk_mode < 2.5) vk_eagle();\n"
           "  else if (u_vk_mode < 3.5) vk_hq();\n"
           "  else vk_bil();\n"
           "  gl_FragColor.rgb = mix(gl_FragColor.rgb, u_vk_tint.rgb, u_vk_tint.a);\n"
           "}\n";
    return src;
}
float scaler_mode(Scaler s) {
    return s == Scaler::kSai2x ? 1.0f : s == Scaler::kEagle2x ? 2.0f : s == Scaler::kHq2x ? 3.0f : 0.0f;
}
Scaler scaler_setting() {
    std::string f;
    if (!vp_settings_string("display.filter", &f)) return Scaler::kNone;
    if (f == "2xsai") return Scaler::kSai2x;
    if (f == "eagle2x") return Scaler::kEagle2x;
    if (f == "hq2x") return Scaler::kHq2x;
    return Scaler::kNone;
}

using ShaderSourceFn = void (*)(unsigned, int, const char *const *, const int *);
ShaderSourceFn g_orig_shader_source = nullptr;
unsigned g_our_shader = 0;  // the shader object our source went into

void hook_shader_source(unsigned shader, int count, const char *const *strings, const int *lengths) {
    if (strings != nullptr) {
        std::string src;
        for (int i = 0; i < count; ++i) {
            if (strings[i] == nullptr) continue;
            src += (lengths != nullptr && lengths[i] >= 0) ? std::string(strings[i], lengths[i]) : std::string(strings[i]);
        }
        if (src.find("unif_texture1") != std::string::npos && src.find("unif_texture2") != std::string::npos) {
            static std::string ours;
            ours = scaler_shader();
            const char *one = ours.c_str();
            std::fprintf(stderr, "ps1 texture filter: palette shader replaced (original + 2xSaI / Eagle2x / HQ2x)\n");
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
void glUniform1f(int location, float x);
int glGetUniformLocation(unsigned program, const char *name);
}
unsigned g_our_program = 0, g_current_program = 0;
int g_rect_loc = -2;  // -2: not looked up yet
int g_mode_loc = -2;
float g_mode_set = 0.0f;  // u_vk_mode as last set (0 after link)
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
// VALKYRIE_TRACE_PRIMS=N: every textured draw of the Nth frame (texture state and screen box).
// VALKYRIE_TINT_PAGES=1: each draw tinted by a colour from its texture page and palette.
int g_debug_frame = 0;
void debug_prim(std::uint64_t self, std::uint64_t count) {
    static const long trace_at = std::getenv("VALKYRIE_TRACE_PRIMS") ? std::atol(std::getenv("VALKYRIE_TRACE_PRIMS")) : -1;
    static const bool tint = std::getenv("VALKYRIE_TINT_PAGES") != nullptr;
    if (trace_at == g_debug_frame) {
        const auto *v = reinterpret_cast<const unsigned char *>(self) + 0xf4c60;
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f, u0 = 1e9f, v0 = 1e9f, u1 = -1e9f, v1 = -1e9f;
        const int n = static_cast<int>(count) < 4 ? static_cast<int>(count) : 4;
        for (int i = 0; i < n; ++i) {
            float p[2], uv[2];
            std::memcpy(p, v + 20 * i, sizeof p);
            std::memcpy(uv, v + 20 * i + 12, sizeof uv);
            x0 = std::min(x0, p[0]); x1 = std::max(x1, p[0]); y0 = std::min(y0, p[1]); y1 = std::max(y1, p[1]);
            u0 = std::min(u0, uv[0]); u1 = std::max(u1, uv[0]); v0 = std::min(v0, uv[1]); v1 = std::max(v1, uv[1]);
        }
        std::fprintf(stderr, "prim: page %llx mode %llx flag %llx clut %llx tex %llx a7 %llx | xy %.3f,%.3f %.3f,%.3f uv %.0f,%.0f-%.0f,%.0f\n",
                     (unsigned long long)g_tex.page, (unsigned long long)g_tex.mode, (unsigned long long)g_tex.flag,
                     (unsigned long long)g_tex.clut, (unsigned long long)g_tex.tex, (unsigned long long)g_tex.a7, x0, y0,
                     x1, y1, u0 * 256, v0 * 256, u1 * 256, v1 * 256);
    }
    if (tint) {
        static int loc = -2;
        if (loc == -2) loc = glGetUniformLocation(g_our_program, "u_vk_tint");
        const std::uint64_t h = (g_tex.page * 0x9E3779B97F4A7C15ull) ^ (g_tex.tex >> 4);
        const std::uint64_t m = h ^ (h >> 29);
        if (loc >= 0) glUniform4f(loc, (m & 0xff) / 255.0f, ((m >> 8) & 0xff) / 255.0f, ((m >> 16) & 0xff) / 255.0f, 0.6f);
    }
}

// The character primitive builders (Field::SetCharPrimPolyFT4 / SetCharPrimSprt, Camp::CSetCharPrim*): the packets
// each writes, between the primitive cursor before and after (GOT 0xac00f0 -> the u8* cursor).
void *g_orig_char_ft4 = nullptr, *g_orig_char_sprt = nullptr, *g_orig_camp_ft4 = nullptr, *g_orig_camp_sprt = nullptr;
unsigned char *prim_cursor() {
    auto **slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac00f0UL));
    return slot != nullptr ? *slot : nullptr;
}
lift_x01 char_prim(void *orig, const char *what, PASS_ARGS) {
    unsigned char *before = prim_cursor();
    const lift_x01 r = PASS_CALL(orig);
    unsigned char *after = prim_cursor();
    // The first packet's CLUT id (u16 at +14 in the port's FT4 / SPRT packets), when it is one: palettes sit in the
    // bottom VRAM rows (CLUT id = y << 6 | x >> 4, y 448-511).
    if (before != nullptr && after >= before + 16) {
        const std::uint32_t clut = before[14] | (before[15] << 8);
        if (clut >= 0x7000 && clut <= 0x7fff) g_char_cluts[g_char_cur].insert(clut);
    }
    static const long trace_at = std::getenv("VALKYRIE_TRACE_PRIMS") ? std::atol(std::getenv("VALKYRIE_TRACE_PRIMS")) : -1;
    if (trace_at == g_debug_frame && before != nullptr && after > before) {
        std::fprintf(stderr, "charprim %s %ld bytes:", what, static_cast<long>(after - before));
        for (unsigned char *p = before; p < after && p < before + 64; p += 2)
            std::fprintf(stderr, "%s%04x", (p - before) % 16 == 0 ? " | " : " ", p[0] | (p[1] << 8));
        std::fprintf(stderr, "\n");
    }
    return r;
}
lift_x01 hook_char_ft4(PASS_ARGS) { return char_prim(g_orig_char_ft4, "ft4", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
lift_x01 hook_char_sprt(PASS_ARGS) { return char_prim(g_orig_char_sprt, "sprt", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
lift_x01 hook_camp_ft4(PASS_ARGS) { return char_prim(g_orig_camp_ft4, "campft4", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
lift_x01 hook_camp_sprt(PASS_ARGS) { return char_prim(g_orig_camp_sprt, "campsprt", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
// The battle's character polygon builders (DrawPoly_Multi / MultiEx / MultiLight, DrawPolyFT4_DynamicPart) take an
// ordering-table slot (u64 *, first argument) and link the packets they build into it, not at the primitive cursor:
// afterwards the slot points at the last packet added. A packet: an 8-byte tag (the next packet), the command at +11,
// then x/y and u/v words, the CLUT id the u16 at +18 (u0 v0 clut). A textured polygon (command 0x24-0x27 / 0x2c-0x2f /
// 0x34-0x37 / 0x3c-0x3f) records its palette.
lift_x01 btl_prim(void *orig, const char *what, PASS_ARGS) {
    const unsigned char *head = a0 != 0 ? *reinterpret_cast<const unsigned char *const *>(a0) : nullptr;
    const lift_x01 r = PASS_CALL(orig);
    const unsigned char *p = a0 != 0 ? *reinterpret_cast<const unsigned char *const *>(a0) : nullptr;
    if (p == head) return r;  // nothing linked
    static const long trace_at = std::getenv("VALKYRIE_TRACE_PRIMS") ? std::atol(std::getenv("VALKYRIE_TRACE_PRIMS")) : -1;
    if (trace_at == g_debug_frame && p != nullptr)
        std::fprintf(stderr, "charprim %s code %02x clut %04x tpage %04x\n", what, p[11], p[18] | (p[19] << 8),
                     p[26] | (p[27] << 8));
    if (p != nullptr && (p[11] & 0xe4) == 0x24) {
        const std::uint32_t clut = p[18] | (p[19] << 8);
        if (clut >= 0x7000 && clut <= 0x7fff) g_char_cluts[g_char_cur].insert(clut);
    }
    return r;
}
void *g_orig_btl_multi = nullptr, *g_orig_btl_ft4 = nullptr, *g_orig_btl_multi_ex = nullptr, *g_orig_btl_light = nullptr;
lift_x01 hook_btl_multi(PASS_ARGS) { return btl_prim(g_orig_btl_multi, "btlmulti", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
lift_x01 hook_btl_ft4(PASS_ARGS) { return btl_prim(g_orig_btl_ft4, "btlft4", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
lift_x01 hook_btl_multi_ex(PASS_ARGS) { return btl_prim(g_orig_btl_multi_ex, "btlmultiex", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }
lift_x01 hook_btl_light(PASS_ARGS) { return btl_prim(g_orig_btl_light, "btllight", a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7); }

lift_x01 hook_draw_prim_tex(PASS_ARGS) {
    if (g_our_program != 0 && g_current_program == g_our_program) {
        if (g_rect_loc == -2) g_rect_loc = glGetUniformLocation(g_our_program, "u_vk_rect");
        if (g_mode_loc == -2) g_mode_loc = glGetUniformLocation(g_our_program, "u_vk_mode");
        debug_prim(a0, a2);
        float mode = scaler_mode(g_scaler);
        if (char_own(g_tex.page)) {
            mode = g_char_filter == CharFilter::kSai2x     ? scaler_mode(Scaler::kSai2x)
                   : g_char_filter == CharFilter::kEagle2x ? scaler_mode(Scaler::kEagle2x)
                   : g_char_filter == CharFilter::kHq2x    ? scaler_mode(Scaler::kHq2x)
                   : g_char_filter == CharFilter::kBilinear ? 4.0f
                                                           : 0.0f;
        }
        if (g_mode_loc >= 0 && mode != g_mode_set) {
            glUniform1f(g_mode_loc, mode);
            g_mode_set = mode;
        }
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
        g_scaler = scaler_setting();
        void *o = nullptr;
        if (install(0x2d7650UL, &o, reinterpret_cast<void *>(&hook_shader_source))) {
            g_orig_shader_source = reinterpret_cast<ShaderSourceFn>(o);  // glShaderSource
            if (install(0x2d3460UL, &o, reinterpret_cast<void *>(&hook_attach_shader)))  // glAttachShader
                g_orig_attach_shader = reinterpret_cast<AttachShaderFn>(o);
            if (install(0x2cbb30UL, &o, reinterpret_cast<void *>(&hook_use_program)))  // glUseProgram
                g_orig_use_program = reinterpret_cast<UseProgramFn>(o);
            install(0x3e930cUL, &g_orig_draw_prim_tex, reinterpret_cast<void *>(&hook_draw_prim_tex));
            install(0x4a5764UL, &g_orig_char_ft4, reinterpret_cast<void *>(&hook_char_ft4));    // Field::SetCharPrimPolyFT4
            install(0x4a6374UL, &g_orig_char_sprt, reinterpret_cast<void *>(&hook_char_sprt));  // Field::SetCharPrimSprt
            install(0x42aafcUL, &g_orig_camp_ft4, reinterpret_cast<void *>(&hook_camp_ft4));    // Camp::CSetCharPrimPolyFT4
            install(0x42b5a8UL, &g_orig_camp_sprt, reinterpret_cast<void *>(&hook_camp_sprt));  // Camp::CSetCharPrimSprt
            install(0x53e750UL, &g_orig_btl_multi, reinterpret_cast<void *>(&hook_btl_multi));  // DrawPoly_Multi (battle)
            install(0x5404d8UL, &g_orig_btl_ft4, reinterpret_cast<void *>(&hook_btl_ft4));      // DrawPolyFT4_DynamicPart
            install(0x53fbccUL, &g_orig_btl_multi_ex, reinterpret_cast<void *>(&hook_btl_multi_ex));  // DrawPoly_MultiEx
            install(0x53f36cUL, &g_orig_btl_light, reinterpret_cast<void *>(&hook_btl_light));        // DrawPoly_MultiLight
        }
    }
    {
        void *orig_gl = nullptr;
        if (install(0x2cca10UL, &orig_gl, reinterpret_cast<void *>(&hook_tex_parameteri))) {  // glTexParameteri
            g_orig_tex_parameteri = reinterpret_cast<TexParameteriFn>(orig_gl);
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

// Every frame, from valkyrie_settings_frame (lift/vp_settings_game_port.cpp): follows display.filter and
// display.ps1_textures if they change while the game runs (Options > Filtering & Scaling applies at once here).
void valkyrie_ps1_texture_filter_frame() {
    valkyrie_ps1_texture_filter_install();
    ++g_debug_frame;
    g_char_cur ^= 1;  // a new frame's character palettes; the last frame's are kept for draws that come a frame late
    g_char_cluts[g_char_cur].clear();
    g_char_filter = char_filter_setting();
    // VALKYRIE_TRACE_TEXFILTER=1: every 600 frames, how many GL_LINEAR requests the PS1 texture code made.
    static const bool trace = std::getenv("VALKYRIE_TRACE_TEXFILTER") != nullptr;
    static int frame = 0;
    if (trace && ++frame % 600 == 0)
        std::fprintf(stderr, "ps1 texture filter: frame %d, %ld GL_LINEAR requests (%s)\n", frame, g_linear_asked,
                     g_nearest ? "made nearest" : "kept");
    g_scaler = scaler_setting();
    std::string v, f;
    const bool smooth_filter = vp_settings_string("display.filter", &f) ? (f == "bilinear" || f == "linear") : true;
    g_base_nearest = !(smooth_filter || (vp_settings_string("display.ps1_textures", &v) && (v == "bilinear" || v == "linear")));
}
