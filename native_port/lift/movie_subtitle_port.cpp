// FldMovieSubTitle::drawBody (ELF 0x4a30f4, generated/0x5a30f4.c) compiled here under its own name and wrapped. It
// counts its calls (+0x10) and times the lines in thirds of them (1/20 s: the table FldMovieSubTitle::s_msgTms, ELF
// 0x90e50c, 13 lines of {message, start, end} per movie group, +0x1a the group, +0x1b the line), as the phone calls
// it once per 60 Hz frame from the moment the subtitles are created. Counting calls ran the lines early: they were
// created before the movie had started (while it was still preparing), and frames the host skipped or doubled moved
// them against the movie. Now the count is set from the movie's own position before each call
// (valkyrie_movie_elapsed_ticks: the soundtrack when it plays, else the pictures' clock); lines whose end was passed
// by a jump are stepped over here, as the game moves to the next line only on the exact frame a line ends. A second
// call in the same presented frame (the Movie Gallery calls it twice per frame) is skipped and returns the first
// call's result.
#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

long valkyrie_movie_frames();
long valkyrie_movie_elapsed_ticks();  // lift/xp_movie_port.cpp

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
    auto *self = reinterpret_cast<unsigned char *>(a0);
    const long elapsed = valkyrie_movie_elapsed_ticks();
    const signed char group = static_cast<signed char>(self[0x1a]);
    if (group >= 0) {
        // drawBody adds one, then shows the line when start <= count / 3 < end.
        const std::uint64_t count = elapsed < 0 ? 0 : static_cast<std::uint64_t>(elapsed);
        const std::uint64_t before = count > 0 ? count - 1 : 0;
        std::memcpy(self + 0x10, &before, 8);
        const unsigned char *table = *reinterpret_cast<unsigned char *const *>(&LIFT_DATA_AT(0xac0be8UL));
        const std::uint64_t t = (before + 1) / 3;
        signed char line = static_cast<signed char>(self[0x1b]);
        while (table != nullptr && line >= 0 && line <= 11) {
            const unsigned char *e = table + 0x4e * group + 6 * line;
            std::uint16_t start, end;
            std::memcpy(&start, e + 2, 2);
            std::memcpy(&end, e + 4, 2);
            if (start == 0 || t <= end) break;  // the line's end is still to come (or reached now: the game steps it)
            ++line;
        }
        self[0x1b] = static_cast<unsigned char>(line);
    }
    last_result = asm_4a30f4(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    static const bool trace = std::getenv("VALKYRIE_MOVIE_TRACE") != nullptr;
    static int last_line = -1;
    const int line = reinterpret_cast<const signed char *>(a0)[0x1b];  // the current line of the movie's group
    if (trace && line != last_line) {
        std::fprintf(stderr, "[movie] subtitle line %d at frame %ld, movie tick %ld (call %llu)\n", line, frame, valkyrie_movie_elapsed_ticks(),
                     static_cast<unsigned long long>(*reinterpret_cast<const uint64_t *>(a0 + 0x10)));
    }
    last_line = line;
    return last_result;
}
}  // namespace

static lift_fn_register lift_reg_movie_subtitle_draw_body(0x4a30f4UL, reinterpret_cast<void *>(&movie_subtitle_draw_body));
