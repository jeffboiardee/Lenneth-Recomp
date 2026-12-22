// Standalone runner for the game's CDecompress::DecodeSub (vaddr 0x3fec8c) and its two decoders, DecodeLZOnly
// (0x3feda4) and DecodeLZRun (0x3ff468). It reuses the instruction-by-instruction translations in
// native_port/lift/generated/ (0x4fec8c.c, 0x4feda4.c, 0x4ff468.c); build.sh pastes their translated bodies in
// below with only the lift runtime they need: the read-only jump tables (read from libMyGame.so) and zlib's
// uncompress (0x8bf6f4).
//
// Usage: decomp_tool <libMyGame.so>  then on stdin lines "<file> <offset>"; for each, writes to stdout a
// 4-byte little-endian size followed by the decoded bytes (size 0xffffffff = failed).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <zlib.h>

static std::vector<unsigned char> g_so;
#define LIFT_DATA_AT(a) (g_so[(unsigned long)(a)])
extern "C" uint64_t lift_x8_pass;
extern "C" uint64_t lift_sp_pass;
uint64_t lift_x8_pass = 0;
uint64_t lift_sp_pass = 0;
extern "C" void lift_delete(void *p) { free(p); }
void lift_ostringstream_reset(uint64_t) {}
void lift_ostringstream_put_int(uint64_t, int) {}
void lift_ostringstream_str(uint64_t, void *) {}
template <class T, class... A> T lift_call_args(unsigned long addr, A... a);

// BODIES
