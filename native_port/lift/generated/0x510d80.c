#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x410d80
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

static lift_x01 asm_410d80(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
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
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x17ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_411248;
  x[10] = 0x410dd8ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902634UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[19] = x[1];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902634UL);
  switch (x[10]) { case 0x410dd8ULL: goto L_410dd8; case 0x410e08ULL: goto L_410e08; case 0x4110a8ULL: goto L_4110a8; case 0x4110dcULL: goto L_4110dc; case 0x411118ULL: goto L_411118; case 0x411144ULL: goto L_411144; case 0x4111ccULL: goto L_4111cc; case 0x411214ULL: goto L_411214; case 0x411248ULL: goto L_411248; default: abort(); }  // jump table
L_410dd8:;
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (20))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (36))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0698UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x180ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (96))) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[0] = x[8] + (128);
  x[9] = x[19] + x[9];
  x[1] = x[9] + (20);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_411248;
L_410e08:;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[16] = (uint64_t)t; }
  x[9] = (uint32_t)(0x30ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[17] = (uint64_t)t; }
  x[9] = x[17] + x[8] * x[9];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[9] + (8))), &t, 8); }
  if (x[0] == 0) goto L_411248;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[0]), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)(0x1f00000ULL);
  x[10] = x[17] + x[8] * x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (16))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[9] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[9] == 0) goto L_411240;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe48UL)), 8); x[26] = (uint64_t)t; }
  x[23] = 0ULL;
  x[24] = (uint32_t)(0ULL);
  x[25] = x[19] + (8);
  x[27] = (uint32_t)(0x1ULL);
  goto L_410ef8;
L_410e80:;
  x[9] = (uint32_t)(0x1f0ULL);
  x[20] = x[26];
L_410e88:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(sp), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (6))), &t, 2); }
  x[0] = sp;
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 2); }
  x[8] = x[25] + (x[23] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  x[1] = x[19] + x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[20]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (2))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[17] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  x[8] = x[17] + x[8] * x[10];
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (22))), &t, 2); }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
L_410ee8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[8] = (uint64_t)t; }
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_41123c;
L_410ef8:;
  x[8] = x[25] + (x[23] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x101ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_410f6c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffff80ffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_410e80;
  x[20] = x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20] + (2)), 2); x[9] = (uint64_t)t; }
  x[20] = x[20] + (2);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffff80ffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_411088;
  x[20] = x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20] + (4)), 2); x[9] = (uint64_t)t; }
  x[20] = x[20] + (4);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffff80ffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_411090;
  x[20] = x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20] + (6)), 2); x[9] = (uint64_t)t; }
  x[20] = x[20] + (6);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffff80ffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_411098;
  x[20] = x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20] + (8)), 2); x[9] = (uint64_t)t; }
  x[20] = x[20] + (8);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffff80ffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4110a0;
  x[20] = x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20] + (10)), 2); x[9] = (uint64_t)t; }
  x[20] = x[20] + (10);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffff80ffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_410ee8;
  x[9] = (uint32_t)(0x1f5ULL);
  goto L_410e88;
L_410f6c:;
  x[9] = (uint32_t)((uint32_t)x[9] >> 5);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0x8ULL);
  x[28] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)(0ULL);
  x[9] = x[8] + (2);
  x[11] = (uint32_t)((uint32_t)x[28] + (-1));
L_410f88:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_410ff8;
  x[22] = (uint32_t)(0ULL);
  x[20] = (uint32_t)((uint32_t)x[10]);
L_410f98:;
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[13] = (uint32_t)((uint32_t)x[27] << ((uint32_t)x[22] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_410fe4;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_410fe4;
  x[13] = (uint32_t)(0ULL);
L_410fb4:;
  x[14] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[13]);
  x[15] = (uint32_t)((uint32_t)x[27] << ((uint32_t)x[14] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_410fe0;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_411008;
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[14] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_410fb4;
  goto L_410fe4;
L_410fe0:;
  x[22] = (uint32_t)((uint32_t)x[14]);
L_410fe4:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_410ff8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (x[20] << 1))), 2); x[12] = (uint64_t)t; }
  goto L_410f98;
L_410ff8:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_410f88;
  goto L_410ee8;
L_411008:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)((uint32_t)x[22] << 4);
  x[10] = (uint32_t)((uint32_t)x[10] + (496));
  x[12] = x[17] + x[12] * x[13];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (18))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (6))), &t, 2); }
  x[0] = sp;
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  x[1] = x[19] + x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_411074;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (x[20] << 1))), 2); x[8] = (uint64_t)t; }
L_411058:;
  x[9] = (uint32_t)((uint32_t)x[27] << ((uint32_t)x[22] & 31));
  x[28] = (uint32_t)((uint32_t)x[28] + (-1));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  if ((!fz && fn == fv)) goto L_411058;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (x[20] << 1))), &t, 2); }
L_411074:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[17] = (uint64_t)t; }
  goto L_410ee8;
L_411088:;
  x[9] = (uint32_t)(0x1f1ULL);
  goto L_410e88;
L_411090:;
  x[9] = (uint32_t)(0x1f2ULL);
  goto L_410e88;
L_411098:;
  x[9] = (uint32_t)(0x1f3ULL);
  goto L_410e88;
L_4110a0:;
  x[9] = (uint32_t)(0x1f4ULL);
  goto L_410e88;
L_4110a8:;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  if (x[0] == 0) goto L_411248;
  x[1] = (uint32_t)(0x1ULL);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46af50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field7LoadTIMEPjb
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  x[0] = x[19];
  free((void *)x[0]);
  goto L_411248;
L_4110dc:;
  x[20] = x[0];
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[0] = (uint64_t)(int64_t)t; }
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac20e0UL)), 8); x[22] = (uint64_t)t; }
  x[1] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (x[23] << 3))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[2] = (uint64_t)(int64_t)t; }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = (uint32_t)((uint32_t)x[23] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  goto L_411248;
L_411118:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1518UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
  goto L_411248;
L_411144:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1518UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[0] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_411174;
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
  if (x[0] != 0) goto L_4111bc;
L_411174:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_4111a8;
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
L_4111a8:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
L_4111bc:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  goto L_411248;
L_4111cc:;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5460UL)), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] << 4;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[10] + (x[11] << 0))), &t, 8); }
  if (x[0] == 0) goto L_411248;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[9] << 4);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (8))), &t, 2); }
  goto L_411248;
L_411214:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[0] = x[19] + (4);
  x[1] = x[19] + (12);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  goto L_411248;
L_41123c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[8] = (uint64_t)t; }
L_411240:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[16]), &t, 1); }
L_411248:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_411278;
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_411278:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_410d80(0x410d80UL, (void *)&asm_410d80);
