#include "native_port/lift/fn_table.h"

// Minimal stub for XpTexClutMgr_Impl::setNotex(xpLibgpu::xpDrawEnv*) (vaddr 0x3e77b4), called once
// from the XpTexClutMgr_Impl constructor to configure the "no texture" (flat white) draw state via
// the much larger XpTexClutMgr_Impl::setTexClut (vaddr 0x3e8018, ~4836 bytes, not yet lifted). The
// constructor discards this call's result (a bare `lift_icall(...)` statement with no assignment),
// so a no-op is safe for now. Per-draw GPU state (this function and its siblings) is deferred until
// the xpLibgpu rendering pipeline bring-up resumes; this only unblocks initialization so the boot
// sequence can reach CBios/CCD/CSoundDriver/xpLibpad and the actual game logic behind them.
namespace {

unsigned int xp_tex_clut_mgr_impl_set_notex(void * /*self*/, void * /*draw_env*/) {
  return 1;
}

}  // namespace

static lift_fn_register lift_reg_xp_tex_clut_mgr_impl_set_notex(
    0x3e77b4UL, reinterpret_cast<void *>(&xp_tex_clut_mgr_impl_set_notex));
