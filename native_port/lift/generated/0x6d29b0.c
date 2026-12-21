#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5d29b0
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

static lift_x01 asm_5d29b0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp + (-80)), &t, 8); }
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
  x[1] = 0ULL;
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5d2a6c;
  x[10] = 0x5d2a00ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91a221UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91a221UL);
  switch (x[10]) { case 0x5d2a00ULL: goto L_5d2a00; case 0x5d2a9cULL: goto L_5d2a9c; case 0x5d2ad0ULL: goto L_5d2ad0; case 0x5d2b1cULL: goto L_5d2b1c; case 0x5d2bbcULL: goto L_5d2bbc; default: abort(); }  // jump table
L_5d2a00:;
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x592ULL);
  x[3] = (uint32_t)(0x41ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91a228UL) + ((uint64_t)(uint32_t)(uint32_t)x[0] << 2))), 4); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[20] = (uint32_t)(0x1ULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x91a228UL);
  x[2] = 0x5d2ea0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_PlayVoice1ShotiiPviP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53738UL)), &t, 8); }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_5d2d44;
L_5d2a6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53730UL)), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5d2d4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_5d2d4c;
L_5d2a9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5d2d4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53738UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2d4c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2d4c;
  x[8] = (uint32_t)(0x2ULL);
  goto L_5d2d48;
L_5d2ad0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x42ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5d2d4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53730UL)), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  if ((fn != fv)) goto L_5d2bf0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5d2bf8;
  x[9] = 0ULL;
  x[22] = (uint32_t)(0ULL);
  goto L_5d2c88;
L_5d2b1c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2be0;
  x[24] = (uint32_t)(0ULL);
  x[21] = 0ULL;
  x[22] = (uint32_t)(0x3cULL);
  x[23] = 0x5d36ccULL;
  goto L_5d2b70;
L_5d2b50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
L_5d2b60:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5d2bd4;
L_5d2b70:;
  x[9] = x[8] + (x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2b60;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5d2b60;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d2b50;
  x[8] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((x[0] + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 8); }
  goto L_5d2b50;
L_5d2bbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5d2d4c;
  x[8] = (uint32_t)(0x5ULL);
  goto L_5d2d48;
L_5d2bd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_5d2be4;
L_5d2be0:;
  x[8] = (uint32_t)(0x4ULL);
L_5d2be4:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_5d2d4c;
L_5d2bf0:;
  x[22] = (uint32_t)(0ULL);
  goto L_5d2cbc;
L_5d2bf8:;
  x[9] = x[8] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = x[10] + (1736);
  x[14] = x[9];
  goto L_5d2c54;
L_5d2c10:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[17] & 0xffffULL);
  x[0] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[1] & 0xffffULL);
  x[15] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[15] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[16]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[17]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  x[13] = x[13] + (16);
  if (fz) goto L_5d2c7c;
L_5d2c54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 8), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (2016))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (2016))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2c6c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 2); x[17] = (uint64_t)t; }
L_5d2c6c:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2c10;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[1] = (uint64_t)t; }
  goto L_5d2c10;
L_5d2c7c:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_5d2cbc;
L_5d2c88:;
  x[10] = x[10] + (1728);
  goto L_5d2c9c;
L_5d2c90:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5d2cbc;
L_5d2c9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2016))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d2c90;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[22] + 1) : (uint64_t)(uint32_t)x[22]);
  goto L_5d2c90;
L_5d2cbc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d2d3c;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x5d2ea4ULL); memcpy((void *)(x[0]), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x919a60UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x37ULL);
  x[8] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0x10ULL);
  x[20] = x[0];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (60))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (54))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (56))), &t, 4); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x18000ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  if (x[0] == 0) goto L_5d2d28;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[20] + (24))), &t, 8); }
  goto L_5d2d3c;
L_5d2d28:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1840))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (1840))), &t, 1); }
L_5d2d3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
L_5d2d44:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_5d2d48:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5d2d4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5d29b0(0x5d29b0UL, (void *)&asm_5d29b0);
