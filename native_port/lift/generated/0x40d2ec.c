#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_ @ 0x30d2ec
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x40d2ec(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_30d2ec(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x1000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (24))), &t, 1); }
  if (fz) goto L_30d3a8;
  x[10] = (uint32_t)(0x1ULL);
  goto L_30d320;
L_30d304:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (24))), &t, 1); }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[1] = x[8];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 1); }
  if (fz) goto L_30d3a8;
L_30d320:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_30d3a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30d34c;
  if (x[11] == 0) goto L_30d3ac;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11] + (24)), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (24);
  if ((uint32_t)x[12] == 0) goto L_30d304;
  goto L_30d3ac;
L_30d34c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_30d35c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11] + (24)), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (24);
  if ((uint32_t)x[12] == 0) goto L_30d304;
L_30d35c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30d440;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (8))), &t, 8); }
  if (x[11] == 0) goto L_30d380;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
L_30d380:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[8] = (uint64_t)t; }
  goto L_30d444;
L_30d3a8:;
  return x[0];
L_30d3ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30d3c0;
  x[1] = x[9];
  goto L_30d3f8;
L_30d3c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  if (x[10] == 0) goto L_30d3d4;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
L_30d3d4:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[1] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[8] = (uint64_t)t; }
L_30d3f8:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[1] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (8))), &t, 8); }
  if (x[10] == 0) goto L_30d418;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
L_30d418:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  return x[0];
L_30d440:;
  x[10] = x[9];
L_30d444:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  if (x[10] == 0) goto L_30d464;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
L_30d464:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_30d2ec(0x30d2ecUL, (void *)&asm_30d2ec);
