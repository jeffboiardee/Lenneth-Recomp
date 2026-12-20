// FldMovieSubTitle::drawBody (ELF 0x4a30f4, generated/0x5a30f4.c) compiled here under its own name and wrapped. It
// counts its calls (+0x10) and times the lines in thirds of them, as the phone calls it once per 60 Hz frame. Here the
// Movie Gallery calls it from CMenuLibMovie::Action, which runs twice per presented frame, so the subtitles ran at
// double speed. A second call in the same presented frame (lift/xp_movie_port.cpp's frame clock) is skipped and
// returns the first call's result.
#include "native_port/lift/fn_table.h"

#include <cstdio>
#include <cstdlib>

long valkyrie_movie_frames();

namespace movie_subtitle_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace movie_subtitle_generated
#define lift_fn_register movie_subtitle_generated::no_register
#include "native_port/lift/generated/0x5a30f4.c"
#undef lift_fn_register

namespace {
lift_x01 movie_subtitle_draw_body(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                                  uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                                  double d5, double d6, double d7) {
    static uint64_t last_self = 0;
    static long last_frame = -1;
    static lift_x01 last_result{};
    const long frame = valkyrie_movie_frames();
    if (a0 == last_self && frame == last_frame) return last_result;
    last_self = a0;
    last_frame = frame;
    last_result = asm_4a30f4(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    static const bool trace = std::getenv("VALKYRIE_MOVIE_TRACE") != nullptr;
    static int last_line = -1;
    const int line = reinterpret_cast<const signed char *>(a0)[0x1b];  // the current line of the movie's group
    if (trace && line != last_line) {
        std::fprintf(stderr, "[movie] subtitle line %d at frame %ld (call %llu)\n", line, frame,
                     static_cast<unsigned long long>(*reinterpret_cast<const uint64_t *>(a0 + 0x10)));
    }
    last_line = line;
    return last_result;
}
}  // namespace

static lift_fn_register lift_reg_movie_subtitle_draw_body(0x4a30f4UL, reinterpret_cast<void *>(&movie_subtitle_draw_body));
