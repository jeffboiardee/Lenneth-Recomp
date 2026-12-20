#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

// Hand port of pspAt3SetDecodeBuf(int ch, short *buf, unsigned size, unsigned count) (ELF 0x4c9490): asm2c stops on its
// NEON-vectorised loop. Sets up decoder slot ch (0..3) of the 0xb8-byte slot array at 0xc50898:
//   +0x00 = 2, +0x48 = buf, +0x80 = count, +0x84 = 0, +0x88 = 0, +0x8c = size,
//   +0x50 + 8i = buf + size * i (bytes, 32-bit offset), +0xa0 + 4i = 0 for i < count, then sets bit 0 of +0x04.
namespace {
constexpr unsigned long kSlots = 0xc50898UL;
constexpr unsigned long kSlotSize = 0xb8;

template <typename T>
void wr(unsigned char *p, unsigned long off, T v) {
    std::memcpy(p + off, &v, sizeof v);
}

void psp_at3_set_decode_buf(std::int32_t ch, std::uint64_t buf, std::uint32_t size, std::uint32_t count) {
    if (static_cast<std::uint32_t>(ch) > 3) return;
    unsigned char *e = &LIFT_DATA_AT(kSlots) + static_cast<std::size_t>(ch) * kSlotSize;
    wr<std::int32_t>(e, 0x00, 2);
    wr<std::uint64_t>(e, 0x48, buf);
    wr<std::uint32_t>(e, 0x80, count);
    wr<std::uint32_t>(e, 0x84, 0);
    wr<std::uint32_t>(e, 0x88, 0);
    wr<std::uint32_t>(e, 0x8c, size);
    std::uint32_t off = 0;
    for (std::uint32_t i = 0; i < count; ++i, off += size) {
        wr<std::uint64_t>(e, 0x50 + 8ul * i, buf + off);
        wr<std::uint32_t>(e, 0xa0 + 4ul * i, 0);
    }
    std::uint32_t flags;
    std::memcpy(&flags, e + 4, 4);
    wr<std::uint32_t>(e, 0x04, flags | 1u);
}
}  // namespace

static lift_fn_register lift_reg_psp_at3_set_decode_buf(0x4c9490UL, reinterpret_cast<void *>(&psp_at3_set_decode_buf));
