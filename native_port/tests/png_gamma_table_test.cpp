// Checks the hand-ported png_build_gamma_table with a fake png_struct. Math helpers come from png_math.cpp.

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" {
void png_build_gamma_table(void *png, int bit_depth);
}

namespace {

constexpr std::size_t kStructSize = 0x600;

int g_failures = 0;
int g_destroy_calls = 0;
int g_warn_calls = 0;

#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                              \
        }                                                              \
    } while (0)

template <typename T>
T &at(unsigned char *png, std::uintptr_t off) {
    return *reinterpret_cast<T *>(png + off);
}

}  // namespace

extern "C" {
void *png_malloc_base(void *, std::size_t n) { return std::calloc(1, n); }
void *png_calloc(void *, std::size_t n) { return std::calloc(1, n); }
void png_destroy_gamma_table(void *) { ++g_destroy_calls; }
void png_warning(void *, const char *) { ++g_warn_calls; }
bool png_gamma_significant(int gamma) { return gamma != 100000 && gamma > 0; }
}

static void reset(unsigned char *png) {
    std::memset(png, 0, kStructSize);
    g_destroy_calls = 0;
    g_warn_calls = 0;
}

static void test_gate_destroys_existing_tables() {
    unsigned char png[kStructSize];
    reset(png);
    at<void *>(png, 0x2f0) = std::calloc(1, 0x100);
    png_build_gamma_table(png, 8);
    CHECK(g_destroy_calls == 1);
    CHECK(g_warn_calls == 1);
}

static void test_8bit_identity_without_gamma() {
    unsigned char png[kStructSize];
    reset(png);
    png_build_gamma_table(png, 8);
    auto *table = at<std::uint8_t *>(png, 0x2f0);
    CHECK(table != nullptr);
    bool identity = true;
    for (unsigned i = 0; i < 256; ++i) identity = identity && table[i] == i;
    CHECK(identity);
    CHECK(at<void *>(png, 0x308) == nullptr);
    CHECK(at<void *>(png, 0x300) == nullptr);
}

static void test_8bit_corrected_curve_is_monotone() {
    unsigned char png[kStructSize];
    reset(png);
    at<int>(png, 0x2ec) = 45455;  // screen gamma
    at<int>(png, 0x510) = 100000;  // file gamma
    png_build_gamma_table(png, 8);
    auto *table = at<std::uint8_t *>(png, 0x2f0);
    CHECK(table != nullptr);
    CHECK(table[0] == 0);
    CHECK(table[255] == 255);
    bool monotone = true;
    for (unsigned i = 1; i < 256; ++i) monotone = monotone && table[i] >= table[i - 1];
    CHECK(monotone);
}

static void test_8bit_rebuild_tails_present_when_flagged() {
    unsigned char png[kStructSize];
    reset(png);
    at<std::uint32_t>(png, 0x16c) = 0x80;  // inside 0x600080
    at<int>(png, 0x510) = 100000;
    png_build_gamma_table(png, 8);
    CHECK(at<void *>(png, 0x2f0) != nullptr);
    CHECK(at<void *>(png, 0x308) != nullptr);
    CHECK(at<void *>(png, 0x300) != nullptr);
}

static void test_16bit_shift_from_sigbits() {
    unsigned char png[kStructSize];
    reset(png);
    at<std::uint8_t>(png, 0x323) = 8;  // sigbits, so shift = 16 - 8 = 8
    png_build_gamma_table(png, 16);
    CHECK(at<std::uint32_t>(png, 0x2e8) == 8);
    // With shift 8 there is one sub-table of 256 entries, and the non-significant
    // formula gives sub[0] = 0 and sub[255] = 65535.
    auto **tables = at<std::uint16_t **>(png, 0x2f8);
    CHECK(tables != nullptr);
    CHECK(tables[0][0] == 0);
    CHECK(tables[0][255] == 65535);
}

// Wide flags with a small significant-bit count select shift 5 and the inverted (mode B) sub-table build.
// Output index out maps to tables[out & 7][out >> 3], so the sequence must be non-decreasing.
static void test_16bit_wide_mode_inverts_curve() {
    unsigned char png[kStructSize];
    reset(png);
    at<std::uint32_t>(png, 0x16c) = 0x400;
    at<std::uint8_t>(png, 0x323) = 12;  // 16 - 12 = 4 < 5, so shift = 5
    png_build_gamma_table(png, 16);
    CHECK(at<std::uint32_t>(png, 0x2e8) == 5);
    auto **tables = at<std::uint16_t **>(png, 0x2f8);
    CHECK(tables != nullptr);
    bool all_present = true;
    for (unsigned i = 0; i < 8; ++i) all_present = all_present && tables[i] != nullptr;
    CHECK(all_present);
    bool monotone = true;
    for (unsigned out = 1; out < 8 * 256; ++out) {
        monotone = monotone && tables[out & 7][out >> 3] >= tables[(out - 1) & 7][(out - 1) >> 3];
    }
    CHECK(monotone);
    CHECK(tables[7][255] == 0xffff);
}

int main() {
    test_gate_destroys_existing_tables();
    test_8bit_identity_without_gamma();
    test_8bit_corrected_curve_is_monotone();
    test_8bit_rebuild_tails_present_when_flagged();
    test_16bit_shift_from_sigbits();
    test_16bit_wide_mode_inverts_curve();
    if (g_failures == 0) std::printf("png_gamma_table_test: all checks passed\n");
    return g_failures == 0 ? 0 : 1;
}
