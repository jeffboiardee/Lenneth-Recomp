#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp19CSetCharPrimPolyFT4EP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAiii @ 0x42aafc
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

static lift_x01 asm_42aafc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (12))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[5]);
  x[23] = (uint32_t)((uint32_t)x[4]);
  x[24] = (uint32_t)((uint32_t)x[3]);
  x[22] = x[2];
  x[25] = x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[0];
  if ((fc && !fz)) goto L_42ab64;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (9))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 6));
  goto L_42ac14;
L_42ab64:;
  x[2] = sp + (8);
  x[3] = sp + (4);
  x[0] = x[21];
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x42b8a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp16CRealTimeMoveTexEP8CHARDATAP14MOTION_TEXDATAR13pointchar_tagRt
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_42abb8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[11] = (uint64_t)t; }
  x[8] = 0ULL;
L_42ab98:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_42abbc;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (48);
  if (!fz) goto L_42ab98;
  goto L_42abbc;
L_42abb8:;
  x[8] = (uint32_t)(0ULL);
L_42abbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_42abfc;
  x[10] = (uint32_t)(0x30ULL);
  x[8] = x[9] + x[8] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[28] = (uint32_t)((uint32_t)x[9] << 6);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0x3fULL) | (((uint32_t)x[8] >> 4) & 0x3fULL));
  goto L_42ac14;
L_42abfc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  x[8] = x[9] + x[8] * x[11];
  x[8] = x[8] + (x[10] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[8] << 6);
L_42ac14:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[8] = (uint64_t)t; }
  x[20] = x[0];
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_42ac5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (160))), 4); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[10] = (uint32_t)(int32_t)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_42ae64;
  x[9] = (uint32_t)((uint32_t)x[10] << 8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[10] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[9] = (uint32_t)((uint32_t)x[10] << 8);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  goto L_42ae6c;
L_42ac5c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (14))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_42ac90;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (18))), 2); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (22))), 2); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (26))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  goto L_42acb8;
L_42ac90:;
  x[8] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (18))), 2); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (22))), 2); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (26))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[9]);
L_42acb8:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 5) & 1) != 0) goto L_42acf4;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 2); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (24))), 2); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (28))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[23]);
  goto L_42ad1c;
L_42acf4:;
  x[9] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 2); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (24))), 2); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (28))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[11]);
L_42ad1c:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (160))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_42adbc;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (160))), 4); v[0] = (u128)t; }
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[24]);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (20))), &t, 2); }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (160))), 4); v[0] = (u128)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[24]);
  x[12] = (uint32_t)((uint32_t)x[12] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (28))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (160))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[24]);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
L_42adbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (164))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_42af18;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[23]);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[23]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (164))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (22))), &t, 2); }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (164))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (30))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (164))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_42af20;
  goto L_42b100;
L_42ae64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
L_42ae6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (164))), 4); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[12] = (uint32_t)(int32_t)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_42aeb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] << 8);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[10] = (uint32_t)((uint32_t)x[13] << 8);
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_42aec0;
L_42aea4:;
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[24]);
  x[11] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  goto L_42aed4;
L_42aeb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_42aea4;
L_42aec0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
L_42aed4:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_42aef0;
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  goto L_42af04;
L_42aef0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
L_42af04:;
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[10] << 16) & 0xffff0000ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 4); }
L_42af18:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_42b100;
L_42af20:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[25] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[24]);
  x[26] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[25]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26] * (uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  x[27] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[25]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[25] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[0] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[8] >> 12));
  x[25] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  x[26] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[25]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26] * (uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  x[27] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[25]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[25] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[0] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[8] >> 12));
  x[25] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (22))), &t, 2); }
  x[26] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[25]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26] * (uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  x[27] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[25]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[25] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[0] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[8] >> 12));
  x[25] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  x[26] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[25]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26] * (uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  x[27] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[25]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[25] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[0] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 2); }
L_42b100:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (11))), &t, 1); }
  x[12] = (uint32_t)(0x2c000000ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (265))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (266))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (267))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x2000000ULL) | (((uint32_t)x[11] << 25) & 0x2000000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (9))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[11] << 8) & 0xff00ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (4))), 2); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] << 8);
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x60ULL);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | (((uint32_t)x[12] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (245))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 6) & 1) != 0) goto L_42b18c;
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[20] + (18))), &t, 2); }
  goto L_42b19c;
