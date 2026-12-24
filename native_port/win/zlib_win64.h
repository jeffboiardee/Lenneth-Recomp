#pragma once
// zlib as Android arm64 sees it, over this host's zlib. uLong is 64 bits there and 32 here, so z_stream has another
// layout and lengths another width.
#include <cstdint>

struct lift_lp64_z_stream {
    const unsigned char *next_in;
    std::uint32_t avail_in;
    std::uint64_t total_in;
    unsigned char *next_out;
    std::uint32_t avail_out;
    std::uint64_t total_out;
    const char *msg;
    void *state;  // the host z_stream
    void *zalloc, *zfree, *opaque;
    std::int32_t data_type;
    std::uint64_t adler, reserved;
};
static_assert(sizeof(lift_lp64_z_stream) == 112, "Android arm64 z_stream");

extern "C" {
int lift_win_uncompress(unsigned char *dest, std::uint64_t *dest_len, const unsigned char *src, std::uint64_t src_len);
int lift_win_inflate(lift_lp64_z_stream *s, int flush);
int lift_win_inflateInit_(lift_lp64_z_stream *s, const char *version, int size);
int lift_win_inflateInit2_(lift_lp64_z_stream *s, int window_bits, const char *version, int size);
int lift_win_inflateEnd(lift_lp64_z_stream *s);
int lift_win_inflateReset(lift_lp64_z_stream *s);
int lift_win_inflateReset2(lift_lp64_z_stream *s, int window_bits);
int lift_win_inflateResetKeep(lift_lp64_z_stream *s);
int lift_win_inflateSetDictionary(lift_lp64_z_stream *s, const unsigned char *dict, unsigned len);
int lift_win_inflateGetHeader(lift_lp64_z_stream *s, void *header);
int lift_win_deflate(lift_lp64_z_stream *s, int flush);
int lift_win_deflateInit_(lift_lp64_z_stream *s, int level, const char *version, int size);
int lift_win_deflateInit2_(lift_lp64_z_stream *s, int level, int method, int window_bits, int mem_level, int strategy,
                           const char *version, int size);
int lift_win_deflateEnd(lift_lp64_z_stream *s);
std::uint64_t lift_win_crc32(std::uint64_t crc, const unsigned char *buf, unsigned len);
std::uint64_t lift_win_adler32(std::uint64_t adler, const unsigned char *buf, unsigned len);
}
