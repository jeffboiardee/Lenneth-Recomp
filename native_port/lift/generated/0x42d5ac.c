#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZN11CMenuOption13controlEnableEb @ 0x32d5ac
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x42d5ac(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_32d5ac(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (240))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[1] & 0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d5c0;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d5c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d5d0;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d5d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (256))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d5e0;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d5e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (264))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d5f0;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d5f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (272))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d600;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d600:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (280))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d610;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d610:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (288))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d620;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d620:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (296))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d630;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d630:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (304))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d640;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d640:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (312))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d650;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d650:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (320))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_32d660;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 1); }
L_32d660:;
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_32d5ac(0x32d5acUL, (void *)&asm_32d5ac);
