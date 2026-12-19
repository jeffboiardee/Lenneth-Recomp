// Checks the hand-ported png_read_start_row and png_read_finish_row with the libpng helpers faked. The Adam7 tables
// are written into a zeroed data image at their original vaddrs.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Same asm labels as lift/png_read_rows.cpp, so the test links against the bound C symbols.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" void lift_c_png_read_start_row(void *png) LIFT_C_LABEL("png_read_start_row");
extern "C" void lift_c_png_read_finish_row(void *png) LIFT_C_LABEL("png_read_finish_row");

// Matches LIFT_DATA_IMAGE_LO in native_port/lift/data_image.h.
static const std::uintptr_t kImageLo = 0x2d8820;
static unsigned char g_image[0x900000];
unsigned char *lift_data_base = g_image;

static int g_zstream_calls = 0;
static int g_idat_calls = 0;
static int g_error_calls = 0;
static int g_zstream_error_calls = 0;
static int g_chunk_warning_calls = 0;
// Status returned by inflateInit2_. Zero is success.
static int g_zstream_status = 0;

static int g_failures = 0;
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                        \
        }                                                                        \
    } while (0)

extern "C" {
void png_init_read_transformations(void *) {}
void png_read_finish_IDAT(void *) { ++g_idat_calls; }
void *png_malloc(void *, std::size_t) { return std::calloc(1, 1 << 16); }
void *png_calloc(void *, std::size_t) { return std::calloc(1, 1 << 16); }
void png_free(void *, void *ptr) { std::free(ptr); }
void png_error(void *, const char *) { ++g_error_calls; }
void png_safecat(char *buffer, std::size_t bufsize, std::size_t pos, const char *add) {
    std::strncat(buffer + pos, add, bufsize - pos - 1);
}
void png_chunk_warning(void *, const char *) { ++g_chunk_warning_calls; }
void png_zstream_error(void *, int) { ++g_zstream_error_calls; }
int inflateInit2_(void *, unsigned int, const char *, int) {
    ++g_zstream_calls;
    return g_zstream_status;
}
unsigned long inflateReset2(void *, unsigned int) { return 0; }
}


// png_struct field offsets, as used by png_read_rows.cpp.
enum : std::size_t {
    kFlags = 0x16c,
    kWidth = 0x230,
    kHeight = 0x234,
    kPassRows = 0x238,
    kPassWidth = 0x248,
    kRowIndex = 0x24c,
    kInterlaced = 0x2ac,
    kPass = 0x2ad,
    kColorType = 0x2af,
    kBitDepth = 0x2b0,
    kPixDepthIn = 0x2b2,
    kRowBufSize = 0x4c8,
};

static unsigned char g_png[0x600];

static void reset_png() {
    std::memset(g_png, 0, sizeof g_png);
    // Finish row clears the aligned row buffer, which start row normally sets up.
    *reinterpret_cast<void **>(g_png + 0x258) = std::calloc(1, 4096);
    g_zstream_calls = 0;
    g_idat_calls = 0;
    g_error_calls = 0;
    g_zstream_error_calls = 0;
    g_chunk_warning_calls = 0;
    g_zstream_status = 0;
}

template <typename T>
static T &at(std::size_t off) {
    return *reinterpret_cast<T *>(g_png + off);
}

static void put_table(std::uintptr_t vaddr, const unsigned char *vals, int n) {
    for (int i = 0; i < n; ++i) g_image[vaddr - kImageLo + i] = vals[i];
}

// Adam7 tables, indexed by pass (0..6). Values were read from the data image.
static void fill_adam7_tables() {
    static const unsigned char col_inc[] = {8, 8, 4, 4, 2, 2, 1};
    static const unsigned char col_off[] = {0, 4, 0, 2, 0, 1, 0};
    static const unsigned char row_inc[] = {8, 8, 8, 4, 4, 2, 2};
    static const unsigned char row_off[] = {0, 0, 4, 0, 2, 0, 1};
    put_table(0x966f70, col_inc, 7);
    put_table(0x966f80, col_off, 7);
    put_table(0x966f90, row_inc, 7);
    put_table(0x966fa0, row_off, 7);
    put_table(0x966fb0, col_inc, 7);
    put_table(0x966fc0, col_off, 7);
}

