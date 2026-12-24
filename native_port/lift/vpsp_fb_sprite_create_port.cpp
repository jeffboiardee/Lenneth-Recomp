#include <cstdio>
#include <cstring>
#include <string>

#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/src/vp_settings.h"

float valkyrie_view_scale();  // src/game_main.cpp: surface pixels per design unit

// Hand port of VpspCocosDispFrameBufferSprite::create(bool) (vaddr 0x3166fc). Creates the texture the
// emulated PS1 GPU (xpLibgpu) draws into, backed by a Texture2D (RGB when useAlpha is false's opposite
// -- see the original's branch: param_1 selects 3-byte RGB vs 4-byte RGBA pixel storage) and wraps it
// in a Sprite scaled to fill a 1280x720 cocos2d viewport. The generated body (excluded) correctly
// resolves every virtual call except setPosition(0xb8) and setScale(0x90): the decompiler put `self`
// last instead of first in those two float-heavy calls (the same class of argument-order bug fixed
// elsewhere this session, e.g. CommonDialogWindowBase::update).

namespace {

// display.filter in vp-settings.ini: how the PS1 picture (drawn by the emulated GPU at fb_disp_w x fb_disp_h,
// 1440x816) is stretched to the screen. The original uses GL_LINEAR (the "bilinear" choice, the default; with the PS1
// textures drawn nearest, lift/ps1_texture_filter_port.cpp, it only softens the final stretch); "nearest" keeps hard
// pixel edges; "sharp" is sharp-bilinear: each texel keeps a flat centre
// and only the screen pixels on a texel border blend, so pixels look crisp without uneven widths.
enum class Filter { kNearest, kSharp, kBilinear };

Filter filter_setting() {
  std::string v;
  if (!vp_settings_string("display.filter", &v)) return Filter::kBilinear;
  if (v == "sharp") return Filter::kSharp;
  if (v == "bilinear" || v == "linear") return Filter::kBilinear;
  if (v == "nearest") return Filter::kNearest;
  // 2xsai / eagle2x / hq2x shape the PS1 textures (lift/ps1_texture_filter_port.cpp); the stretch stays bilinear.
  if (v == "2xsai" || v == "eagle2x" || v == "hq2x") return Filter::kBilinear;
  static std::string warned;
  if (warned != v) std::fprintf(stderr, "vp-settings: display.filter \"%s\" unknown, using bilinear\n", v.c_str());
  warned = v;
  return Filter::kBilinear;
}

// Same attributes and varyings as cocos2d's positionTextureColor_noMVP shader (the sprite's default), with a
// sharp-bilinear fragment stage. The texture size and the screen pixels per texel are fixed for the run (the
// surface size is chosen at start), so they are baked in as constants. GLProgram prepends the CC_ uniforms.
const char kSharpVert[] =
    "attribute vec4 a_position;\n"
    "attribute vec2 a_texCoord;\n"
    "attribute vec4 a_color;\n"
    "varying lowp vec4 v_fragmentColor;\n"
    "varying highp vec2 v_texCoord;\n"
    "void main() {\n"
    "  gl_Position = CC_PMatrix * a_position;\n"
    "  v_fragmentColor = a_color;\n"
    "  v_texCoord = a_texCoord;\n"
    "}\n";

std::string sharp_frag(int tex_w, int tex_h, float scale_x, float scale_y) {
  char buf[1024];
  std::snprintf(buf, sizeof buf,
                "varying lowp vec4 v_fragmentColor;\n"
                "varying highp vec2 v_texCoord;\n"
                "const highp vec2 kTexSize = vec2(%d.0, %d.0);\n"
                "const highp vec2 kScale = vec2(%.6f, %.6f);\n"  // screen pixels per texel, at least 1
                "void main() {\n"
                "  highp vec2 texel = v_texCoord * kTexSize;\n"
                "  highp vec2 base = floor(texel);\n"
                "  highp vec2 off = texel - base - 0.5;\n"
                "  highp vec2 edge = 0.5 - 0.5 / kScale;\n"
                "  off = (off - clamp(off, -edge, edge)) * kScale + 0.5;\n"
                "  gl_FragColor = v_fragmentColor * texture2D(CC_Texture0, (base + off) / kTexSize);\n"
                "}\n",
                tex_w, tex_h, scale_x, scale_y);
  return buf;
}

void use_sharp_shader(Sprite *sprite, int tex_w, int tex_h, float scale_x, float scale_y) {
  if (scale_x < 1.0f) scale_x = 1.0f;
  if (scale_y < 1.0f) scale_y = 1.0f;
  const std::string frag = sharp_frag(tex_w, tex_h, scale_x, scale_y);
  // cocos2d::GLProgram::createWithByteArrays(const char*, const char*) (autoreleased; compile + link).
  void *program = reinterpret_cast<void *(*)(const char *, const char *)>(lift_resolve(0x76a148UL))(kSharpVert,
                                                                                                     frag.c_str());
  if (program == nullptr) {
    std::fprintf(stderr, "vp-settings: display.filter sharp: shader failed, using bilinear\n");
    return;
  }
  // cocos2d::Node::setGLProgram(GLProgram*): wraps it in a GLProgramState the sprite keeps.
  reinterpret_cast<void (*)(void *, void *)>(lift_resolve(0x6ff680UL))(sprite, program);
}

// The PS1 picture sprite, kept (retained) so a Filtering & Scaling change from the menu applies at once: its texture's
// GL filter and, for "sharp", its shader. The sprite's own GLProgramState is kept to go back from "sharp".
struct FbSprite {
  Sprite *sprite = nullptr;
  Texture2D *tex = nullptr;
  void *default_state = nullptr;  // cocos2d::GLProgramState (retained)
  int fb_w = 0, fb_h = 0;
  unsigned disp_w = 0, disp_h = 0;
  unsigned char linear_params[16] = {};  // the original's texture parameters (GL_LINEAR)
  Filter applied = Filter::kBilinear;
} g_fb;

void ref_retain(void *r) { reinterpret_cast<void (*)(void *)>(lift_resolve(0x74f464UL))(r); }
void ref_release(void *r) { reinterpret_cast<void (*)(void *)>(lift_resolve(0x74f474UL))(r); }
unsigned ref_count(void *r) { return reinterpret_cast<unsigned (*)(void *)>(lift_resolve(0x74f4c8UL))(r); }

void fb_forget() {
  if (g_fb.default_state != nullptr) ref_release(g_fb.default_state);
  if (g_fb.sprite != nullptr) ref_release(g_fb.sprite);
  g_fb = FbSprite{};
}

void fb_apply(Filter filter) {
  unsigned char params[16];
  std::memcpy(params, g_fb.linear_params, sizeof params);
  if (filter == Filter::kNearest) {
    const unsigned nearest[2] = {0x2600, 0x2600};  // GL_NEAREST min / mag (the original: GL_LINEAR)
    std::memcpy(params, nearest, sizeof nearest);
  }
  cocos2d_Texture2D_setTexParameters(g_fb.tex, reinterpret_cast<_TexParams *>(params));
  if (filter == Filter::kSharp) {
    const float view = valkyrie_view_scale();
    use_sharp_shader(g_fb.sprite, g_fb.fb_w, g_fb.fb_h, view * 1280.0f / static_cast<float>(g_fb.disp_w),
                     view * 720.0f / static_cast<float>(g_fb.disp_h));
  } else if (g_fb.applied == Filter::kSharp && g_fb.default_state != nullptr) {
    // cocos2d::Node::setGLProgramState(GLProgramState*): back to the sprite's own shader.
    reinterpret_cast<void (*)(void *, void *)>(lift_resolve(0x6ff624UL))(g_fb.sprite, g_fb.default_state);
  }
  g_fb.applied = filter;
}

void *vtable_slot(void *obj, unsigned long offset) {
  return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

Sprite *vpsp_cocos_disp_frame_buffer_sprite_create_impl(bool use_rgb) {
  // The GOT slot holds &g_vpsp_fb_info; g_vpsp_fb_info itself points at the active mode record.
  long fb_info = *reinterpret_cast<long *>(lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8));
  int fb_w = *reinterpret_cast<int *>(fb_info + 0x10);
  int fb_h = *reinterpret_cast<int *>(fb_info + 0x14);
  unsigned fb_disp_w = *reinterpret_cast<unsigned *>(fb_info + 0x18);
  unsigned fb_disp_h = *reinterpret_cast<unsigned *>(fb_info + 0x1c);

  Size size{};
  cocos2d_Size_Size(&size);
  auto *tex = reinterpret_cast<Texture2D *>(lift_new(0x70));
  cocos2d_Texture2D_Texture2D(tex);

  const unsigned pixel_count = static_cast<unsigned>(fb_h) * static_cast<unsigned>(fb_w);
  void *pixels = nullptr;
  unsigned long pixel_bytes = 0;
  int render_format;

  if (use_rgb) {
    render_format = 3;  // Texture2D::PixelFormat::RGB888
    if (pixel_count != 0) {
      pixel_bytes = static_cast<unsigned long>(pixel_count) * 3;
      pixels = lift_new(pixel_bytes);
      for (unsigned long off = 0; off != pixel_bytes; off += 3) {
        cocos2d_Color3B_Color3B(reinterpret_cast<Color3B *>(static_cast<unsigned char *>(pixels) + off));
      }
    }
  } else {
    render_format = 2;  // Texture2D::PixelFormat::RGBA8888
    if (pixel_count != 0) {
      pixel_bytes = static_cast<unsigned long>(pixel_count) * 4;
      pixels = lift_new(pixel_bytes);
      for (unsigned long off = 0; off != pixel_bytes; off += 4) {
        cocos2d_Color4B_Color4B(reinterpret_cast<Color4B *>(static_cast<unsigned char *>(pixels) + off));
      }
    }
  }

  // cocos2d_Texture2D_initWithData is ambiguous/typed to a different overload (reconciled by the
  // TitleScene incremental lift); call the hand-ported real initWithData bridge directly instead.
  long init_ok = Texture2D_initWithData(tex, pixels, pixel_bytes, render_format, fb_w, fb_h, &size);
  if ((init_ok & 1) == 0) {
    lift_icall(vtable_slot(tex, 8), tex);
    tex = nullptr;
  }
  if (pixels != nullptr) {
    lift_delete(pixels);
  }
  if (tex == nullptr) {
    return nullptr;
  }

  unsigned char tex_params[16];
  std::memcpy(tex_params, reinterpret_cast<void *>(&_DAT_009ca830), 8);
  std::memcpy(tex_params + 8, reinterpret_cast<void *>(&_UNK_009ca838), 8);
  const Filter filter = filter_setting();
  fb_forget();
  std::memcpy(g_fb.linear_params, tex_params, sizeof tex_params);

  auto *sprite = reinterpret_cast<Sprite *>(lift_new(0x4e0));
  cocos2d_Sprite_Sprite(sprite);
  unsigned char *vtable_base = *reinterpret_cast<unsigned char **>(&PTR_vtable_00bc14b0);
  *reinterpret_cast<unsigned char **>(sprite) = vtable_base + 0x10;
  *reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(sprite) + 0x2c0) = vtable_base + 0x638;

