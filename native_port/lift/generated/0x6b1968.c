#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Draw_FireObjPv @ 0x5b1968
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

static lift_x01 asm_5b1968(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[3] = sp + (20);
  x[4] = sp + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (38))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (34))), 2); x[0] = (uint64_t)t; }
  x[5] = sp + (12);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[22] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[21] = (uint64_t)t; }
  if ((fc && !fz)) goto L_5b1b80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (65))), &t, 1); }
  if (!fz) goto L_5b1a24;
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (66))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_5b1a08;
  x[8] = (uint32_t)(0x1eULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (65))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9]);
  goto L_5b1a24;
L_5b1a08:;
  x[8] = (uint32_t)(0x28ULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x5aULL);
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (65))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[8] = (uint64_t)t; }
L_5b1a24:;
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5b1b80;
  x[8] = x[8] & 0xffULL;
  x[10] = 0x5b1a4cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x918d72UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x918d72UL);
  switch (x[10]) { case 0x5b1a4cULL: goto L_5b1a4c; case 0x5b1a50ULL: goto L_5b1a50; case 0x5b1a54ULL: goto L_5b1a54; case 0x5b1a58ULL: goto L_5b1a58; case 0x5b1a5cULL: goto L_5b1a5c; case 0x5b1a6cULL: goto L_5b1a6c; case 0x5b1a74ULL: goto L_5b1a74; case 0x5b1a88ULL: goto L_5b1a88; case 0x5b1a8cULL: goto L_5b1a8c; case 0x5b1a90ULL: goto L_5b1a90; case 0x5b1aa4ULL: goto L_5b1aa4; case 0x5b1aacULL: goto L_5b1aac; case 0x5b1ab0ULL: goto L_5b1ab0; case 0x5b1ac4ULL: goto L_5b1ac4; case 0x5b1accULL: goto L_5b1acc; case 0x5b1ae8ULL: goto L_5b1ae8; case 0x5b1aecULL: goto L_5b1aec; case 0x5b1af0ULL: goto L_5b1af0; case 0x5b1af4ULL: goto L_5b1af4; case 0x5b1b00ULL: goto L_5b1b00; case 0x5b1b14ULL: goto L_5b1b14; case 0x5b1b18ULL: goto L_5b1b18; case 0x5b1b20ULL: goto L_5b1b20; case 0x5b1b3cULL: goto L_5b1b3c; case 0x5b1b4cULL: goto L_5b1b4c; case 0x5b1b50ULL: goto L_5b1b50; case 0x5b1b8cULL: goto L_5b1b8c; case 0x5b1bccULL: goto L_5b1bcc; case 0x5b1c2cULL: goto L_5b1c2c; case 0x5b1c40ULL: goto L_5b1c40; case 0x5b1c48ULL: goto L_5b1c48; case 0x5b1c4cULL: goto L_5b1c4c; case 0x5b1c84ULL: goto L_5b1c84; case 0x5b1c8cULL: goto L_5b1c8c; case 0x5b1c9cULL: goto L_5b1c9c; case 0x5b1cccULL: goto L_5b1ccc; case 0x5b1cf0ULL: goto L_5b1cf0; case 0x5b1d10ULL: goto L_5b1d10; case 0x5b1d18ULL: goto L_5b1d18; case 0x5b1d1cULL: goto L_5b1d1c; case 0x5b1d20ULL: goto L_5b1d20; case 0x5b1d24ULL: goto L_5b1d24; case 0x5b1d5cULL: goto L_5b1d5c; case 0x5b1d94ULL: goto L_5b1d94; case 0x5b1ddcULL: goto L_5b1ddc; case 0x5b1de4ULL: goto L_5b1de4; case 0x5b1decULL: goto L_5b1dec; case 0x5b1e0cULL: goto L_5b1e0c; case 0x5b1e20ULL: goto L_5b1e20; case 0x5b1e2cULL: goto L_5b1e2c; case 0x5b1e48ULL: goto L_5b1e48; default: abort(); }  // jump table
L_5b1a4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
L_5b1a50:;
  x[9] = (uint32_t)(0xafULL);
L_5b1a54:;
  x[10] = (uint32_t)(0x8889ULL);
L_5b1a58:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[11] = (uint64_t)t; }
L_5b1a5c:;
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(0x1b14ULL);
L_5b1a6c:;
  x[8] = x[8] >> 36;
  x[8] = (uint32_t)(~(uint32_t)x[8]);
L_5b1a74:;
  x[11] = x[11] + x[12];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
L_5b1a88:;
  x[8] = x[8] >> 36;
L_5b1a8c:;
  x[8] = (uint32_t)(~(uint32_t)x[8]);
L_5b1a90:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[8] = x[8] >> 36;
L_5b1aa4:;
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (2))), &t, 1); }
L_5b1aac:;
  goto L_5b1b80;
L_5b1ab0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8889ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
L_5b1ac4:;
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[11] = (uint32_t)(0x1b14ULL);
L_5b1acc:;
  x[8] = x[8] >> 36;
  x[9] = x[9] + x[11];
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (2))), &t, 1); }
L_5b1ae8:;
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
L_5b1aec:;
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
L_5b1af0:;
  x[8] = x[8] >> 36;
L_5b1af4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  goto L_5b1b80;
L_5b1b00:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
L_5b1b14:;
  goto L_5b1b80;
