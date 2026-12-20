#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdint>
#include <cstring>
// createClutTable @ 0x4f6c80
//
// XpPs1VRam::createClutTable() (vaddr 0x3f6c80), written from the disassembly: Ghidra's NEON recovery
// produced near-white colours for every entry. The original fills the 32768-entry uint table at
// 0xc26550 with the RGBA8888 colour of each PS1 BGR555 value, four lanes at a time:
//   c = (int)(r / 31.0f * 255.0f + 0.0f) | (int)(g / 31 * 255) << 8 | (int)(b / 31 * 255) << 16 | 0xff000000
// with r = i & 31, g = (i >> 5) & 31, b = (i >> 10) & 31, then stores 0 into entry 0 (transparent).
extern "C" void XpPs1VRam_createClutTable(void)
{
  unsigned char *table = &LIFT_DATA_AT(0xc26550);
  for (std::uint32_t i = 0; i < 0x8000; ++i) {
    const float r = static_cast<float>(i & 0x1f), g = static_cast<float>((i >> 5) & 0x1f),
                b = static_cast<float>((i >> 10) & 0x1f);
    const std::uint32_t r8 = static_cast<std::uint16_t>(static_cast<std::int32_t>(r / 31.0f * 255.0f + 0.0f));
    const std::uint32_t g8 = static_cast<std::uint16_t>(static_cast<std::int32_t>(g / 31.0f * 255.0f + 0.0f));
    const std::uint32_t b8 = static_cast<std::uint16_t>(static_cast<std::int32_t>(b / 31.0f * 255.0f + 0.0f));
    const std::uint32_t c = r8 | (g8 << 8) | (b8 << 16) | 0xff000000u;
    std::memcpy(table + i * 4, &c, 4);
  }
  const std::uint32_t zero = 0;
  std::memcpy(table, &zero, 4);
}
static lift_fn_register lift_reg_XpPs1VRam_createClutTable(0x3f6c80UL, (void *)static_cast<void (*)()>(&XpPs1VRam_createClutTable));
