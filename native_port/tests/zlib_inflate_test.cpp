// Checks the lifted zlib 1.2.8 inflate against a stream produced by zlib.compress at level 6.
// Only the lifted objects are linked, so these calls reach the lifted definitions.
#include <zlib.h>

#include "native_port/lift/data_image.h"

#include <cstdio>
#include <cstring>
#include <string>

extern "C" {
int inflateInit_(z_streamp strm, const char *version, int stream_size);
int inflate(z_streamp strm, int flush);
int inflateEnd(z_streamp strm);
}

namespace {

const unsigned char kStream[] = {
    0x78, 0x9c, 0x2b, 0x4b, 0xcc, 0xc9, 0xae, 0x2c, 0xca, 0x4c, 0x55, 0x28, 0x28, 0xca, 0x4f, 0xcb,
    0xcc, 0x49, 0x55, 0xa8, 0xca, 0xc9, 0x4c, 0x52, 0x48, 0xce, 0x48, 0x4d, 0xce, 0x56, 0x28, 0x1b,
    0x95, 0x1b, 0x95, 0x1b, 0x95, 0x1b, 0x95, 0xa3, 0x40, 0x0e, 0x00, 0x51, 0xb5, 0xa5, 0x28,
};

std::string Expected() {
    std::string s;
    for (int i = 0; i < 40; ++i) s += "valkyrie profile zlib check ";
    return s;
}

// Decodes kStream into out, handing the lifted inflate at most chunk output bytes per call.
int DecodeChunked(const unsigned char *in, size_t in_len, size_t chunk, std::string *out) {
    z_stream strm;
    std::memset(&strm, 0, sizeof(strm));
    if (inflateInit_(&strm, ZLIB_VERSION, (int)sizeof(z_stream)) != Z_OK) return -100;
    strm.next_in = const_cast<unsigned char *>(in);
    strm.avail_in = (uInt)in_len;
    unsigned char buf[64];
    int ret = Z_OK;
    while (ret != Z_STREAM_END) {
        strm.next_out = buf;
        strm.avail_out = (uInt)chunk;
        ret = inflate(&strm, Z_NO_FLUSH);
        if (ret != Z_OK && ret != Z_STREAM_END) break;
        out->append(reinterpret_cast<char *>(buf), chunk - strm.avail_out);
    }
    inflateEnd(&strm);
    return ret;
}

int failures = 0;

void Check(bool ok, const char *what) {
    std::printf("%s: %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++failures;
}

}  // namespace

int main(int argc, char **argv) {
    // The lifted inflate reads its tables from the data image, so the test needs the image built by build_data_image.py.
    if (argc < 2 || lift_data_load(argv[1]) != 0) {
        std::fprintf(stderr, "usage: zlib_inflate_test <libmygame_image.bin>\n");
        return 2;
    }
    const std::string expected = Expected();
    const size_t in_len = sizeof(kStream);

    std::string whole;
    int ret = DecodeChunked(kStream, in_len, 64, &whole);
    Check(ret == Z_STREAM_END && whole == expected, "single stream decodes to the original bytes");

    std::string small;
    ret = DecodeChunked(kStream, in_len, 7, &small);
    Check(ret == Z_STREAM_END && small == expected, "7-byte output window resumes correctly");

    unsigned char corrupt[sizeof(kStream)];
    std::memcpy(corrupt, kStream, in_len);
    corrupt[in_len / 2] ^= 0xff;
    std::string bad;
    ret = DecodeChunked(corrupt, in_len, 64, &bad);
    Check(ret == Z_DATA_ERROR, "corrupted stream reports Z_DATA_ERROR");

    std::printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
