#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN16CSplitDecompress16DecodeLZRunSplitEP8COMPINFOi @ 0x3fd098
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

static lift_x01 asm_3fd098(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (41))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3fd0b0;
  x[0] = (uint32_t)(0x1ULL);
  goto L_3fd91c;
L_3fd0b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[1] + (16))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[1] + (16))) + 8), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1]) + 4), 4); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3fd8fc;
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[14] = (uint32_t)(0x2ULL);
  x[15] = (uint32_t)(0x3ULL);
  x[16] = x[11];
  x[13] = (uint64_t)&LIFT_DATA_AT(0x901d84UL);
  goto L_3fd0f8;
L_3fd0e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[16]), &t, 1); }
  x[16] = x[16] + (1);
  x[2] = x[16];
L_3fd0ec:;
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[0];
  if (fc) goto L_3fd8f0;
L_3fd0f8:;
  x[0] = x[16] - x[11];
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3fd8e8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if (fz) goto L_3fd11c;
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[0] = x[17] + (1);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3fd0e0;
  goto L_3fd12c;
L_3fd11c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[8] = (uint64_t)t; }
  x[17] = x[17] + (1);
  x[9] = (uint32_t)(0x8ULL);
  x[0] = x[17] + (1);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3fd0e0;
L_3fd12c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[2] << 8);
  x[5] = (uint32_t)((uint32_t)x[2] >> 4);
  x[6] = x[3] & 0xf00ULL;
  x[3] = (uint32_t)((uint32_t)x[5] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[6] | x[4];
  if ((fc && !fz)) goto L_3fd194;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3fd1a8;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fd2ac;
  x[0] = 0x3fd170ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (x[5] << 1))), 2); x[3] = (uint64_t)t; }
  x[0] = x[0] + (x[3] << 2);
  switch (x[0]) { case 0x3fd170ULL: goto L_3fd170; case 0x3fd3a0ULL: goto L_3fd3a0; case 0x3fd3ccULL: goto L_3fd3cc; case 0x3fd400ULL: goto L_3fd400; case 0x3fd43cULL: goto L_3fd43c; case 0x3fd480ULL: goto L_3fd480; case 0x3fd4ccULL: goto L_3fd4cc; case 0x3fd520ULL: goto L_3fd520; case 0x3fd57cULL: goto L_3fd57c; case 0x3fd5e0ULL: goto L_3fd5e0; case 0x3fd64cULL: goto L_3fd64c; case 0x3fd6c0ULL: goto L_3fd6c0; case 0x3fd73cULL: goto L_3fd73c; case 0x3fd7c0ULL: goto L_3fd7c0; case 0x3fd84cULL: goto L_3fd84c; default: abort(); }  // jump table
L_3fd170:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (3);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (2))), &t, 1); }
  goto L_3fd8dc;
L_3fd194:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fd1c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[2] + (19));
  goto L_3fd1cc;
L_3fd1a8:;
  x[0] = -x[2];
L_3fd1ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (x[0] << 0))), 1); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  x[16] = x[16] + (1);
  if (!fz) goto L_3fd1ac;
  goto L_3fd2ac;
L_3fd1c0:;
  x[0] = (uint32_t)((uint32_t)x[6] >> 8);
  x[3] = (uint32_t)((uint32_t)x[0] + (3));
  x[0] = x[17];
L_3fd1cc:;
  x[17] = (uint32_t)((uint32_t)x[4]);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xff00ULL) | (((uint32_t)x[4] << 8) & 0xff00ULL));
  { uint64_t q = (uint64_t)((uint32_t)x[17] & 0xffffULL) * 0x1000100010001ULL; v[0] = ((u128)q << 64) | q; }
  if ((((uint32_t)x[16] >> 0) & 1) != 0) goto L_3fd208;
  x[5] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[14]));
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[2] = (uint32_t)((uint32_t)x[2] >> 1);
  x[7] = (uint32_t)((uint32_t)x[2] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fd248;
  x[6] = (uint32_t)(0ULL);
  x[2] = x[16];
  goto L_3fd280;
L_3fd208:;
  x[2] = x[16];
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[2]), &t, 1); }
  x[2] = x[2] + (1);
  if ((((uint32_t)x[3] >> 0) & 1) != 0) goto L_3fd2b4;
  x[7] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[15]));
  x[6] = (uint32_t)((uint32_t)x[6] + (-2));
  x[6] = (uint32_t)((uint32_t)x[6] >> 1);
  x[5] = (uint32_t)((uint32_t)x[3] + (-3));
  x[20] = (uint32_t)((uint32_t)x[6] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[5] & 0xfffffffeULL);
  if ((fc && !fz)) goto L_3fd2d8;
  x[19] = (uint32_t)(0x1ULL);
  x[6] = x[2];
  goto L_3fd318;
L_3fd248:;
  x[19] = x[7] & 0xfffffff0ULL;
  x[6] = (uint32_t)((uint32_t)x[19] << 1);
  x[2] = x[16] + (x[19] << 1);
  x[20] = x[16] + (16);
  x[21] = x[19];
L_3fd25c:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (-16))) + 16), &t, 16); }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  x[20] = x[20] + (32);
  if (!fz) goto L_3fd25c;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fd280;
  x[16] = x[16] + (x[19] << 1);
  x[16] = x[16] + (-2);
  goto L_3fd294;
