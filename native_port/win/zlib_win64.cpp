#include "native_port/win/zlib_win64.h"

#include <zlib.h>

#include <new>

namespace {

// Copies the caller's fields in, runs f on the host stream, and copies the results out. The guest's custom allocators
// are not used: they are guest code, and only ever malloc / free wrappers.
template <class F> int run(lift_lp64_z_stream *s, F f) {
    if (s == nullptr || s->state == nullptr) return Z_STREAM_ERROR;
    auto *h = static_cast<z_stream *>(s->state);
    h->next_in = const_cast<Bytef *>(s->next_in);
    h->avail_in = s->avail_in;
    h->next_out = s->next_out;
    h->avail_out = s->avail_out;
    const unsigned in0 = h->avail_in, out0 = h->avail_out;
    const uLong tin = h->total_in, tout = h->total_out;
    const int rc = f(h);
    s->next_in = h->next_in;
    s->avail_in = h->avail_in;
    s->next_out = h->next_out;
    s->avail_out = h->avail_out;
    if (h->total_in < tin || h->total_out < tout) {  // reset
        s->total_in = h->total_in;
        s->total_out = h->total_out;
    } else {
        s->total_in += in0 - h->avail_in;
        s->total_out += out0 - h->avail_out;
    }
    s->msg = h->msg;
    s->data_type = h->data_type;
    s->adler = h->adler;
    return rc;
}

template <class F> int init(lift_lp64_z_stream *s, F f) {
    if (s == nullptr) return Z_STREAM_ERROR;
    auto *h = new (std::nothrow) z_stream{};
    if (h == nullptr) return Z_MEM_ERROR;
    s->state = h;
    s->total_in = s->total_out = 0;
    const int rc = run(s, f);
    if (rc != Z_OK) {
        delete h;
        s->state = nullptr;
    }
    return rc;
}

template <class F> int end(lift_lp64_z_stream *s, F f) {
    if (s == nullptr || s->state == nullptr) return Z_STREAM_ERROR;
    auto *h = static_cast<z_stream *>(s->state);
    const int rc = f(h);
    delete h;
    s->state = nullptr;
    return rc;
}

template <class F> int reset(lift_lp64_z_stream *s, F f) {
    const int rc = run(s, f);
    if (rc == Z_OK) s->total_in = s->total_out = 0;
    return rc;
}

}  // namespace

extern "C" {
int lift_win_uncompress(unsigned char *dest, std::uint64_t *dest_len, const unsigned char *src, std::uint64_t src_len) {
    uLongf n = static_cast<uLongf>(*dest_len);
    const int rc = uncompress(dest, &n, src, static_cast<uLong>(src_len));
    *dest_len = n;
    return rc;
}
int lift_win_inflate(lift_lp64_z_stream *s, int flush) { return run(s, [&](z_stream *h) { return inflate(h, flush); }); }
int lift_win_inflateInit_(lift_lp64_z_stream *s, const char *, int) { return init(s, [](z_stream *h) { return inflateInit(h); }); }
int lift_win_inflateInit2_(lift_lp64_z_stream *s, int bits, const char *, int) {
    return init(s, [&](z_stream *h) { return inflateInit2(h, bits); });
}
int lift_win_inflateEnd(lift_lp64_z_stream *s) { return end(s, [](z_stream *h) { return inflateEnd(h); }); }
int lift_win_inflateReset(lift_lp64_z_stream *s) { return reset(s, [](z_stream *h) { return inflateReset(h); }); }
int lift_win_inflateReset2(lift_lp64_z_stream *s, int bits) { return reset(s, [&](z_stream *h) { return inflateReset2(h, bits); }); }
int lift_win_inflateResetKeep(lift_lp64_z_stream *s) { return reset(s, [](z_stream *h) { return inflateReset(h); }); }
int lift_win_inflateSetDictionary(lift_lp64_z_stream *s, const unsigned char *dict, unsigned len) {
    return run(s, [&](z_stream *h) { return inflateSetDictionary(h, dict, len); });
}
// gz_header holds a uLong as well; the game never asks for it.
int lift_win_inflateGetHeader(lift_lp64_z_stream *, void *) { return Z_STREAM_ERROR; }
int lift_win_deflate(lift_lp64_z_stream *s, int flush) { return run(s, [&](z_stream *h) { return deflate(h, flush); }); }
int lift_win_deflateInit_(lift_lp64_z_stream *s, int level, const char *, int) {
    return init(s, [&](z_stream *h) { return deflateInit(h, level); });
}
int lift_win_deflateInit2_(lift_lp64_z_stream *s, int level, int method, int bits, int mem, int strategy, const char *, int) {
    return init(s, [&](z_stream *h) { return deflateInit2(h, level, method, bits, mem, strategy); });
}
int lift_win_deflateEnd(lift_lp64_z_stream *s) { return end(s, [](z_stream *h) { return deflateEnd(h); }); }
std::uint64_t lift_win_crc32(std::uint64_t crc, const unsigned char *buf, unsigned len) {
    return crc32(static_cast<uLong>(crc), buf, len);
}
std::uint64_t lift_win_adler32(std::uint64_t adler, const unsigned char *buf, unsigned len) {
    return adler32(static_cast<uLong>(adler), buf, len);
}
}
