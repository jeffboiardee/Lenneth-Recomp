// 8-bit DQT table parser, ported from libjpeg read_markers (0x98755c, DQT case).
// Callers pass the bytes that follow the table's Pq/Tq header byte.

#include <cstddef>
#include <cstdint>

#include "jpeg_natural_order_tables.inc"

namespace {

// Reduced-size tables exist only for these coefficient counts.
int ReducedIndexFor(size_t count) {
  switch (count) {
    case 4: return 0;
    case 9: return 1;
    case 16: return 2;
    case 25: return 3;
    case 36: return 4;
    case 49: return 5;
    default: return -1;
  }
}

}  // namespace

// Returns the number of payload bytes consumed, or 0 on error.
// `available` must be at least 1 when the table has a full 64 entries.
size_t jpeg_parse_dqt_8bit(const uint8_t* payload, size_t available,
                           uint16_t out[64]) {
  if (available >= 64) {
    for (int k = 0; k < 64; ++k) {
      out[kNaturalOrderBase[k]] = payload[k];
    }
    return 64;
  }

  int index = ReducedIndexFor(available);
  if (index < 0) {
    return 0;
  }

  // The decompile fills the whole table with 1 before the partial read.
  for (int i = 0; i < 64; ++i) {
    out[i] = 1;
  }
  for (size_t k = 0; k < available; ++k) {
    out[kNaturalOrderReduced[index][k]] = payload[k];
  }
  return available;
}
