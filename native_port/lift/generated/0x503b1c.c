#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z13MainWindowOutP14windowdata_tagii @ 0x403b1c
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

static lift_x01 asm_403b1c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  if (x[0] == 0) goto L_404de4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_404de4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902368UL)), 8); v[8] = (u128)t; }
  x[19] = (uint32_t)((uint32_t)x[2]);
  x[20] = (uint32_t)((uint32_t)x[1]);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  goto L_403bc0;
L_403b84:;
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (46))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40543cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17ExplanationBoxOutP14windowdata_tag
L_403bb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (20)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_404de4;
L_403bc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[10] = x[27] + (x[9] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[20]);
  x[25] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_403bb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  x[28] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_403bb4;
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_403bb4;
  x[8] = x[8] & 0xffULL;
  x[22] = (uint32_t)(0x1ULL);
  x[10] = 0x403b84ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902370UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[23] = (uint32_t)((uint32_t)x[25]);
  x[22] = (x[22] & ~0x7f8ULL) | ((x[9] << 3) & 0x7f8ULL);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[28] << 16) & 0xffff0000ULL));
  x[12] = (uint64_t)&LIFT_DATA_AT(0x902370UL);
  switch (x[10]) { case 0x403b84ULL: goto L_403b84; case 0x403c30ULL: goto L_403c30; case 0x403e58ULL: goto L_403e58; case 0x403ec0ULL: goto L_403ec0; case 0x403f18ULL: goto L_403f18; case 0x403f74ULL: goto L_403f74; case 0x403fc0ULL: goto L_403fc0; case 0x403ff4ULL: goto L_403ff4; case 0x4040acULL: goto L_4040ac; default: abort(); }  // jump table
L_403c30:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_403bb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_403bb4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x64800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0x7fc7ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x60000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(0xa00ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x6ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_403d0c;
  x[8] = (uint32_t)(0xe56cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[10] = x[22] << 3;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[27];
  x[13] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[13] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
L_403d0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_403da8;
  x[8] = (uint32_t)(0xeb6cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[9] + (-393216));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[10] = x[22] << 3;
  x[8] = x[11] + x[8] * x[27];
  x[12] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
L_403da8:;
  x[9] = (uint32_t)(0xaULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_403e3c;
  x[8] = (uint32_t)(0xe57cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  x[10] = x[22] << 3;
  x[8] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-12));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[28] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[27];
  x[12] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
L_403e3c:;
  x[9] = (uint32_t)(0x9ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_404480;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  goto L_40450c;
L_403e58:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_403bb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_403bb4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[22] + (3));
  x[10] = x[10] << 3;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  x[9] = (uint32_t)(0x50ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[28]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 4); }
  goto L_40403c;
L_403ec0:;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_403bb4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[22] = (uint64_t)t; }
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  x[1] = x[22];
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (46))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  goto L_403bb4;
L_403f18:;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_403bb4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[22] = (uint64_t)t; }
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  x[1] = x[22];
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  x[3] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (46))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  goto L_403bb4;
L_403f74:;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_403bb4;
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  x[2] = (uint32_t)(0ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (46))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  goto L_403bb4;
L_403fc0:;
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (46))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x404e1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17SystemCharOutMainP14windowdata_tag
  goto L_403bb4;