  float rect[4] = {0.0f, 0.0f, static_cast<float>(fb_disp_w), static_cast<float>(fb_disp_h)};
  long init_tex_ok = lift_icall(vtable_slot(sprite, 0x5c8), sprite, tex, rect);
  if ((init_tex_ok & 1) == 0) {
    lift_icall(vtable_slot(sprite, 8), sprite);
    return nullptr;
  }

  cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(sprite));
  lift_icall(vtable_slot(sprite, 0xb8), sprite, 0.0f, 720.0f);
  lift_icall(vtable_slot(sprite, 0x90), sprite, 1280.0f / static_cast<float>(fb_disp_w),
             720.0f / static_cast<float>(fb_disp_h));
  lift_icall(vtable_slot(sprite, 0x138), sprite, lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  g_fb.sprite = sprite;
  g_fb.tex = tex;
  g_fb.fb_w = fb_w;
  g_fb.fb_h = fb_h;
  g_fb.disp_w = fb_disp_w;
  g_fb.disp_h = fb_disp_h;
  ref_retain(sprite);
  // cocos2d::Node::getGLProgramState() const.
  g_fb.default_state = reinterpret_cast<void *(*)(void *)>(lift_resolve(0x6ff61cUL))(sprite);
  if (g_fb.default_state != nullptr) ref_retain(g_fb.default_state);
  fb_apply(filter);
  static bool logged = false;
  if (!logged) {
    logged = true;
    std::fprintf(stderr, "display: PS1 picture %ux%u in a %dx%d texture, filter %s\n", fb_disp_w, fb_disp_h, fb_w,
                 fb_h, filter == Filter::kNearest ? "nearest" : filter == Filter::kSharp ? "sharp" : "bilinear");
  }
  return sprite;
}

}  // namespace

