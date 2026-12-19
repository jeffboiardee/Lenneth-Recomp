#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZNSt6__ndk16__treeINS_12__value_typeIN7cocos2d9Texture2D11PixelFormatEKNS3_15PixelFormatInfoEEENS_19__map_value_compareIS4_S7_NS_4lessIS4_EELb1EEENS_9allocatorIS7_EEE12__find_equalIS4_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS7_PNS_11__tree_nodeIS7_SH_EElEERPNS_15__tree_end_nodeISJ_EESK_RKT_ @ 0x785afc
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x885afc(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_785afc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x1000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  x[8] = x[0] + (8);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_785b18;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[4]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (28))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785b44;
L_785b18:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[10] = (uint64_t)t; }
  x[11] = x[1];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_785b90;
  if (x[10] == 0) goto L_785b68;
  x[9] = x[10];
L_785b34:;
  x[11] = x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_785b34;
  goto L_785b80;
L_785b44:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785bf8;
  x[3] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3] + (8)), 8); x[11] = (uint64_t)t; }
  x[3] = x[3] + (8);
  if (x[11] == 0) goto L_785c08;
L_785b58:;
  x[10] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  if (x[11] != 0) goto L_785b58;
  goto L_785c34;
L_785b68:;
  x[11] = x[1];
L_785b6c:;
  x[9] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_785b6c;
L_785b80:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (28))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[4]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785ba4;
L_785b90:;
  if (x[10] == 0) goto L_785bec;
  x[3] = x[11] + (8);
  x[0] = x[3];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[2]), &t, 8); }
  return x[0];
L_785ba4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_785cac;
  x[3] = x[0] + (8);
  goto L_785bb8;
L_785bb4:;
  x[10] = x[8];
L_785bb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785bd4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_785c50;
  x[3] = x[10];
  goto L_785bb4;
L_785bd4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785ca0;
  x[3] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3] + (8)), 8); x[8] = (uint64_t)t; }
  x[3] = x[3] + (8);
  if (x[8] != 0) goto L_785bb4;
  goto L_785ca0;
L_785bec:;
  x[0] = x[1];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[2]), &t, 8); }
  return x[0];
L_785bf8:;
  x[0] = x[3];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[2]), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[3]), &t, 8); }
  return x[0];
L_785c08:;
  x[11] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11] + (16)), 8); x[10] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_785c34;
L_785c1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  x[11] = x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11] + (16)), 8); x[10] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_785c1c;
L_785c34:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_785c48;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785c5c;
L_785c48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_785cb8;
L_785c50:;
  x[0] = x[10];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[2]), &t, 8); }
  return x[0];
L_785c5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_785cac;
  x[3] = x[0] + (8);
  goto L_785c70;
L_785c6c:;
  x[10] = x[8];
L_785c70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785c8c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_785c50;
  x[3] = x[10];
  goto L_785c6c;
L_785c8c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_785ca0;
  x[3] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3] + (8)), 8); x[8] = (uint64_t)t; }
  x[3] = x[3] + (8);
  if (x[8] != 0) goto L_785c6c;
L_785ca0:;
  x[0] = x[3];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[2]), &t, 8); }
  return x[0];
L_785cac:;
  x[0] = x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return x[0];
L_785cb8:;
  x[0] = x[3];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[2]), &t, 8); }
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_785afc(0x785afcUL, (void *)&asm_785afc);