L_3fd280:;
  x[6] = (uint32_t)((uint32_t)x[6] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)(x[2]), &t, 2); }
  x[2] = x[2] + (2);
  if ((fn != fv)) goto L_3fd280;
  x[16] = x[2] + (-2);
L_3fd294:;
  x[17] = (uint32_t)((uint32_t)x[3] & 0x1ffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3fd38c;
  x[16] = x[16] + (3);
  x[17] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[2]), &t, 1); }
L_3fd2ac:;
  x[2] = x[16];
  goto L_3fd8dc;
L_3fd2b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[15]));
  x[4] = (uint32_t)((uint32_t)x[4] + (-2));
  x[4] = (uint32_t)((uint32_t)x[4] >> 1);
  x[5] = (uint32_t)((uint32_t)x[4] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fd348;
  x[4] = (uint32_t)(0x1ULL);
  goto L_3fd37c;
L_3fd2d8:;
  x[21] = x[20] & 0xfffffff0ULL;
  x[19] = (uint32_t)(0x1ULL);
  x[22] = (uint32_t)((uint32_t)x[21] >> 4);
  x[6] = x[2] + (x[21] << 1);
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffffffe0ULL) | (((uint32_t)x[22] << 5) & 0xffffffe0ULL));
  x[16] = x[16] + (17);
  x[22] = x[21];
L_3fd2f4:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (-16))) + 16), &t, 16); }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[22] = (uint64_t)r; }
  x[16] = x[16] + (32);
  if (!fz) goto L_3fd2f4;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fd318;
  x[16] = x[2] + (x[21] << 1);
  x[16] = x[16] + (-2);
  goto L_3fd32c;
L_3fd318:;
  x[19] = (uint32_t)((uint32_t)x[19] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)(x[6]), &t, 2); }
  x[6] = x[6] + (2);
  if ((fn != fv)) goto L_3fd318;
  x[16] = x[6] + (-2);
L_3fd32c:;
  x[17] = (uint32_t)((uint32_t)x[5] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3fd394;
  x[2] = x[16] + (3);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[6]), &t, 1); }
  x[17] = x[0];
  goto L_3fd8dc;
L_3fd348:;
  x[6] = x[5] & 0xfffffff0ULL;
  x[4] = (uint32_t)(0x1ULL);
  x[7] = (uint32_t)((uint32_t)x[6] >> 4);
  x[2] = x[2] + (x[6] << 1);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffffffe0ULL) | (((uint32_t)x[7] << 5) & 0xffffffe0ULL));
  x[16] = x[16] + (17);
  x[7] = x[6];
L_3fd364:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (-16))) + 16), &t, 16); }
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[7] = (uint64_t)r; }
  x[16] = x[16] + (32);
  if (!fz) goto L_3fd364;
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fd38c;
L_3fd37c:;
  x[4] = (uint32_t)((uint32_t)x[4] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)(x[2]), &t, 2); }
  x[2] = x[2] + (2);
  if ((fn != fv)) goto L_3fd37c;
L_3fd38c:;
  x[17] = x[0];
  goto L_3fd8dc;
L_3fd394:;
  x[17] = x[0];
  x[2] = x[6];
  goto L_3fd8dc;
L_3fd3a0:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (4);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (3))), &t, 1); }
  goto L_3fd8dc;
L_3fd3cc:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (5);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (4))), &t, 1); }
  goto L_3fd8dc;
L_3fd400:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (6);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (5))), &t, 1); }
  goto L_3fd8dc;
L_3fd43c:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (7);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (6))), &t, 1); }
  goto L_3fd8dc;
L_3fd480:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (7))), &t, 1); }
  goto L_3fd8dc;
L_3fd4cc:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (9);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (8))), &t, 1); }
  goto L_3fd8dc;
L_3fd520:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (10);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (9))), &t, 1); }
  goto L_3fd8dc;
L_3fd57c:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (11);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (10))), &t, 1); }
  goto L_3fd8dc;
L_3fd5e0:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (12);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (11))), &t, 1); }
  goto L_3fd8dc;
L_3fd64c:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (13);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (12))), &t, 1); }
  goto L_3fd8dc;
L_3fd6c0:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (14);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (13))), &t, 1); }
  goto L_3fd8dc;
L_3fd73c:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (15);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (14))), &t, 1); }
  goto L_3fd8dc;
L_3fd7c0:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (15))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (16);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (15))), &t, 1); }
  goto L_3fd8dc;
L_3fd84c:;
  x[0] = x[16] - x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (15))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (15))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 1); x[0] = (uint64_t)t; }
  x[2] = x[16] + (17);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[16] + (16))), &t, 1); }
L_3fd8dc:;
  x[0] = x[17] + (2);
  x[16] = x[2];
  goto L_3fd0ec;
L_3fd8e8:;
  x[0] = x[17];
  x[2] = x[16];
L_3fd8f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 8); x[10] = (uint64_t)t; }
  x[17] = x[0];
  x[11] = x[2];
L_3fd8fc:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((x[1] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(((x[1] + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[1]) + 4), &t, 4); }
  if (fc) goto L_3fd914;
  x[0] = (uint32_t)(0ULL);
  goto L_3fd91c;
L_3fd914:;
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (41))), &t, 1); }
L_3fd91c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3fd098(0x3fd098UL, (void *)&asm_3fd098);
