// Checks the hand-ported libpng read-path helpers against hand-computed struct state. The libpng helpers they
// call are faked here, and the data image is a zeroed buffer with the default read callback slot filled in.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

// Same asm labels as lift/png_read_state.cpp, so the test links against the bound C symbols.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" void lift_c_png_set_read_fn(void *png, void *io_ptr, void *read_fn) LIFT_C_LABEL("png_set_read_fn");
extern "C" std::uint32_t lift_c_png_read_chunk_header(void *png) LIFT_C_LABEL("png_read_chunk_header");
extern "C" void lift_c_png_set_sPLT(void *png, void *info, const void *entries, unsigned long count)
    LIFT_C_LABEL("png_set_sPLT");
extern "C" void lift_c_png_free_jmpbuf(void *png) LIFT_C_LABEL("png_free_jmpbuf");

// Matches LIFT_DATA_IMAGE_LO in native_port/lift/data_image.h. The port reads the default read callback at
// vaddr 0xac2370 and the longjmp slot at 0xac0c80, so the image covers both.
static const std::uintptr_t kImageLo = 0x2d8820;
static unsigned char g_image[0x900000];
unsigned char *lift_data_base = g_image;

static std::vector<std::string> g_warnings;
static std::vector<std::string> g_app_errors;
static std::vector<std::string> g_reports;
static std::vector<void *> g_freed;
static unsigned char g_input[8];
static std::uint32_t g_checked_name = 0;
static std::uint32_t g_crc_reset_calls = 0;
static unsigned char g_crc_bytes[4];

extern "C" {
void png_read_data(void *, void *buf, std::size_t n) { std::memcpy(buf, g_input, n); }
std::uint32_t png_get_uint_31(void *, const unsigned char *buf) {
    return (std::uint32_t(buf[0]) << 24) | (std::uint32_t(buf[1]) << 16) | (std::uint32_t(buf[2]) << 8) | buf[3];
}
void png_reset_crc(void *) { ++g_crc_reset_calls; }
void png_calculate_crc(void *, const unsigned char *buf, std::size_t n) { std::memcpy(g_crc_bytes, buf, n); }
void png_check_chunk_name(void *, std::uint32_t name) { g_checked_name = name; }
void png_warning(void *, const char *msg) { g_warnings.emplace_back(msg); }
void png_app_error(void *, const char *msg) { g_app_errors.emplace_back(msg); }
void png_chunk_report(void *, const char *msg, int) { g_reports.emplace_back(msg); }
void *png_malloc_base(void *, std::size_t n) { return std::malloc(n); }
void *png_malloc_array(void *, int count, std::size_t size) { return std::calloc(std::size_t(count), size); }
void *png_realloc_array(void *, void *old, int old_count, unsigned long add_count, std::size_t size) {
    std::size_t total = std::size_t(old_count) + add_count;
    void *grown = std::calloc(total, size);
    if (old != nullptr && old_count > 0) std::memcpy(grown, old, std::size_t(old_count) * size);
    return grown;
}
void png_free(void *, void *ptr) {
    g_freed.push_back(ptr);
    std::free(ptr);
}
}

static int failures = 0;

static void check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}

template <typename T>
static T field(void *base, std::uintptr_t off) {
    T value;
    std::memcpy(&value, static_cast<unsigned char *>(base) + off, sizeof value);
    return value;
}

