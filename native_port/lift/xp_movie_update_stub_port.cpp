#include "native_port/lift/fn_table.h"

// TEMPORARY stub for XpMovie::update() (ELF 0x3d8d44). Movie playback is not driven while this stub is registered; it
// reports "no movie" (0), which matches the original's no-movie fast path. Replace with a faithful port before claiming
// movie support.
namespace {

int xp_movie_update_stub(void *) {
    return 0;
}

lift_fn_register lift_reg_xp_movie_update_stub(0x3d8d44UL, reinterpret_cast<void *>(&xp_movie_update_stub));

}  // namespace
