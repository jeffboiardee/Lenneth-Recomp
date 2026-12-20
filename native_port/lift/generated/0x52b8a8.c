#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp16CRealTimeMoveTexEP8CHARDATAP14MOTION_TEXDATAR13pointchar_tagRt @ 0x42b8a8
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
struct lift_x01 { uint64_t a, b; };  // x0:x1 (16-byte aggregates come back in both)
extern "C" uint64_t lift_x8_pass;  // x8 (indirect result pointer) from an asm2c caller
extern "C" uint64_t lift_sp_pass;  // the caller's emulated sp: its outgoing stack arguments
static uint64_t lift_tls[8];
static inline float lift_f32(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }
static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }
static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }
static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }
static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline u128 lift_vshift(u128 a, int op, int ew, int cnt, int sh) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (u128)0xffffffffULL; for (int i = 0; i < cnt; ++i) { uint64_t e = (uint64_t)((a >> (ew * i)) & m); uint64_t o; if (op == 0) o = e << sh; else if (op == 1) o = e >> sh; else o = ew == 64 ? (uint64_t)((int64_t)e >> sh) : (uint64_t)(uint32_t)((int32_t)(uint32_t)e >> sh); r |= ((u128)o & m) << (ew * i); } return r; }
static inline u128 lift_vi(int op, u128 a, u128 b, int ew, int n) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (((u128)1 << ew) - 1); for (int i = 0; i < n; ++i) { uint64_t x = (uint64_t)((a >> (ew * i)) & m), y = (uint64_t)((b >> (ew * i)) & m); int64_t sx = ew == 64 ? (int64_t)x : (int64_t)(x << (64 - ew)) >> (64 - ew), sy = ew == 64 ? (int64_t)y : (int64_t)(y << (64 - ew)) >> (64 - ew); uint64_t z; switch (op) { case 0: z = x + y; break; case 1: z = x - y; break; case 2: z = x * y; break; case 3: z = x == y ? ~0ULL : 0; break; case 4: z = x > y ? ~0ULL : 0; break; case 5: z = sx > sy ? ~0ULL : 0; break; case 6: z = x >= y ? ~0ULL : 0; break; case 7: z = sx >= sy ? ~0ULL : 0; break; default: { int8_t sh = (int8_t)(y & 0xff); if (sh >= 0) z = sh >= 64 ? 0 : x << sh; else if (op == 8) z = -sh >= 64 ? 0 : x >> -sh; else z = (uint64_t)(sx >> (-sh >= 64 ? 63 : -sh)); } } r |= ((u128)z & m) << (ew * i); } return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static lift_x01 asm_42b8a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[9] = (uint64_t)t; }
  x[19] = x[3];
  x[20] = x[2];
  x[8] = x[1];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[9] = (uint64_t)t; }
  if (x[11] == 0) goto L_42b928;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[13] = (uint64_t)t; }
  x[10] = 0ULL;
L_42b908:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_42b92c;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[13] + (48);
  if (!fz) goto L_42b908;
  goto L_42b92c;
L_42b928:;
  x[10] = (uint32_t)(0ULL);
L_42b92c:;
  x[11] = (uint32_t)(0x30ULL);
  x[9] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d78UL)), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[14] = (uint64_t)t; }
  x[9] = x[10] + x[9];
  x[9] = x[9] + (x[11] << 2);
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (-128))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[23] = (uint64_t)t; }
  x[10] = x[10] + x[11];
  x[1] = x[10] + x[13];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[2] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2ULL);
  x[11] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ULL);
  x[22] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  if ((((uint32_t)x[2] >> 0) & 1) != 0) goto L_42b9cc;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_42b9cc;
  x[10] = 0ULL;
  x[12] = x[23] + (2368);
  goto L_42b9a8;
L_42b998:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (16);
  if (fc) goto L_42b9cc;
L_42b9a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (-8))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42b998;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42b998;
  x[11] = 0ULL;
  goto L_42ba7c;
L_42b9cc:;
  if ((((uint32_t)x[2] >> 1) & 1) != 0) goto L_42ba24;
  x[10] = (uint32_t)(0x1938ULL);
  x[12] = x[23] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_42ba24;
  x[11] = (uint32_t)(0x2278ULL);
  x[10] = 0ULL;
  x[14] = x[23] + x[11];
  x[11] = (uint32_t)(0x1ULL);
  goto L_42ba04;
L_42b9f4:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + (16);
  if (fc) goto L_42ba24;
L_42ba04:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (-8))), 8); x[15] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42b9f4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42b9f4;
  goto L_42ba78;