L_403ff4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_403bb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_403bb4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[9] = (uint64_t)t; }
  x[10] = x[22] << 3;
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  x[9] = (uint32_t)(0x60ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
L_40403c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  x[8] = x[11] + x[8] * x[13];
  x[14] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[14] + x[8] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  goto L_403bb4;
L_4040ac:;
  x[22] = x[9] << 3;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0xf7ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[9] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (12))), &t, 4); }
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[8]);
  x[16] = (uint32_t)(0xa00ULL);
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[17] = (uint64_t)t; }
  x[8] = x[8] << 3;
  x[2] = (uint32_t)(0x3aULL);
  x[10] = x[17] + x[10] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[11] = (uint64_t)t; }
  x[10] = x[17] + x[10] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[12] = (uint64_t)t; }
  x[11] = x[11] + (24);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] | 0x3ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (368))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (369))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (370))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[11] << 1);
  x[11] = (uint32_t)((uint32_t)x[12] << 9);
  x[9] = (uint32_t)((uint32_t)x[9] << 17);
  x[10] = (uint32_t)((uint32_t)x[10] + (64));
  x[11] = (uint32_t)((uint32_t)x[11] + (16384));
  x[9] = (uint32_t)((uint32_t)x[9] + (4194304));
  x[10] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4041a4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] >> 15));
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 49));
L_4041a4:;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[28]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[11] = (uint64_t)t; }
  x[10] = x[17] + x[10] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[11] = (uint64_t)t; }
  x[10] = x[17] + x[10] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[11];
  x[14] = x[11] + (40);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[26]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 2); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[12] + (-8));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[12] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (40))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (56))), &t, 16); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (40))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[12] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[11] + (80);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[26]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[28]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (14))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[12] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (112))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[11] + (80))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (80))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[14] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[11] + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[12] = (uint64_t)t; }
  x[11] = x[11] + (120);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[26]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 4); }
  x[10] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (22))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[28]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  x[9] = x[17] + x[9] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[10] = x[17] + x[10] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9];
  x[13] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[26]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[11] + (-8));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[11] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (40))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (56))), &t, 16); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (80);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[28]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (14))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (112))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (80))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (80))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[9] + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[13] = x[9];
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13] + (120)), 8); x[11] = (uint64_t)t; }
  x[13] = x[13] + (120);
  x[12] = (uint32_t)(0x200ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (32));
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[13]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (128))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (136)), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (136);
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[9] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (12))), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (24);
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
  goto L_403bb4;
L_404480:;
  x[8] = (uint32_t)(0xeb7cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-12));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] + (-393216));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  x[10] = x[22] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[8] = x[13] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[11] = x[13] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  x[8] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (x[10] << 0))), &t, 8); }
L_40450c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[22] = x[22] << 3;
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x10ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  x[10] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[13] + x[9] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[11] = (uint64_t)t; }
  x[9] = x[13] + x[9] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 0))), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[11] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[22] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[26]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[28] << 16);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x38ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4045e4;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404608;
  x[8] = (uint32_t)(0xebffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x38af0000ULL);
  x[9] = (uint32_t)(0xebffULL);
  x[10] = (uint32_t)(0x10ULL);
  x[11] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x38af0000ULL);
  goto L_404678;
L_4045e4:;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_40472c;
L_4045e8:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404630;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x98c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x480000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff000000ULL) | (((uint32_t)x[9] << 24) & 0xff000000ULL));
  goto L_40464c;
L_404608:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_40465c;
  x[8] = (uint32_t)(0xd8ffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x38600000ULL);
  x[9] = (uint32_t)(0xd8ffULL);
  x[10] = (uint32_t)(0x10ULL);
  x[11] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x38600000ULL);
  goto L_404678;
L_404630:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5878ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x100000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] << 24);
  if (!fz) goto L_404734;
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
L_40464c:;
  x[10] = (uint32_t)(0x10ULL);
  x[11] = (uint32_t)(0x18ULL);
  x[9] = (uint32_t)((uint32_t)x[8]);
  goto L_404748;
L_40465c:;
  x[8] = (uint32_t)(0xebffULL);
  x[9] = (uint32_t)(0xd8ffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x38af0000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x600000ULL);
  x[10] = (uint32_t)(0x18ULL);
  x[11] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
L_404678:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (x[10] << 0))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[25] + (12));
  x[10] = (uint32_t)((uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[28] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (x[11] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[13] + (131072));
  x[11] = (uint32_t)((uint32_t)x[9]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffffULL) | (((uint32_t)x[8] >> 0) & 0xffffULL));
  x[8] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-12));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[8] >> 0) & 0xffffULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[28] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[27];
  x[11] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[22] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4045e8;
