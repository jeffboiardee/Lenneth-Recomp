// DRI (restart interval) segment parser, ported from libjpeg read_markers
// (0x98755c, case 0x987844). The four payload bytes are the length field
// followed by the big-endian restart interval.

#include <cstddef>
#include <cstdint>

// Returns 0 on success, or -1 if the length field is not 4 (the decompile
// reports msg_code 0xc in that case).
int jpeg_parse_dri(const uint8_t payload[4], uint16_t* restart_interval) {
  uint16_t length = (uint16_t)((payload[0] << 8) | payload[1]);
  *restart_interval = (uint16_t)((payload[2] << 8) | payload[3]);
  return length == 4 ? 0 : -1;
}
