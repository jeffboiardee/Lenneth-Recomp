#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"

// Hand port of xpLibgpu::ResetGraph(int) (vaddr 0x3ebd8c), called from remain() with param_1 == 0 to
// reset the GPU state at boot. Identical to the Ghidra decompile (analysis/xplibgpu_decomp/0x4ebd8c.c)
// except for one call: a zero-argument vtable dispatch through g_texClutMgr's vtable slot 0x60
// (`(**(code **)(**(long **)PTR_g_texClutMgr_00bc3f28 + 0x60))();`). Every other vtable-dispatched call
// through XpTexClutMgr_Impl seen this session passes `this` as an implicit first argument (matching the
// object's real signature), so a decompile showing *no* arguments here is almost certainly the same
// "decompiler drops/scrambles vtable call arguments" bug hit repeatedly in this codebase, not a real
// zero-arg call -- and getting the arg count wrong by hand-guessing the target symbol risks stack
// corruption. Per the agreed "minimal xpLibgpu stub" strategy this one call is skipped (it is internal
// texture-cache bookkeeping on an already-constructed manager, not required for the reset to be
// observably correct at this point); everything else in the function runs for real.

extern "C" void xpLibgpu_forceClearFrameBuffers(void);
undefined8 xpLibgpu_DrawSyncCallback(_func_void *param_1);

#define PTR_g_DispMan_00bc2b20 LIFT_DATA_AT(0xac2b20)

namespace {

undefined8 xp_libgpu_reset_graph_port(int param_1)

{
  if ((param_1 == 3) || (param_1 == 0)) {
    xpLibgpu_forceClearFrameBuffers();
    xpLibgpu_DrawSyncCallback((_func_void *)0x0);
  }
  // Skipped: vtable+0x60 dispatch on g_texClutMgr (see note above).
  *(undefined4 *)((*(unsigned char **)&PTR_g_DispMan_00bc2b20) + 0xc) = 0;
  return 0;
}

}  // namespace

static lift_fn_register lift_reg_xpLibgpu_ResetGraph(0x3ebd8cUL, (void *)static_cast<undefined8 (*)(int)>(&xp_libgpu_reset_graph_port));