L_40472c:;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_404810;
  goto L_404914;
L_404734:;
  x[10] = (uint32_t)(0x98c0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x480000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[10] = (uint32_t)(0x18ULL);
  x[11] = (uint32_t)(0x10ULL);
L_404748:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (x[10] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (x[11] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25] + (12));
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[8] = (uint32_t)((uint32_t)x[8] + (-131072));
  x[10] = (uint32_t)((uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffULL) | (((uint32_t)x[9] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (-12));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffULL) | (((uint32_t)x[10] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[28]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[27];
  x[11] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[22] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_404914;
L_404810:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404834;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0xebffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xaf0000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff000000ULL) | (((uint32_t)x[9] << 24) & 0xff000000ULL));
  x[9] = (uint32_t)((uint32_t)x[8]);
  goto L_404864;
L_404834:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0xd8ffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x600000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] << 24);
  if (!fz) goto L_404858;
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8]);
  goto L_404864;
L_404858:;
  x[10] = (uint32_t)(0xebffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xaf0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
L_404864:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[13] + (262144));
  x[10] = (uint32_t)((uint32_t)x[25] + (4));
  x[11] = (uint32_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[10] >> 0) & 0xffffULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffffULL) | (((uint32_t)x[25] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[8] = (uint32_t)((uint32_t)x[8] + (-262144));
  x[9] = (uint32_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffULL) | (((uint32_t)x[10] >> 0) & 0xffffULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[25] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[27];
  x[11] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[22] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
L_404914:;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(sp), &t, 4); }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_40494c;
  x[9] = (uint32_t)((uint32_t)x[8] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404974;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x98c0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x480000ULL);
  x[12] = x[22];
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[8] << 24) & 0xff000000ULL));
  x[8] = (uint32_t)((uint32_t)x[9]);
  goto L_4049a8;
L_40494c:;
  x[8] = (uint32_t)((uint32_t)x[25] + (-4));
  x[27] = x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  x[24] = x[22];
  x[22] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[26] = (uint64_t)t; }
  x[19] = (uint32_t)(0xa00ULL);
  goto L_404a7c;
L_404974:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x5878ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x100000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] << 24);
  x[12] = x[22];
  if (!fz) goto L_40499c;
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9]);
  goto L_4049a8;
L_40499c:;
  x[10] = (uint32_t)(0x98c0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x480000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
L_4049a8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[13] + (262144));
  x[11] = (uint32_t)((uint32_t)x[25] + (-4));
  x[10] = (uint32_t)((uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffULL) | (((uint32_t)x[8] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (4))), &t, 4); }
  x[22] = x[26];
  x[24] = x[12];
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[25]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[10] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)(0xa00ULL);
  x[9] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[9] = (uint32_t)((uint32_t)x[9] + (-262144));
  x[11] = (uint32_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[10] >> 0) & 0xffffULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffffULL) | (((uint32_t)x[8] >> 0) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[26] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[8] = x[26] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 8); x[10] = (uint64_t)t; }
  x[27] = x[23];
  x[23] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[22]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[12] << 0))), &t, 8); }
L_404a7c:;
  x[1] = sp + (64);
  x[0] = x[23];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (64))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbae8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu12SetTexWindowEP7DR_TWINP8PS1_RECT
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = x[26] + x[8] * x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = x[26] + x[8] * x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 8); x[9] = (uint64_t)t; }
  x[23] = (x[23] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[8] + (x[24] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[22]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 49));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[13] = (uint32_t)((uint32_t)x[25] + (4));
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(sp), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] + (131072));
  x[9] = (uint32_t)((uint32_t)x[13] & 0xffffULL);
  x[9] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (369))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (368))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (370))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  x[10] = (uint32_t)((uint32_t)x[10] + (64));
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (16384));
  x[8] = (uint32_t)((uint32_t)x[8] + (4194304));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  x[10] = (uint32_t)(0x2c000000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[2] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[15] = (uint32_t)((uint32_t)x[8] + (-2));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[15] << 16) & 0xffff0000ULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[15] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[2]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23]);
  x[11] = (uint32_t)((uint32_t)x[12] + (2));
  x[8] = (uint32_t)((uint32_t)x[8] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (66))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[12] + (-2));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (70))), &t, 2); }
  if ((!fc || fz)) goto L_404c00;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (64))), &t, 2); }