L_42ba24:;
  if ((((uint32_t)x[2] >> 2) & 1) != 0) goto L_42babc;
  x[10] = (uint32_t)(0x3270ULL);
  x[12] = x[23] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_42babc;
  x[11] = (uint32_t)(0x3bb0ULL);
  x[10] = 0ULL;
  x[14] = x[23] + x[11];
  x[11] = (uint32_t)(0x2ULL);
  goto L_42ba5c;
L_42ba4c:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + (16);
  if (fc) goto L_42babc;
L_42ba5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (-8))), 8); x[15] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42ba4c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42ba4c;
L_42ba78:;
  x[23] = x[12];
L_42ba7c:;
  x[8] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2370))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[22] & 31));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2371))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfd78UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1))), &t, 1); }
  x[8] = x[9] + (x[11] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] >> 6));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
  goto L_42bce0;
L_42babc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfd78UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> ((uint32_t)x[22] & 31));
  x[24] = 0ULL;
  x[14] = x[23] + (12);
  x[15] = (uint32_t)(0x1ULL);
  x[16] = (uint32_t)(0x62ULL);
  x[12] = (uint32_t)((uint32_t)x[8] + (1));
  x[13] = (uint32_t)((uint32_t)x[10] + (1));
  x[17] = (uint32_t)(0x1938ULL);
L_42baec:;
  x[2] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[15]);
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_42bc04;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 2); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_42bb70;
  x[4] = 0ULL;
  x[5] = x[14];
  goto L_42bb1c;
L_42bb0c:;
  x[4] = x[4] + (1);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = x[5] + (98);
  if (fc) goto L_42bb70;
L_42bb1c:;
  x[3] = x[23] + x[4] * x[16];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 1); x[6] = (uint64_t)t; }
  if (x[6] == 0) goto L_42bb0c;
  x[3] = x[23] + x[4] * x[16];
  x[7] = 0ULL;
  x[25] = x[3] + (7);
  x[3] = x[5];
  goto L_42bb4c;
L_42bb3c:;
  x[7] = x[7] + (1);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[3] + (4);
  if (fc) goto L_42bb0c;
L_42bb4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_42bb3c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[27] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_42bb3c;
  goto L_42bc24;
L_42bb70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 1); x[26] = (uint64_t)t; }
  x[4] = x[11] + (x[24] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[4] + (4))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (5))), 1); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (6))), 1); x[3] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_42bb98;
  x[4] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[25]);
  goto L_42bbf4;
L_42bb98:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[4] + (6))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[25]);
  x[4] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_42bbb8;
  x[3] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0ULL);
  goto L_42bbf4;
L_42bbb8:;
  x[6] = x[23] + (7);
  x[7] = x[6] + x[2] * x[16];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (1))), 1); x[27] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] & 0xffffULL);
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  x[3] = (uint32_t)(0ULL);
  x[7] = x[7] + (x[27] << 2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (-2))), 1); x[27] = (uint64_t)t; }
  x[26] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)(x[7]), &t, 1); }
  x[5] = x[2] & 0xffffULL;
  x[5] = x[5] * x[16];
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[23] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[6] + (x[5] << 0))), &t, 2); }
L_42bbf4:;
  x[5] = x[11] + (x[24] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (6))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_42bd10;
L_42bc04:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_42bce0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[2] = (uint64_t)t; }
  x[23] = x[23] + x[17];
  x[15] = (uint32_t)(((uint32_t)x[15] & 0xffULL) << 1);
  x[14] = x[14] + x[17];
  goto L_42baec;
L_42bc24:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-3))), 1); x[26] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[12]);
L_42bc34:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)t; }
  x[27] = x[11] + ((uint64_t)(uint32_t)(uint32_t)x[24] << 3);
  x[9] = x[23] + (x[9] << 4);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[9] + (2360))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[12] = (uint64_t)t; }
  x[11] = x[9] + (2360);
  x[0] = sp;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (2368))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[11] + (10))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (11))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (6))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[26]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[26] << ((uint32_t)x[22] & 31));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] >> 6));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
  if (!fz) goto L_42bce0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x20000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
L_42bce0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42bd6c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_42bd10:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_42bd1c;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[23] + (6))), &t, 1); }
L_42bd1c:;
  x[9] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[13]);
  x[14] = x[2] & 0xffffULL;
  x[15] = (uint32_t)(0x62ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[23] + (5))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (4))), &t, 1); }
  x[3] = x[23] + x[14] * x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3] + (8)), 1); x[9] = (uint64_t)t; }
  x[3] = x[3] + (8);
  x[14] = x[3] + (-1);
  x[15] = x[14] + (x[9] << 2);
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[15] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[15] + (3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[15] + (4))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_42bd64;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[14]), &t, 1); }
L_42bd64:;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_42bc34;
L_42bd6c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_42b8a8(0x42b8a8UL, (void *)&asm_42b8a8);