int main() {
    fill_adam7_tables();

    // Non-interlaced, 5x7, 3-byte pixels: 5 pixels per row, 7 rows, row buffer 1 + 3 + 49 = 53 bytes.
    reset_png();
    at<std::int32_t>(kWidth) = 5;
    at<std::int32_t>(kHeight) = 7;
    at<std::uint8_t>(kPixDepthIn) = 3;
    at<std::uint8_t>(kBitDepth) = 8;
    lift_c_png_read_start_row(g_png);
    CHECK(at<std::uint32_t>(kPassRows) == 7);
    CHECK(at<std::uint32_t>(kPassWidth) == 5);
    CHECK(at<std::uint64_t>(kRowBufSize) == 53);
    CHECK(g_zstream_calls == 1);
    CHECK((at<std::uint32_t>(0x168) & 0x40) != 0);
    CHECK(at<std::uint32_t>(0x170) == 0x49444154);
    CHECK(at<std::uint64_t>(0x258) % 16 == 0);
    CHECK(at<std::uint64_t>(0x260) % 16 == 0);
    CHECK(g_error_calls == 0);

    // A nonzero zlib status raises the libpng error and leaves the pending tag unset.
    reset_png();
    g_zstream_status = -2;
    at<std::int32_t>(kWidth) = 5;
    at<std::int32_t>(kHeight) = 7;
    at<std::uint8_t>(kPixDepthIn) = 3;
    at<std::uint8_t>(kBitDepth) = 8;
    lift_c_png_read_start_row(g_png);
    CHECK(g_zstream_error_calls == 1);
    CHECK(g_error_calls == 1);
    CHECK(at<std::uint32_t>(0x170) == 0);

    // Adam7 pass 0 for a 5x7 image: one row and one column.
    reset_png();
    at<std::int32_t>(kWidth) = 5;
    at<std::int32_t>(kHeight) = 7;
    at<std::uint8_t>(kPixDepthIn) = 8;
    at<std::uint8_t>(kBitDepth) = 8;
    at<std::uint8_t>(kInterlaced) = 1;
    at<std::uint8_t>(kPass) = 0;
    lift_c_png_read_start_row(g_png);
    CHECK(at<std::uint32_t>(kPassRows) == 1);
    CHECK(at<std::uint32_t>(kPassWidth) == 1);

    // Finish row after pass 0 of a 5x7 image: moves to pass 1 (one pixel wide, one row high), no IDAT yet.
    reset_png();
    at<std::int32_t>(kWidth) = 5;
    at<std::int32_t>(kHeight) = 7;
    at<std::uint8_t>(kInterlaced) = 1;
    at<std::uint8_t>(kPass) = 0;
    at<std::uint32_t>(kPassRows) = 1;
    at<std::uint32_t>(kRowIndex) = 0;
    lift_c_png_read_finish_row(g_png);
    CHECK(at<std::uint8_t>(kPass) == 1);
    CHECK(at<std::uint32_t>(kPassWidth) == 1);
    CHECK(at<std::uint32_t>(kPassRows) == 1);
    CHECK(g_idat_calls == 0);

    // 1x1 interlaced image: passes 1 through 6 have no pixels, so finishing pass 0 reaches pass 7 and IDAT runs once.
    reset_png();
    at<std::int32_t>(kWidth) = 1;
    at<std::int32_t>(kHeight) = 1;
    at<std::uint8_t>(kInterlaced) = 1;
    at<std::uint8_t>(kPass) = 0;
    at<std::uint32_t>(kPassRows) = 1;
    at<std::uint32_t>(kRowIndex) = 0;
    lift_c_png_read_finish_row(g_png);
    CHECK(at<std::uint8_t>(kPass) == 7);
    CHECK(g_idat_calls == 1);

    // Non-interlaced 7-row image: row 6 is the last, so the first finish call does nothing and the seventh finishes it.
    reset_png();
    at<std::int32_t>(kWidth) = 5;
    at<std::int32_t>(kHeight) = 7;
    at<std::uint32_t>(kPassRows) = 7;
    at<std::uint32_t>(kRowIndex) = 5;
    lift_c_png_read_finish_row(g_png);
    CHECK(g_idat_calls == 0);
    lift_c_png_read_finish_row(g_png);
    CHECK(g_idat_calls == 1);

    if (g_failures == 0) {
        std::printf("png_read_rows_test: all checks passed\n");
        return 0;
    }
    std::fprintf(stderr, "png_read_rows_test: %d failure(s)\n", g_failures);
    return 1;
}