L_42b18c:;
  x[12] = (uint32_t)((uint32_t)x[28] + (8));
  x[13] = (uint32_t)(0x2eULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (11))), &t, 1); }
L_42b19c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[9]);
  x[14] = (uint32_t)((uint32_t)x[10]);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffffff00ULL) | (((uint32_t)x[11] << 8) & 0xffffff00ULL));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffffff00ULL) | (((uint32_t)x[11] << 8) & 0xffffff00ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (40))), &t, 2); }
  if (fz) goto L_42b1d0;
  if ((uint32_t)x[9] == 0) goto L_42b1dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) == 0) goto L_42b1dc;
L_42b1d0:;
  x[9] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (40))), &t, 1); }
L_42b1dc:;
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_42b1ec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) == 0) goto L_42b1f8;
L_42b1ec:;
  x[9] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (41))), &t, 1); }
L_42b1f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_42b214;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_42b354;
L_42b214:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[14] = (uint64_t)(((int64_t)((uint64_t)x[19] << 32)) >> 32) << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[15] = (uint64_t)t; }
  x[9] = x[11] + x[9] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[14] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[13] = x[11] + x[12] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 0))), 8); x[10] = (uint64_t)t; }
  x[15] = x[9];
  x[15] = (x[15] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[13] + (x[14] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_42b4d0;
  x[14] = (uint32_t)(0xa00ULL);
  x[11] = x[11] + x[12] * x[14];
  x[12] = (uint32_t)(0x7fc0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] | 0x2ULL);
  x[14] = (uint32_t)((uint32_t)x[14] + (8));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (11))), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (8));
  x[14] = (uint32_t)((uint32_t)x[14] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (28))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[12] + (4));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (4));
  x[14] = (uint32_t)((uint32_t)x[14] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (22))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[12] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[19];
  x[11] = x[11] + (x[13] << 3);
L_42b324:;
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (-8))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 8); x[13] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (-8))), 8); x[12] = (uint64_t)t; }
  x[9] = x[9] + (96);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[11] + (-8))), &t, 8); }
  goto L_42b4d0;
L_42b354:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11c8UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_42b44c;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2eULL);
  x[11] = (uint32_t)((uint32_t)x[28] + (8));
  x[9] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  x[10] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[14] = (uint64_t)t; }
  x[15] = (uint64_t)(((int64_t)((uint64_t)x[19] << 32)) >> 32) << 3;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[16] = (uint64_t)t; }
  x[9] = x[14] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x7f40ULL);
  x[9] = x[14] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[10] = (uint64_t)t; }
  x[14] = x[11];
  x[16] = x[11] + (48);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[12]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[9] + (x[15] << 0))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[11] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (48))), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[11] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[8] = (uint64_t)t; }
  x[10] = x[11] + (96);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[12]), &t, 8); }
  x[16] = (x[16] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[9] + (x[15] << 0))), &t, 8); }
  goto L_42b4d0;
L_42b44c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  x[14] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[15] = (uint64_t)(((int64_t)((uint64_t)x[19] << 32)) >> 32) << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[16] = (uint64_t)t; }
  x[9] = x[12] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[13]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[14] = x[12] + x[13] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 0))), 8); x[10] = (uint64_t)t; }
  x[16] = x[9];
  x[16] = (x[16] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[14] + (x[15] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 1); x[14] = (uint64_t)t; }
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_42b4f0;
L_42b4d0:;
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
L_42b4f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x7fc0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (18))), &t, 2); }
  x[15] = (uint32_t)(0xa00ULL);
  x[14] = (uint32_t)((uint32_t)x[14] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (11))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[1] = (uint64_t)t; }
  x[12] = x[12] + x[13] * x[15];
  x[13] = (uint32_t)((uint32_t)x[11] + (-128));
  x[15] = (uint32_t)((uint32_t)x[11] + (-121));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[11] = (uint32_t)((uint32_t)x[11] + (-113));
  x[15] = (uint32_t)((uint32_t)x[15] >> 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[15]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[15]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 2); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[11]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[19];
  x[11] = x[12] + (x[16] << 3);
  goto L_42b324;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_42aafc(0x42aafcUL, (void *)&asm_42aafc);