L_404c00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_404c9c;
L_404c18:;
  x[11] = (uint32_t)((uint32_t)x[11] + (64));
  x[12] = (uint32_t)((uint32_t)x[12] + (64));
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_404c18;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (66))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (70))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[16] = (uint64_t)t; }
  if ((((uint32_t)x[16] >> 0) & 1) == 0) goto L_404ca4;
L_404c40:;
  x[15] = (uint32_t)((uint32_t)x[15] + (-2));
  x[12] = (uint32_t)((uint32_t)x[12] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (70))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[16] = (uint64_t)t; }
  if ((((uint32_t)x[16] >> 1) & 1) == 0) goto L_404ca8;
L_404c5c:;
  x[14] = (uint32_t)((uint32_t)x[14] >> 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (2));
  x[14] = (uint32_t)((uint32_t)x[14] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (66))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[16] = (uint64_t)t; }
  if ((((uint32_t)x[16] >> 2) & 1) == 0) goto L_404cac;
L_404c7c:;
  x[13] = (uint32_t)((uint32_t)x[13] + (4));
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[16] = (uint64_t)t; }
  if ((((uint32_t)x[16] >> 3) & 1) != 0) goto L_404cb0;
  goto L_404cc4;
L_404c9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[16] = (uint64_t)t; }
  if ((((uint32_t)x[16] >> 0) & 1) != 0) goto L_404c40;
L_404ca4:;
  if ((((uint32_t)x[16] >> 1) & 1) != 0) goto L_404c5c;
L_404ca8:;
  if ((((uint32_t)x[16] >> 2) & 1) != 0) goto L_404c7c;
L_404cac:;
  if ((((uint32_t)x[16] >> 3) & 1) == 0) goto L_404cc4;
L_404cb0:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  x[8] = (uint32_t)((uint32_t)x[8] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
L_404cc4:;
  x[10] = (uint32_t)((uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffff00ULL) | (((uint32_t)x[12] << 8) & 0xffffff00ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffff00ULL) | (((uint32_t)x[12] << 8) & 0xffffff00ULL));
  x[12] = (uint32_t)(0x7fc60000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffff00ULL) | (((uint32_t)x[11] << 8) & 0xffffff00ULL));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffffULL) | (((uint32_t)x[10] >> 0) & 0xffffULL));
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffffff00ULL) | (((uint32_t)x[11] << 8) & 0xffffff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] & 0xffffULL);
  x[28] = (uint32_t)(0xa00ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[12] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  x[1] = sp + (64);
  x[25] = x[17];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x1f0000ULL) | (((uint32_t)x[8] << 16) & 0x1f0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[19] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[28];
  x[26] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[24] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (64))), &t, 8); }
  x[8] = x[26] + x[8] * x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 8); x[9] = (uint64_t)t; }
  x[10] = x[24];
  x[23] = x[24] + (48);
  x[0] = x[23];
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (x[19] << 0))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbae8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu12SetTexWindowEP7DR_TWINP8PS1_RECT
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 8); x[9] = (uint64_t)t; }
  x[8] = x[26] + x[8] * x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 8); x[10] = (uint64_t)t; }
  x[26] = x[22];
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[24] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
  x[23] = (x[23] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[8] + (x[19] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[19] = (uint64_t)t; }
  x[9] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[22]), &t, 8); }
  goto L_403bb4;
L_404de4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404e18;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); v[8] = (u128)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_404e18:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void MainWindowOut(windowdata_tag *param_1,int param_2,int param_3)
{
  asm_403b1c((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_403b1c(0x403b1cUL, (void *)&asm_403b1c);