template <typename T>
static void set_field(void *base, std::uintptr_t off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

static void reset_fakes() {
    g_warnings.clear();
    g_app_errors.clear();
    g_reports.clear();
    g_freed.clear();
    g_checked_name = 0;
    g_crc_reset_calls = 0;
}

static void test_set_read_fn() {
    alignas(8) unsigned char png[0x400] = {};
    int io_token = 0;
    int read_token = 0;
    int write_token = 0;

    // A non-null callback is stored, and the io pointer is saved.
    lift_c_png_set_read_fn(png, &io_token, &read_token);
    check(field<void *>(png, 0x140) == &io_token, "set_read_fn stores io_ptr");
    check(field<void *>(png, 0x138) == &read_token, "set_read_fn stores read callback");
    check(g_warnings.empty(), "set_read_fn does not warn without a write callback");

    // A pre-existing write callback is cleared and triggers the warning.
    set_field<void *>(png, 0x130, &write_token);
    lift_c_png_set_read_fn(png, nullptr, &read_token);
    check(field<void *>(png, 0x130) == nullptr, "set_read_fn clears write callback");
    check(g_warnings.size() == 1, "set_read_fn warns when both callbacks were set");

    // A null callback takes the default from the data image at vaddr 0xac2370.
    const std::uint64_t default_fn = 0x1234;
    std::memcpy(g_image + (0xac2370 - kImageLo), &default_fn, sizeof default_fn);
    lift_c_png_set_read_fn(png, nullptr, nullptr);
    check(reinterpret_cast<std::uintptr_t>(field<void *>(png, 0x138)) == default_fn,
          "set_read_fn default callback comes from the data image");
}

static void test_read_chunk_header() {
    alignas(8) unsigned char png[0x600] = {};
    reset_fakes();
    const unsigned char header[8] = {0, 0, 0, 13, 'I', 'H', 'D', 'R'};
    std::memcpy(g_input, header, sizeof header);

    std::uint32_t length = lift_c_png_read_chunk_header(png);
    check(length == 13, "read_chunk_header returns the chunk length");
    check(field<std::uint32_t>(png, 0x250) == 0x49484452u, "read_chunk_header stores the IHDR name");
    check(g_checked_name == 0x49484452u, "read_chunk_header checks the chunk name");
    check(std::memcmp(g_crc_bytes, "IHDR", 4) == 0, "read_chunk_header feeds the name to the CRC");
    check(g_crc_reset_calls == 1, "read_chunk_header resets the CRC once");
    check(field<std::uint32_t>(png, 0x4e4) == 0x41, "read_chunk_header ends in state 0x41");
}

static void test_set_sPLT() {
    alignas(8) unsigned char info[0x200] = {};
    reset_fakes();

    // Each caller entry is a png_sPLT_t: name, depth at +8, entries at +0x10, count at +0x18.
    alignas(8) unsigned char src[3][0x20] = {};
    const char *first = "a";
    const char *last = "bc";
    unsigned char first_items[20];
    unsigned char last_items[10];
    for (int i = 0; i < 20; ++i) first_items[i] = static_cast<unsigned char>(i + 1);
    for (int i = 0; i < 10; ++i) last_items[i] = static_cast<unsigned char>(0x40 + i);

    set_field<const char *>(src[0], 0, first);
    set_field<unsigned char>(src[0], 8, 8);
    set_field<const void *>(src[0], 0x10, first_items);
    set_field<std::int32_t>(src[0], 0x18, 2);

    set_field<const char *>(src[1], 0, nullptr);  // invalid: no name, so it is reported and skipped
    set_field<const void *>(src[1], 0x10, first_items);
    set_field<std::int32_t>(src[1], 0x18, 2);

    set_field<const char *>(src[2], 0, last);
    set_field<unsigned char>(src[2], 8, 16);
    set_field<const void *>(src[2], 0x10, last_items);
    set_field<std::int32_t>(src[2], 0x18, 1);

    alignas(8) unsigned char png[0x10] = {};
    lift_c_png_set_sPLT(png, info, src, 3);
    check(g_app_errors.size() == 1, "set_sPLT reports the invalid entry once");
    check(field<std::int32_t>(info, 0x138) == 2, "set_sPLT stores the two valid entries");
    check((field<std::uint32_t>(info, 0x8) & 0x2000) != 0, "set_sPLT sets the sPLT flag");
    check((field<std::uint32_t>(info, 0x11c) & 0x20) != 0, "set_sPLT sets the valid bit");

    unsigned char *stored = static_cast<unsigned char *>(field<void *>(info, 0x130));
    check(std::strcmp(static_cast<const char *>(field<void *>(stored, 0)), "a") == 0, "set_sPLT copies the first name");
    check(field<unsigned char>(stored, 8) == 8, "set_sPLT copies the first depth");
    check(field<std::int32_t>(stored, 0x18) == 2, "set_sPLT copies the first entry count");
    check(std::memcmp(field<void *>(stored, 0x10), first_items, 20) == 0, "set_sPLT copies the first items");

    unsigned char *second = stored + 0x20;
    check(std::strcmp(static_cast<const char *>(field<void *>(second, 0)), "bc") == 0, "set_sPLT copies the second name");
    check(field<unsigned char>(second, 8) == 16, "set_sPLT copies the second depth");
    check(std::memcmp(field<void *>(second, 0x10), last_items, 10) == 0, "set_sPLT copies the second items");

    // A zero count is a no-op.
    reset_fakes();
    lift_c_png_set_sPLT(png, info, src, 0);
    check(field<std::int32_t>(info, 0x138) == 2, "set_sPLT with count 0 leaves the entries alone");
}

static void test_free_jmpbuf() {
    alignas(8) unsigned char png[0x200] = {};
    // Heap allocated because the fake png_free releases it.
    void *other = std::malloc(0x20);
    reset_fakes();

    set_field<void *>(png, 0x108, other);
    set_field<std::uint64_t>(png, 0x110, 1);
    lift_c_png_free_jmpbuf(png);
    check(g_freed.size() == 1 && g_freed[0] == other, "free_jmpbuf frees the saved pointer");
    check(field<std::uint64_t>(png, 0x100) == 0, "free_jmpbuf clears the longjmp slot");
    check(field<std::uint64_t>(png, 0x108) == 0, "free_jmpbuf clears the jump buffer pointer");
    check(field<std::uint64_t>(png, 0x110) == 0, "free_jmpbuf clears the set flag");

    // With no saved pointer, nothing is freed.
    reset_fakes();
    lift_c_png_free_jmpbuf(png);
    check(g_freed.empty(), "free_jmpbuf with no saved pointer frees nothing");
}

int main() {
    test_set_read_fn();
    test_read_chunk_header();
    test_set_sPLT();
    test_free_jmpbuf();
    if (failures == 0) std::printf("png_read_state_test: all checks passed\n");
    return failures == 0 ? 0 : 1;
}
