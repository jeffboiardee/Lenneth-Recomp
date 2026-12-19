#include <cstring>

#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of VpspCocosDispFrameBufferSprite::create(bool) (vaddr 0x3166fc). Creates the texture the
// emulated PS1 GPU (xpLibgpu) draws into, backed by a Texture2D (RGB when useAlpha is false's opposite
// -- see the original's branch: param_1 selects 3-byte RGB vs 4-byte RGBA pixel storage) and wraps it
// in a Sprite scaled to fill a 1280x720 cocos2d viewport. The generated body (excluded) correctly
// resolves every virtual call except setPosition(0xb8) and setScale(0x90): the decompiler put `self`
// last instead of first in those two float-heavy calls (the same class of argument-order bug fixed
// elsewhere this session, e.g. CommonDialogWindowBase::update).

namespace {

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
  cocos2d_Texture2D_setTexParameters(tex, reinterpret_cast<_TexParams *>(tex_params));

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
  return sprite;
}

}  // namespace

// Callers in other generated files (bootpspScene::update) invoke this directly by its decompiled
// C++ symbol name (via a typed prototype, since a body now exists), not through the generic
// vaddr-indexed lift_fcall template, so it must keep external linkage under the exact name.
Sprite *VpspCocosDispFrameBufferSprite_create(bool use_rgb) {
  return vpsp_cocos_disp_frame_buffer_sprite_create_impl(use_rgb);
}

static lift_fn_register lift_reg_vpsp_cocos_disp_frame_buffer_sprite_create(
    0x3166fcUL, reinterpret_cast<void *>(static_cast<Sprite *(*)(bool)>(&VpspCocosDispFrameBufferSprite_create)));
