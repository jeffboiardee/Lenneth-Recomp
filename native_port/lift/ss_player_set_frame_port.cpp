// ss::Player::setFrame(int, float) (ELF 0x306a08, generated/0x406a08.c) compiled here under other names and wrapped:
// after the player has posed its parts for a frame, lift/voice_collection_port.cpp may nudge some of them
// (voice_collection_after_pose).
#include "native_port/lift/fn_table.h"

namespace ss_player_set_frame_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace ss_player_set_frame_generated
#define lift_fn_register ss_player_set_frame_generated::no_register
#define ss_Player_setFrame ss_Player_setFrame_generated
#include "native_port/lift/generated/0x406a08.c"
#undef ss_Player_setFrame
#undef lift_fn_register

void voice_collection_after_pose(void *player);

namespace {
lift_x01 ss_player_set_frame(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                             uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                             double d7) {
    const lift_x01 r = asm_306a08(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    voice_collection_after_pose(reinterpret_cast<void *>(a0));
    return r;
}
}  // namespace

void ss_Player_setFrame(Player *self, int frame, float dt) {
    ss_player_set_frame(reinterpret_cast<uint64_t>(self), static_cast<uint64_t>(frame), 0, 0, 0, 0, 0, 0,
                        lift_f64(lift_fbits(dt)), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
}

static lift_fn_register lift_reg_ss_player_set_frame(0x306a08UL, reinterpret_cast<void *>(&ss_player_set_frame));
