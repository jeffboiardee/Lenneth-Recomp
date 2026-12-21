#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"

// .init_array entries that construct an ordinary global and then tail-call an InitVars ctor. asm2c --sinit leaves
// every entry that runs an InitVars ctor to initvars_registry_port.cpp, so the other work in these four entries is
// done here instead (run right after lift_run_static_inits):
//   [37] 0x2dcea8: LiteDraw::LiteDraw() on Field::g_liteDrawFade (0xc49128): node 0, frame count 10. With the count
//        left at 0 the fade's OnceDrawNode never cleared itself, so the black fill drawn when the field fades out
//        into a battle stayed on top of the whole battle.
//   [24] 0x2dcdec: Field::g_fldAtrSPad = xpGetSPADAddress(). That returns the .bss pointer at 0xb26120, which is
//        still 0 while the loader runs static initialisers, so the global stays 0 here too.
//   [44] 0x2dcf38: zeroes the byte at 0xc4a628 and the word at 0xc4a62c (.bss, already zero).
//   [47] 0x2dcf6c: Field::DebugScenerioFlagStrs ctor (debug menu name strings, unused in the release flow).
void lift_run_mixed_static_inits() {
    unsigned char *fade = &LIFT_DATA_AT(0xc49128UL);
    const std::uint64_t node = 0;
    const std::uint32_t frames = 10;
    std::memcpy(fade, &node, sizeof node);
    std::memcpy(fade + 8, &frames, sizeof frames);
}
