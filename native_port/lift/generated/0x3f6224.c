#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8fine_lib9Lib_InputC1Ev @ 0x2f6224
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

static lift_x01 asm_2f6224(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5318UL)), 8); x[9] = (uint64_t)t; }
  x[10] = x[0] + (40);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = x[0] + (88);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = x[9] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = x[0];
  x[19] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)(x[21] + (64)), &t, 16); }
  x[21] = x[21] + (64);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8] + (112)), &t, 16); }
  x[8] = x[8] + (112);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (152))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (48))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (128))), &t, 8); }
  x[0] = (uint32_t)(0x14ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[0] + (20);
  v[0] = ((u128)x[0] << 64) | (u128)x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (40))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (56))), &t, 8); }
  x[0] = (uint32_t)(0x28ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[0] + (40);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[19] + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[19] + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[28] = (uint64_t)t; }
  x[26] = (uint32_t)(0ULL);
  x[25] = 0x3ffffffffffffffeULL;
  x[27] = (uint32_t)(0x1ULL);
  goto L_2f6330;
L_2f6300:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + (1);
  x[11] = x[8] >> 3;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (120))), &t, 8); }
  x[9] = x[11] & 0x1ffffffffffffff8ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[27] << (x[8] & 63);
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (x[9] << 0))), &t, 8); }
  if (fz) goto L_2f64d4;
L_2f6330:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (72))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (72))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2f6358;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)t; }
  x[9] = x[24] + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (72))), &t, 8); }
  goto L_2f63f4;
L_2f6358:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  x[9] = x[24] - x[20];
  x[22] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[22] + (1);
  x[10] = x[9] >> 61;
  if (x[10] != 0) goto L_2f6518;
  x[8] = x[8] - x[20];
  x[10] = 0xffffffffffffffeULL;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)((uint64_t)((int64_t)x[8] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2f639c;
  x[8] = (uint64_t)((int64_t)x[8] >> 2);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (!fc) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  if (x[23] == 0) goto L_2f64cc;
  x[8] = x[23] >> 61;
  if (x[8] == 0) goto L_2f63a0;
  goto L_2f6520;
L_2f639c:;
  x[23] = 0x1fffffffffffffffULL;
L_2f63a0:;
  x[0] = x[23] << 3;
  x[0] = (uint64_t)lift_new(x[0]);
L_2f63a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[11] = (uint64_t)t; }
  x[10] = x[0] + (x[22] << 3);
  x[9] = x[10];
  x[8] = x[0] + (x[23] << 3);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  x[9] = x[9] + (8);
  if (fz) goto L_2f63e0;
L_2f63c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24] + (-8)), 4); x[11] = (uint64_t)t; }
  x[24] = x[24] + (-8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[10] + (-8)), &t, 4); }
  x[10] = x[10] + (-8);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (4))), &t, 4); }
  if (!fz) goto L_2f63c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[24] = (uint64_t)t; }
L_2f63e0:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[19] + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[19] + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (80))), &t, 8); }
  if (x[24] == 0) goto L_2f63f4;
  x[0] = x[24];
  lift_delete((void *)x[0]);
L_2f63f4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2f6410;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[8] + (4);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (48))), &t, 8); }
  goto L_2f641c;
L_2f6410:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (36);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f6bbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIN8fine_lib9Lib_Input15InputTouchStateENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
L_2f641c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (96))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (96))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)((x[9] << 6)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2f6460;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_2f6508;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2f6450;
  x[8] = x[8] + (64);
  x[9] = x[9] << 7;
  x[8] = x[8] & 0xffffffffffffffc0ULL;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (!fc) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  goto L_2f6454;
L_2f6450:;
  x[1] = 0x7fffffffffffffffULL;
L_2f6454:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 8); x[8] = (uint64_t)t; }
L_2f6460:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + (1);
  x[11] = x[8] >> 3;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (96))), &t, 8); }
  x[9] = x[11] & 0x1ffffffffffffff8ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[27] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)((x[9] << 6)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2f6300;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_2f6510;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2f64b8;
  x[8] = x[8] + (64);
  x[9] = x[9] << 7;
  x[8] = x[8] & 0xffffffffffffffc0ULL;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (!fc) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  goto L_2f64bc;
L_2f64b8:;
  x[1] = 0x7fffffffffffffffULL;
L_2f64bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[8] = (uint64_t)t; }
  goto L_2f6300;
L_2f64cc:;
  x[0] = 0ULL;
  goto L_2f63a8;
L_2f64d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2f652c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_2f6508:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1b98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
L_2f6510:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1b98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
L_2f6518:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1b98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
L_2f6520:;
  x[0] = (uint64_t)&LIFT_DATA_AT(0x8c724bUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2df284
L_2f652c:;
  abort();
  goto L_2f654c;
L_2f654c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  x[24] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2f6560;
  lift_delete((void *)x[0]);
L_2f6560:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2f6570;
  lift_delete((void *)x[0]);
L_2f6570:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2f6580;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (72))), &t, 8); }
  lift_delete((void *)x[0]);
L_2f6580:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2f6594;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (48))), &t, 8); }
  lift_delete((void *)x[0]);
L_2f6594:;
  x[0] = x[24];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2f6224(0x2f6224UL, (void *)&asm_2f6224);
