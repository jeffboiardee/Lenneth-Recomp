// End-of-voice callback for a special attack (Technical Arts / Purify Weird Soul finisher voice).
// Set_SpFinishVoice (ELF 0x5250b4) and BtlAct_initvars::init pass ELF 0x525140 to Set_PlayVoice (0x51816c) as the
// callback that Control_PlayVoice (0x517d58) calls when the voice ends. 0x525140 is a tail fragment of
// Set_SpFinishVoice, not a function of its own, so the lifter never registered it and the call aborted:
//   525140: adrp x8,0xac3000; ldr x8,[x8,#0x850]; mov w9,#0x1a15; ldr x8,[x8]; strb wzr,[x8,x9];
//           str xzr,[x8,#0x6a8]; ret
// It clears the battle object's "special finish voice playing" byte (+0x1a15) and its pointer at +0x6a8.
#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

struct lift_x01 { uint64_t a, b; };  // x0:x1, as the generated files return it

lift_x01 sp_finish_voice_done(uint64_t a0, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
                              double, double, double, double, double, double, double, double) {
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac3850));
    auto *obj = slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
    if (obj != nullptr) {
        obj[0x1a15] = 0;
        *reinterpret_cast<uint64_t *>(obj + 0x6a8) = 0;
    }
    lift_x01 r{};
    r.a = a0;
    return r;
}

}  // namespace

static lift_fn_register lift_reg_sp_finish_voice_done(0x525140UL, reinterpret_cast<void *>(&sp_finish_voice_done));
