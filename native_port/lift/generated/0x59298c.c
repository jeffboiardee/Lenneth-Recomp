#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field19SearchCharacterProcEP10ACTIONDATA @ 0x49298c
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

static lift_x01 asm_49298c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4929c8;
  x[9] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[8] = (uint32_t)(0xaULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19] + (24)), &t, 2); }
  x[19] = x[19] + (24);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (-16))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (-4))), &t, 2); }
  goto L_4929d8;
L_4929c8:;
  x[9] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 2); x[8] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((uint32_t)x[8] == 0) goto L_4929f8;
  x[19] = x[9];
L_4929d8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
L_4929e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[8] = (u128)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_4929f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x48ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[21] = (uint64_t)t; }
  x[8] = x[21] + (2488);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (-56))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_492a34;
  goto L_492a20;
L_492a18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_492a8c;
L_492a20:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[8] = x[8] + (280);
  if (fz) goto L_492a70;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (-56))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_492a20;
L_492a34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_492a18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-46))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_492a20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-104))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_492a20;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x40ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  goto L_492aa0;
L_492a70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_492a9c;
  x[10] = (uint32_t)(0x40ULL);
  goto L_492aa0;
L_492a8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
L_492a9c:;
  x[10] = (uint32_t)(0x20ULL);
L_492aa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_492ad8;
  if ((uint32_t)x[9] == 0) goto L_492ad8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_492af0;
  x[9] = (uint32_t)(0x1ULL);
  goto L_492ae0;
L_492ad8:;
  if ((uint32_t)x[8] == 0) goto L_492d1c;
  x[9] = (uint32_t)(0xffffULL);
L_492ae0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (20))), &t, 2); }
  if (fz) goto L_4929e0;
L_492af0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (27))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (32));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (22))), &t, 2); }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_492b2c;
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x3ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 4); }
  if ((fz || fn != fv)) goto L_492b44;
  x[9] = (uint32_t)(0x3000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 4); }
  goto L_492b40;
L_492b2c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 4); }
  if (!fn) goto L_492b44;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
L_492b40:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (27))), &t, 1); }
L_492b44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (198))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (197))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2ULL);
  x[8] = x[8] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + x[9];
  x[9] = ((fn == fv)) ? (uint64_t)(-x[11]) : (uint64_t)x[11];
  x[20] = x[0];
  x[23] = x[8] + x[9];
  if ((uint32_t)x[12] == 0) goto L_492b98;
  x[8] = (uint32_t)(0x4040ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 4); }
  goto L_492bb4;
L_492b98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x7fffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (10))), &t, 1); }
L_492bb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904f68UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x66ULL);
  x[8] = x[8] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[24] + (16))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (152))), 4); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[8]);
  v[9] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 35)) >> 44));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[9]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[9] = (u128)(uint64_t)(0xc0400000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (156))), 4); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[0] = (uint32_t)(int32_t)t; }
  v[8] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 34)) >> 44));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (14))), &t, 2); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa00ULL);
  x[13] = x[23] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9];
  x[12] = (uint32_t)(0x220ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (x[13] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x10ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (16);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[22]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[13] << 0))), &t, 8); }
  goto L_4929e0;
L_492d1c:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4929e0;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_4929e0;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_49298c(0x49298cUL, (void *)&asm_49298c);
