#include <algorithm>
#include <cstdint>

#include "native_port/lift/fn_table.h"

// Hand port of FUN_004b7b2c (ELF 0x3b7b2c): the inlined std::sort that ChFontTable::addWidthPreEx runs once over the
// corner-name table (12-byte {key, a, b} records from 0xaf5a38 to cornerNameTable at 0xaf5f00), ordered by key. The
// decompile is an unrecoverable jump table (analysis/font_res2_decomp/0x4b7b2c.c), so the sort is written directly.

namespace {

struct CornerRecord {
    std::uint32_t key;
    std::uint32_t a;
    std::uint32_t b;
};

}  // namespace

// The lifted caller (generated/0x4b7388.c) is declared with this signature by TYPED_SIGNATURE_OVERRIDES.
extern "C" void FUN_004b7b2c(unsigned int *begin, unsigned int *end) {
    std::sort(reinterpret_cast<CornerRecord *>(begin), reinterpret_cast<CornerRecord *>(end),
              [](const CornerRecord &x, const CornerRecord &y) { return x.key < y.key; });
}

static lift_fn_register lift_reg_sort_corner_records(0x3b7b2cUL, reinterpret_cast<void *>(&FUN_004b7b2c));
