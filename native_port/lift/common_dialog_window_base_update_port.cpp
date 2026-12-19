#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of CommonDialogWindowBase::update() (vaddr 0x3b9c98). The generated body's per-frame
// corner/line layout block (windowUpdateCorner/windowUpdate4Line/windowUpdateInner, plus an inline
// setPosition+setOpacity pair right before them) decompiles two adjacent virtual calls that pass floats
// in NEON/SIMD registers into a single `lift_icall` with scrambled, overlapping arguments -- the decompiler
// could not separate the two calls' argument lists. The result truncates `this` to a float bit pattern and
// crashes. Per user direction, this is a simplified bring-up port: it keeps the original open/close state
// machine (pure integer/float arithmetic -- safe, no virtual calls) but replaces the broken per-frame
// corner scale/position animation with a direct write of the window background's opacity fields (Node's
// +0x1f0/+0x1f1 bytes, skipping the updateDisplayedOpacity cascade virtual call), so the dialog box
// appears fully opaque (statically, without the grow-in/shrink-out border animation).
// Callers in other generated files invoke this directly by its decompiled C++ symbol name
// (declared in engine_stubs.h), not only through the vaddr-indexed function table, so it must keep
// external linkage under the exact name/signature instead of living in an anonymous namespace.
unsigned long CommonDialogWindowBase_update(CommonDialogWindowBase *self) {
  unsigned char *b = (unsigned char *)self;
  int state = *(int *)b;

  switch (state) {
    case 1: {
      int frame = *(int *)(b + 0x40) + 1;
      float t = (float)frame / (float)*(int *)(b + 0x3c);
      *(int *)(b + 0x40) = frame;
      *(float *)(b + 0x28) = *(float *)(b + 0x30) * t;
      *(float *)(b + 0x2c) = *(float *)(b + 0x38) + t * (*(float *)(b + 0x34) - *(float *)(b + 0x38));
      if (*(int *)(b + 0x3c) <= frame) {
        *(float *)(b + 0x28) = *(float *)(b + 0x30);
        *(float *)(b + 0x2c) = *(float *)(b + 0x34);
        *(int *)(b + 0x40) = 0;
        state = 3;
      } else {
        state = 1;
      }
      *(int *)b = state;
      break;
    }
    case 2:
      state = 3;
      *(int *)b = state;
      break;
    case 4: {
      int frame = *(int *)(b + 0x40) + 1;
      float t = 1.0f - (float)frame / (float)*(int *)(b + 0x3c);
      *(int *)(b + 0x40) = frame;
      *(float *)(b + 0x28) = *(float *)(b + 0x30) * t;
      *(float *)(b + 0x2c) = *(float *)(b + 0x38) + t * (*(float *)(b + 0x34) - *(float *)(b + 0x38));
      if (*(int *)(b + 0x3c) <= frame) {
        *(int *)(b + 0x40) = 0;
        *(float *)(b + 0x28) = 1.0f;
        *(float *)(b + 0x2c) = 1.0f;
        state = 5;
      } else {
        state = 4;
      }
      *(int *)b = state;
      break;
    }
    case 5: {
      // Closing cleanup: the original hides the seven window-frame corner/line sprites via a virtual
      // call that is equally scrambled in the decompile. The simplified port just resets the state; the
      // dialog's owner (CommonDialog) removes/hides this node once closed, so leaving the frame sprites
      // visible for the remaining teardown frames is harmless.
      *(int *)b = 0;
      b[0x49] = 1;
      break;
    }
    default:
      break;
  }

  if (b[0x48] != 0) {
    // self+8 -> self+0x50 -> self+0x78 holds the background Sprite*; see CommonDialogWindowBase ctor
    // (0x3b8db4), which stores `Sprite::create(...)` directly at *(self+0x78).
    void *level1 = *(void **)(b + 8);
    void *level2 = *(void **)level1;
    unsigned char *background = *(unsigned char **)level2;
    if (background != nullptr) {
      // Node's displayed-opacity fields (see node_set_opacity_port.cpp's kOpacityOffset/kOpacityMirrorOffset);
      // written directly to avoid the updateDisplayedOpacity virtual-dispatch cascade.
      background[0x1f0] = 0xff;
      background[0x1f1] = 0xff;
    }
  }

  return (unsigned long)(unsigned int)*(int *)b;
}

static lift_fn_register lift_reg_common_dialog_window_base_update(
    0x3b9c98UL, (void *)static_cast<unsigned long (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_update));