L_5b1b18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9fULL);
L_5b1b20:;
  x[10] = (uint32_t)(0xcccdULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[9] = (uint32_t)(0x1b14ULL);
  x[8] = x[8] >> 37;
L_5b1b3c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (96));
  x[9] = x[11] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
L_5b1b4c:;
  x[11] = (uint32_t)(0xbfULL);
L_5b1b50:;
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[8] = x[8] >> 37;
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0xdfULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[8] = x[8] >> 37;
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 1); }
L_5b1b80:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5b1b98;
L_5b1b8c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 2); }
  x[23] = (uint32_t)(0x30ULL);
  goto L_5b1be8;
L_5b1b98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (61))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5b1bb0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5b1bdc;
  x[23] = (uint32_t)(0ULL);
  goto L_5b1be8;
L_5b1bb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[1] = (uint64_t)t; }
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x918dd8UL);
L_5b1bcc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  x[8] = (uint32_t)(0x3030ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 2); }
  x[8] = (uint32_t)(0x30ULL);
L_5b1bdc:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 1); }
  x[23] = (uint32_t)((uint32_t)x[8] & 0xffULL);
L_5b1be8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6eULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[3] = sp + (8);
  x[4] = sp + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5b1e48;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (421))), 1); x[8] = (uint64_t)t; }
L_5b1c2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[10] = (uint64_t)t; }
  x[9] = x[21] + (x[22] << 3);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x918000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x918000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x918000UL);
L_5b1c40:;
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(sp), &t, 8); }
L_5b1c48:;
  x[25] = (uint32_t)(0ULL);
L_5b1c4c:;
  x[28] = x[28] + (3490);
  x[24] = x[24] + (3508);
  x[21] = x[9] + (160);
  x[22] = (uint32_t)((uint32_t)x[8] + (8));
  x[26] = x[10] + (3);
  x[27] = x[27] + (3526);
  goto L_5b1c84;
L_5b1c68:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 1); }
L_5b1c70:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[26] = x[26] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5b1e40;
L_5b1c84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-1))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_5b1c8c:;
  if (fz) goto L_5b1c70;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5b1c68;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-2))), 1); x[8] = (uint64_t)t; }
L_5b1c9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-3))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] >> 3);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (-2))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[11] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[8] / (uint32_t)x[9]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11] * (uint32_t)x[9]);
  x[12] = x[11] << 1;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[16] = (uint64_t)&LIFT_DATA_AT(0x91870aUL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x91870aUL);
L_5b1ccc:;
  x[11] = x[11] << 1;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 0))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (x[12] << 0))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[12] << 0))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (x[12] << 0))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (x[11] << 0))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (x[11] << 0))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[11] << 0))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (x[11] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
L_5b1cf0:;
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[13]);
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[14]);
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[8]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
L_5b1d10:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (3))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (1))), 2); x[10] = (uint32_t)(int32_t)t; }
L_5b1d18:;
  x[0] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[0] / (int32_t)(uint32_t)x[9]) : 0);
L_5b1d1c:;
  x[16] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[9]) : 0);
L_5b1d20:;
  x[15] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[15]);
L_5b1d24:;
  x[17] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[17] / (int32_t)(uint32_t)x[9]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[13] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[11]);
  x[15] = (uint32_t)(0xaaabULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 1); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[14]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[23]);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 10);
L_5b1d5c:;
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[15]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[17] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[15] = x[13] >> 63;
  x[13] = (uint64_t)((int64_t)x[13] >> 35);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[15] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[9] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[9]);
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[15]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[16]);
  x[15] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_5b1d94:;
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[17]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[9]));
  x[15] = (uint32_t)((uint32_t)x[14] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[15] = (uint32_t)((uint32_t)x[13] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[15] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[10]));
  x[15] = (uint32_t)((uint32_t)x[11] + (255));
  x[7] = (uint32_t)((uint32_t)x[14] & 0xff00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffULL) | (((uint32_t)x[9] >> 8) & 0xffULL));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
L_5b1ddc:;
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
L_5b1de4:;
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
L_5b1dec:;
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] >> 8);
  x[1] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
L_5b1e0c:;
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xff0000ULL) | (((uint32_t)x[13] << 16) & 0xff0000ULL));
  x[2] = (uint32_t)((uint32_t)x[8] - (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[0] = x[21];
  x[4] = (uint32_t)((uint32_t)x[22]);
L_5b1e20:;
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-2))), 1); x[8] = (uint64_t)t; }
L_5b1e2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-3))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5b1c70;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (-2))), &t, 1); }
  goto L_5b1c70;
L_5b1e40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[26] = (uint64_t)t; }
L_5b1e48:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (306))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[24] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffffffffffcec0ULL);
  x[12] = (uint32_t)(0xe21dULL);
  x[9] = (uint32_t)((uint32_t)x[23] << 7);
  x[10] = (uint32_t)(0xaaabULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x532a0000ULL);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] << 6));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[23]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 38);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[0] = (uint32_t)(0x800ULL);
  x[22] = x[9] >> 37;
  x[23] = (uint32_t)((uint32_t)x[8] + (64));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[25] = (uint32_t)(0x1c00ULL);
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[25]);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x800ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[25]);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (61))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5b1f1c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5b1f1c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5b1f1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5b1f4c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_5b1f4c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5b1968(0x5b1968UL, (void *)&asm_5b1968);
