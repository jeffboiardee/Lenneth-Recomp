#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8xpLibgpu22convRawImg2TexImgBpp32ERNSt6__ndk16vectorIhNS0_9allocatorIhEEEEPKjjjPjS8_ @ 0x3edd6c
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

static lift_x01 asm_3edd6c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[19] = x[5];
  x[20] = x[4];
  x[21] = (uint32_t)((uint32_t)x[3]);
  x[22] = (uint32_t)((uint32_t)x[2]);
  x[23] = x[1];
  x[24] = x[0];
  x[9] = (uint32_t)(0x1fULL);
  x[10] = (uint32_t)(0xffffffff80000000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (8))), &t, 8); }
  if ((((uint32_t)x[2] >> 31) & 1) != 0) goto L_3eddc8;
L_3eddb0:;
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  if ((uint32_t)x[10] == 0) goto L_3eddc4;
  x[11] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[22]);
  if ((uint32_t)x[11] == 0) goto L_3eddb0;
L_3eddc4:;
  if ((uint32_t)x[10] == 0) goto L_3eddd8;
L_3eddc8:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[22]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[25] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  goto L_3edddc;
L_3eddd8:;
  x[25] = (uint32_t)(0ULL);
L_3edddc:;
  x[9] = (uint32_t)(0x1fULL);
  x[10] = (uint32_t)(0xffffffff80000000ULL);
  if ((((uint32_t)x[21] >> 31) & 1) != 0) goto L_3ede00;
L_3edde8:;
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  if ((uint32_t)x[10] == 0) goto L_3eddfc;
  x[11] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[21]);
  if ((uint32_t)x[11] == 0) goto L_3edde8;
L_3eddfc:;
  if ((uint32_t)x[10] == 0) goto L_3ede10;
L_3ede00:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[21]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  goto L_3ede14;
L_3ede10:;
  x[9] = (uint32_t)(0ULL);
L_3ede14:;
  x[10] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  x[9] = (uint32_t)((uint32_t)x[26] << ((uint32_t)x[25] & 31));
  if ((uint32_t)x[9] == 0) goto L_3ede38;
  x[8] = (uint32_t)((uint32_t)x[9]);
  x[1] = x[8] << 2;
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d99f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIhNS_9allocatorIhEEE8__appendEm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
L_3ede38:;
  if ((uint32_t)x[21] == 0) goto L_3edf98;
  x[10] = (uint32_t)((uint32_t)x[22]);
  x[12] = (uint32_t)((uint32_t)x[21] + (-1));
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[22]);
  x[15] = x[10] << 2;
  x[9] = (uint32_t)(0ULL);
  v[0] = ((u128)0xff000000ff0000ULL << 64) | (u128)0xff000000ff0000ULL;
  x[11] = x[10] + (-1);
  x[13] = x[10] & 0xfffffff8ULL;
  x[14] = x[8] + x[15];
  x[15] = x[23] + x[15];
  x[16] = (uint32_t)(~(uint32_t)x[12]);
  v[1] = ((u128)0xff000000ffULL << 64) | (u128)0xff000000ffULL;
  x[17] = (uint32_t)((uint32_t)x[12]);
  if ((uint32_t)x[22] != 0) goto L_3ede88;
L_3ede74:;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[22]);
  if (fz) goto L_3edf98;
  if ((uint32_t)x[22] == 0) goto L_3ede74;
L_3ede88:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[25] & 31));
  if ((!fc || fz)) goto L_3edef0;
  x[1] = (uint32_t)(~(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = 0ULL;
  if (!fc) goto L_3edef4;
  x[3] = x[11] >> 32;
  if (x[3] != 0) goto L_3edef4;
  x[2] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3edef4;
  if (x[3] != 0) goto L_3edef4;
  x[1] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[0]);
  x[1] = x[1] << 2;
  x[2] = x[2] << 2;
  x[3] = x[15] + x[1];
  x[4] = x[8] + x[2];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3edf24;
  x[1] = x[23] + x[1];
  x[2] = x[14] + x[2];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3edf24;
L_3edef0:;
  x[1] = 0ULL;
L_3edef4:;
  x[2] = x[10] - x[1];
L_3edef8:;
  x[3] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 2))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1]);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  x[5] = (uint32_t)((uint32_t)x[3] & 0xff00ff00ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xff0000ULL) | (((uint32_t)x[3] << 16) & 0xff0000ULL));
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffULL) | (((uint32_t)x[3] >> 16) & 0xffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 2))), &t, 4); }
  if (!fz) goto L_3edef8;
  goto L_3ede74;
L_3edf24:;
  x[1] = x[13];
  x[2] = (uint32_t)((uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[17]);
L_3edf30:;
  x[4] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 2);
  { u128 t = 0; memcpy(&t, (const void *)((x[4]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[4]) + 16), 16); v[3] = (u128)t; }
  x[4] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 2);
  x[3] = (uint32_t)((uint32_t)x[3] + (8));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  v[6] = lift_vshift(v[2], 0, 32, 4, 16);  // shl
  v[7] = lift_vshift(v[3], 0, 32, 4, 16);  // shl
  v[4] = lift_vshift(v[2], 1, 32, 4, 16);  // ushr
  v[5] = lift_vshift(v[3], 1, 32, 4, 16);  // ushr
  v[2] = (v[2] & ~ ((((u128)0xff00ff00ff00ffULL) << 64) | (u128)0xff00ff00ff00ffULL));
  v[3] = (v[3] & ~ ((((u128)0xff00ff00ff00ffULL) << 64) | (u128)0xff00ff00ff00ffULL));
  v[6] = (v[6] & v[0]);
  v[7] = (v[7] & v[0]);
  v[4] = (v[4] & v[1]);
  v[5] = (v[5] & v[1]);
  v[2] = (v[2] | v[6]);
  v[3] = (v[3] | v[7]);
  v[2] = (v[2] | v[4]);
  v[3] = (v[3] | v[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (8));
  { u128 t = (u128)(v[2]); memcpy((void *)((x[4]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[4]) + 16), &t, 16); }
  if (!fz) goto L_3edf30;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[13];
  if (fz) goto L_3ede74;
  goto L_3edef4;
L_3edf98:;
  if (x[20] == 0) goto L_3edfa8;
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[25] & 31));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
L_3edfa8:;
  if (x[19] == 0) goto L_3edfb0;
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(x[19]), &t, 4); }
L_3edfb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3edd6c(0x3edd6cUL, (void *)&asm_3edd6c);