// Every frame, from valkyrie_settings_frame (lift/vp_settings_game_port.cpp): a Filtering & Scaling change applies at
// once. The sprite is let go when only this file still holds it (its scene dropped it).
void valkyrie_fb_filter_frame() {
  if (g_fb.sprite == nullptr) return;
  if (ref_count(g_fb.sprite) <= 1) {
    fb_forget();
    return;
  }
  const Filter filter = filter_setting();
  if (filter != g_fb.applied) {
    fb_apply(filter);
    std::fprintf(stderr, "display: filter now %s\n",
                 filter == Filter::kNearest ? "nearest" : filter == Filter::kSharp ? "sharp" : "bilinear");
  }
}

// Callers in other generated files (bootpspScene::update) invoke this directly by its decompiled
// C++ symbol name (via a typed prototype, since a body now exists), not through the generic
// vaddr-indexed lift_fcall template, so it must keep external linkage under the exact name.
Sprite *VpspCocosDispFrameBufferSprite_create(bool use_rgb) {
  return vpsp_cocos_disp_frame_buffer_sprite_create_impl(use_rgb);
}

static lift_fn_register lift_reg_vpsp_cocos_disp_frame_buffer_sprite_create(
    0x3166fcUL, reinterpret_cast<void *>(static_cast<Sprite *(*)(bool)>(&VpspCocosDispFrameBufferSprite_create)));
