// Calls the seven generated libpng NEON row filters through the function table, which is how the
// png_struct filter slots reach them, and checks each against the scalar PNG filter rules.
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

int failures = 0;

enum Kind { kUp, kSub, kAvg, kPaeth };

uint8_t paeth_predictor(int a, int b, int c) {
    int p = a + b - c;
    int pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
    if (pa <= pb && pa <= pc) return static_cast<uint8_t>(a);
    if (pb <= pc) return static_cast<uint8_t>(b);
    return static_cast<uint8_t>(c);
}

// Reconstructs one row from its filtered bytes. prior is the previous reconstructed row, or null.
void reference(Kind kind, int bpp, const std::vector<uint8_t> &raw, const std::vector<uint8_t> *prior,
               std::vector<uint8_t> &out) {
    for (size_t i = 0; i < out.size(); i++) {
        int left = i >= static_cast<size_t>(bpp) ? out[i - bpp] : 0;
        int up = prior ? (*prior)[i] : 0;
        int upleft = (prior && i >= static_cast<size_t>(bpp)) ? (*prior)[i - bpp] : 0;
        int pred = 0;
        switch (kind) {
            case kUp: pred = up; break;
            case kSub: pred = left; break;
            case kAvg: pred = (left + up) / 2; break;
            case kPaeth: pred = paeth_predictor(left, up, upleft); break;
        }
        out[i] = static_cast<uint8_t>(raw[i] + pred);
    }
}

void check_filter(const char *name, unsigned long vaddr, Kind kind, int bpp, size_t len) {
    bool has_prior = kind != kSub;
    // The NEON bodies read up to 16 bytes past the row and store one byte past it, so the row
    // buffers carry padding as they do in libpng, which allocates rowbytes + 48.
    const size_t kPadding = 48;
    std::vector<uint8_t> raw(len + kPadding), prior(len + kPadding), got, want(len);
    uint32_t seed = static_cast<uint32_t>(vaddr) * 2654435761u + static_cast<uint32_t>(len);
    auto next = [&seed]() {
        seed = seed * 1664525u + 1013904223u;
        return static_cast<uint8_t>(seed >> 24);
    };
    for (size_t i = 0; i < len; i++) {
        raw[i] = next();
        prior[i] = next();
    }

    reference(kind, bpp, raw, has_prior ? &prior : nullptr, want);

    // Only param_1 + 8 (the row byte count) is read from the png argument.
    long png[2] = {0, static_cast<long>(len)};
    got = raw;
    void *fn = lift_resolve(vaddr);
    if (has_prior) {
        reinterpret_cast<void (*)(long, void *, void *)>(fn)(reinterpret_cast<long>(png), got.data(), prior.data());
    } else {
        reinterpret_cast<void (*)(long, void *)>(fn)(reinterpret_cast<long>(png), got.data());
    }

    std::vector<uint8_t> row(got.begin(), got.begin() + len);
    if (row != want) {
        size_t first = 0;
        while (row[first] == want[first]) first++;
        std::printf("FAIL %s len=%zu first_mismatch=%zu got=%02x want=%02x\n", name, len, first, row[first], want[first]);
        failures++;
    }
}

}  // namespace

// Hand-computed 4-byte lanes: counts +2, -2, 0, +1 applied to 3, -8, 5, 0x20000000.
void check_sshl() {
    lift_vreg a = {}, counts = {};
    const int32_t values[4] = {3, -8, 5, 0x20000000};
    const int8_t shifts[4] = {2, -2, 0, 1};
    for (int lane = 0; lane < 4; lane++) {
        LIFT_LANE(a, lane * 4, 4) = static_cast<uint32_t>(values[lane]);
        LIFT_LANE(counts, lane * 4, 1) = static_cast<uint8_t>(shifts[lane]);
    }
    lift_vreg got = NEON_sshl(a, counts, 4);
    const int32_t want[4] = {12, -2, 5, 0x40000000};
    for (int lane = 0; lane < 4; lane++) {
        if (static_cast<int32_t>(LIFT_LANE(got, lane * 4, 4)) != want[lane]) {
            std::printf("FAIL sshl lane=%d got=%d want=%d\n", lane, static_cast<int32_t>(LIFT_LANE(got, lane * 4, 4)), want[lane]);
            failures++;
        }
    }
}

int main() {
    for (size_t len : {size_t{48}, size_t{96}}) {
        check_filter("png_read_filter_row_up_neon", 0x87b010, kUp, 1, len);
        check_filter("png_read_filter_row_sub3_neon", 0x87b03c, kSub, 3, len);
        check_filter("png_read_filter_row_avg3_neon", 0x87b138, kAvg, 3, len);
        check_filter("png_read_filter_row_paeth3_neon", 0x87b2a4, kPaeth, 3, len);
        check_filter("png_read_filter_row_sub4_neon", 0x87b0ac, kSub, 4, len);
        check_filter("png_read_filter_row_avg4_neon", 0x87b1d8, kAvg, 4, len);
        check_filter("png_read_filter_row_paeth4_neon", 0x87b410, kPaeth, 4, len);
    }
    check_sshl();
    if (failures) {
        std::printf("%d NEON filter check(s) failed\n", failures);
        return 1;
    }
    std::printf("png_neon_filters_test: all checks passed\n");
    return 0;
}
