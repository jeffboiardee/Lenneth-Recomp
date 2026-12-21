#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Start_MainLoopv @ 0x50ded8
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

static lift_x01 asm_50ded8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52398UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52418UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52498UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_50e334;
  x[25] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (913))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52392UL)), &t, 1); }
  x[9] = (uint32_t)(0x7d00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52390UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52394UL)), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5254cUL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (1352))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52552UL)), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (1360))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (56))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[8] == 0) goto L_50e008;
  x[10] = (uint32_t)(0x5cfULL);
  x[20] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52398UL)), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52418UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52458UL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52498UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50efe0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22Set_WingValkyrieObjectv
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (1256))), &t, 4); }
  x[9] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1260))), &t, 4); }
  x[9] = (uint32_t)(0x1a18ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[24] + (1240))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_50e094;
L_50e008:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), &t, 4); }
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1256))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1260))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[24] + (1240))), &t, 8); }
  if (x[0] == 0) goto L_50e078;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfdb8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (47))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52388UL)), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5238cUL)), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (252))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (14))), &t, 2); }
  goto L_50e07c;
L_50e078:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
L_50e07c:;
  x[9] = (uint32_t)(0x1a18ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[24] + (1240))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), 1); x[25] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e094:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  x[9] = x[25] << 2;
  x[11] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + ((uint64_t)(uint32_t)(uint32_t)x[25] << 3))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[9] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (x[9] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] & 0xffff00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x100000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52458UL);
  if (!fz) goto L_50e0d0;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6832))), &t, 2); }
L_50e0d0:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x912e8cUL);
  if ((fn != fv)) goto L_50e124;
  x[12] = 0ULL;
  x[13] = x[8] + (1728);
  x[14] = sp + (24);
  x[15] = sp + (8);
L_50e0fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 3))), 8); x[16] = (uint64_t)t; }
  x[17] = x[12] << 2;
  { int16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[16] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (x[17] << 0))), &t, 4); }
  x[12] = x[12] + (1);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = x[9] + (x[16] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-2))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (x[17] << 0))), &t, 4); }
  if ((fn != fv)) goto L_50e0fc;
L_50e124:;
  x[13] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e1cc;
  x[14] = sp + (24);
  x[15] = sp + (8);
  x[0] = 0ULL;
  x[12] = x[11] & 0xffffffffULL;
  x[13] = (uint32_t)((uint32_t)x[13]);
  x[16] = x[14] | 0x4ULL;
  x[17] = x[15] | 0x4ULL;
  x[1] = (uint32_t)(0x1ULL);
  goto L_50e16c;
L_50e154:;
  x[1] = x[1] + (1);
  x[16] = x[16] + (4);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[17] + (4);
  x[0] = x[2];
  if (fz) goto L_50e1cc;
L_50e16c:;
  x[2] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50e154;
  x[3] = x[12];
  x[4] = x[17];
  x[5] = x[16];
  goto L_50e19c;
L_50e188:;
  x[3] = x[3] + (-1);
  x[5] = x[5] + (4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[4] + (4);
  if (fz) goto L_50e154;
L_50e19c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[5]), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[0] << 2))), 4); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50e188;
  x[20] = x[0] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[4]), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[20] << 0))), 4); x[30] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[14] + (x[20] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(x[5]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[15] + (x[20] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[30]); memcpy((void *)(x[4]), &t, 4); }
  goto L_50e188;
L_50e1cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e280;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1260))), 4); x[11] = (uint64_t)t; }
  x[10] = 0ULL;
  x[12] = sp + (8);
  x[13] = (uint32_t)(0x3ULL);
  x[16] = (uint32_t)(0x5d0ULL);
  x[0] = (uint32_t)(0x1ULL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[17] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_50e23c;
L_50e204:;
  x[1] = x[9] + (x[1] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint64_t)(((int64_t)((uint64_t)x[11] << 32)) >> 32) << 2;
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[26] + (x[2] << 0))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (421))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (x[2] << 0))), &t, 4); }
L_50e228:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[1] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50e278;
L_50e23c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[10] << 2))), 4); x[1] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[1] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e204;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (56))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_50e204;
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[14] + (936))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (1056))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (421))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[17] + (1184))), &t, 4); }
  goto L_50e228;
L_50e278:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  goto L_50e288;
L_50e280:;
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e288:;
  { int32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), 4); x[9] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[22] + (1256))), 4); x[12] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (x[9] << 3))), &t, 8); }
  x[9] = x[9] << 2;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[9] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (x[9] << 0))), &t, 4); }
  x[9] = (uint32_t)(0x1a18ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (x[12] << 3))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[12] = x[12] << 2;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[12] << 0))), &t, 4); }
  x[11] = (uint32_t)(0x5dcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (x[12] << 0))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524f0UL)), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (1268))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524f8UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (56))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1276))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (364))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1fULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (fz) goto L_50e334;
  x[22] = (uint32_t)(0ULL);
L_50e318:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (364))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_50e318;
L_50e334:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[25] + (1268))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1276))), 4); x[9] = (uint64_t)t; }
  x[20] = x[25];
  x[24] = x[27];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50e940;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[8] << 3))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_50e35c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 2); x[25] = (uint32_t)(int32_t)t; }
  goto L_50e368;
L_50e35c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[8] << 2))), 4); x[25] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52458UL);
L_50e368:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_50e388;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (8);
  goto L_50e3a0;
L_50e388:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e3a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (24);
L_50e3a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (1280))), &t, 8); }
L_50e3a8:;
  x[9] = (uint32_t)((uint32_t)x[25] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_50e940;
  x[11] = 0x50e3ccULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x912de0UL) + (x[9] << 1))), 2); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x912de0UL);
  switch (x[11]) { case 0x50e3ccULL: goto L_50e3cc; case 0x50e470ULL: goto L_50e470; case 0x50e4f0ULL: goto L_50e4f0; case 0x50e940ULL: goto L_50e940; default: abort(); }  // jump table
L_50e3cc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_50e940;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (2504))), &t, 4); }
  if (x[22] == 0) goto L_50e5ac;
  x[8] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e3fc;
L_50e3f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52508UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (1280))), &t, 8); }
L_50e3fc:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), 1); x[9] = (uint64_t)t; }
  x[22] = x[8] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50e940;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (1276))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50e940;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[22] << 3))), 8); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e438;
  x[22] = x[8] + (2);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[22] << 3))), 8); x[25] = (uint64_t)t; }
L_50e438:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[22] << 2))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52508UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52508UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_50e940;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[22] << 2))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2504))), &t, 4); }
  x[8] = (uint32_t)(0x7ULL);
  if (x[25] == 0) goto L_50e720;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (4))), &t, 2); }
  goto L_50e940;
L_50e470:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_50e940;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2504))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_50e940;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e730;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xf00000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_50e940;
  if ((((uint32_t)x[10] >> 17) & 1) == 0) goto L_50e4c0;
  x[10] = (uint32_t)(0x1a19ULL);
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[10] = (uint64_t)t; }
L_50e4c0:;
  x[10] = (uint32_t)((uint32_t)x[10] & 0x1ffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2304))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)(((uint32_t)x[8] >> 12) & 0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50ce60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12EnemyMemIniti
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50d9a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Setup_EnemyActionv
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  goto L_50efcc;
L_50e4f0:;
  if (x[22] == 0) goto L_50e514;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2195))), 1); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e518;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (1280))), &t, 8); }
  goto L_50e518;
L_50e514:;
  x[5] = (uint32_t)(0xffffffffffffffffULL);
L_50e518:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x5cfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e544;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[10] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (56))), 8); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (46))), 1); x[5] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[27] + (1280))), &t, 8); }
  goto L_50e54c;
L_50e544:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1280))), 8); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1ULL);
L_50e54c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524f8UL)), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 2))), 4); x[4] = (uint64_t)t; }
  x[6] = (uint32_t)(0ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5485b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Extend_FileDataiiPviiii
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50e5cc;
  if ((uint32_t)x[0] != 0) goto L_50e940;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e5e4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3868UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z7Init_Bgv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b32ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52391UL)), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52510UL)), &t, 2); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[22] != 0) goto L_50e7b4;
  goto L_50e814;
L_50e5ac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[8] << 2))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52458UL);
  if (fz) goto L_50e3f0;
  goto L_50e3fc;
L_50e5cc:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524f8UL)), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1272))), &t, 4); }
  goto L_50e940;
L_50e5e4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e7b0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50f1e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18EnemyParameterInitv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e770;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1148UL)), 8); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)(0xdcULL);
  x[25] = (uint32_t)(0x18ULL);
  x[28] = x[9] + (1);
  goto L_50e64c;
L_50e620:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x64ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51fa6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Call_CharFuncP11CHAR_ACTIONi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[10] = x[23] + (-219);
  x[23] = x[23] + (1);
  x[28] = x[28] + (6);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50e770;
L_50e64c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2304))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[19] = (uint64_t)t; }
  x[9] = x[9] * x[25];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_50e670;
  x[10] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1320))), 8); x[10] = (uint64_t)t; }
  goto L_50e680;
L_50e670:;
  x[10] = (uint32_t)((uint32_t)x[9] + (-4));
  x[10] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1320))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x1ULL);
L_50e680:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (192))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (408))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (228))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (229))), &t, 1); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53c6a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14SetValPolyRectP11CHAR_ACTION
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50d70cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CopyBattleParmMemP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (804))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1997))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (804))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1996))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (804))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2126))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)(-((uint32_t)x[8] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (800))), &t, 2); }
  if ((uint32_t)x[9] == 0) goto L_50e620;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2124))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2121))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2122))), &t, 2); }
  goto L_50e620;
L_50e720:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[22] << 2))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52458UL);
  goto L_50e940;
L_50e730:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50e940;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 2))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52500UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2504))), &t, 4); }
  if (x[22] == 0) goto L_50efc8;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 2); }
  goto L_50e940;
L_50e770:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52392UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52548UL)), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x410ULL);
  x[11] = (uint32_t)(0x5aULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (-100));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6698))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52394UL)), &t, 2); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e7b0:;
  if (x[22] == 0) goto L_50e814;
L_50e7b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e7fc;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_50e80c;
  x[8] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[9] & 31));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x3000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_50e80c;
  x[9] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2154))), &t, 2); }
  x[8] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (411))), &t, 1); }
  goto L_50e814;
L_50e7fc:;
  x[8] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x50000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 4); }
  goto L_50e814;
L_50e80c:;
  x[8] = (uint32_t)(0x5ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 2); }
L_50e814:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[5] = (uint32_t)(0xffffffffffffffffULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = 0ULL;
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5485b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Extend_FileDataiiPviiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1280))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[27] + (1280))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5cfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e860;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (40))), &t, 1); }
L_50e860:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e4UL)), 4); x[9] = (uint64_t)t; }
  x[22] = x[20];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e914;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a19ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0098UL)), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a18ULL);
  x[8] = x[9] + x[8];
  if ((uint32_t)x[10] == 0) goto L_50e8d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2304))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-89));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_50e8b8;
  x[11] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[10] & 31));
  x[11] = (uint32_t)(0xc1ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_50e914;
L_50e8b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x14cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e8f0;
  x[1] = (uint32_t)(0x5d8ULL);
  x[0] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_PlayVoiceP11CHAR_ACTIONiiPv
  goto L_50e914;
L_50e8d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_50e914;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2030UL)), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5d4ULL);
  goto L_50e904;
L_50e8f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_50e914;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2030UL)), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5d5ULL);
L_50e904:;
  x[0] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_PlayVoiceP11CHAR_ACTIONiiPv
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[19]), &t, 8); }
L_50e914:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1268))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524e0UL)), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e930;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50cd38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15ValkyrieMemInitv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1268))), 4); x[8] = (uint64_t)t; }
L_50e930:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1268))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc524f8UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e940:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x539b9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z8pad_readv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xa1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10FClearOTagPmi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e998;
  x[19] = 0ULL;
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e974:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51df24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judgement_ActionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e974;
  goto L_50e9a0;
L_50e998:;
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e9a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (914))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50e9f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  x[27] = x[24];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e9f4;
  x[19] = 0ULL;
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50e9cc:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51df24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judgement_ActionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50e9cc;
  goto L_50ea00;
L_50e9f0:;
  x[27] = x[24];
L_50e9f4:;
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_50ea00:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (916))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_50ea38;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (916))), &t, 2); }
  if (!fz) goto L_50ea50;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6540))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6700))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6698))), &t, 2); }
  goto L_50ea50;
L_50ea38:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6704))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4acULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4acULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6704))), &t, 4); }
L_50ea50:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53af48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Camera_Controlv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53b69cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Camera_Control2v
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53bc34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Camera_ControlSubv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Setup_WorldMatrixv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3b14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_WorldWidthv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3c38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Get_WorldWidthCurrentv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a18ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (270))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (270))), &t, 1); }
  if ((uint32_t)x[11] != 0) goto L_50eb1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524d8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_50eb1c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50eb1c;
  x[11] = (uint32_t)(0x8889ULL);
  x[9] = 0ULL;
  x[10] = x[8] + (1728);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[12] = (uint32_t)(0x80ULL);
  goto L_50eaec;
L_50eac4:;
  x[14] = (uint32_t)((uint32_t)x[14] & 0xffULL);
  x[14] = (uint32_t)((uint32_t)x[14] << 7);
  x[14] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[14] = x[14] >> 37;
  x[14] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (2154))), &t, 2); }
L_50eadc:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[13] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50eb1c;
L_50eaec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50eadc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (411))), 1); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_50eadc;
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (411))), &t, 1); }
  if (!fz) goto L_50eac4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[13] + (2154))), &t, 2); }
  goto L_50eadc;
L_50eb1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (914))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53c764UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16DrawValkyriePolyii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (913))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ed10;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50eb68;
  x[19] = 0ULL;
L_50eb48:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53d7b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_CharShadeP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50eb48;
L_50eb68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50eb98;
  x[19] = 0ULL;
L_50eb78:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53d7b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_CharShadeP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50eb78;
L_50eb98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ebe0;
  x[19] = 0ULL;
  goto L_50ebbc;
L_50ebac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50ebe0;
L_50ebbc:;
  x[9] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ebac;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53c6a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14SetValPolyRectP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  goto L_50ebac;
L_50ebe0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (914))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ec00;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (1352))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_50ec08;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1352))), &t, 2); }
  goto L_50eca4;
L_50ec00:;
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_50ecd8;
L_50ec08:;
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5254cUL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_50eca4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (1360))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52552UL)), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x18ULL);
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  x[13] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[11] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[22] + (1360))), &t, 2); }
  if (!fz) goto L_50ec6c;
  x[10] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1760))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (2154))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5254cUL)), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (1360))), &t, 2); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_50eca4;
L_50ec6c:;
  x[11] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 7);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[8] = x[8] + (x[9] << 3);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] >> 63;
  x[9] = x[9] >> 34;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2154))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
L_50eca4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn != fv)) goto L_50ecd8;
  x[19] = 0ULL;
L_50ecb8:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53c6a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14SetValPolyRectP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ecb8;
L_50ecd8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (1296))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x1b14ULL);
  x[8] = x[8] + x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_50ecf4;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (1296))), &t, 2); }
L_50ecf4:;
  x[10] = (uint32_t)((uint32_t)x[9] & 0x8000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 15));
  x[9] = (uint32_t)(((uint32_t)x[9] >> 1) & 0x7fffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e38a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18DrawBackGround_Mapv
L_50ed10:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53d7f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Exec_Objectv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Draw_Cd_And_Memoryv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15BattlePrimCheckv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[0] = (uint64_t)t; }
  x[1] = x[0] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec628UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu22PutDispDrawEnvDrawOTagEP18VPSP_DISP_DRAW_ENVPm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] + (2584);
  x[11] = x[8] + (4000);
  x[12] = x[8] + (1392);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  x[9] = x[8] + (1400);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (5416))), &t, 8); }
  x[10] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[9]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  if ((fn != fv)) goto L_50ed84;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ed94;
  x[10] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  goto L_50ede4;
L_50ed84:;
  x[11] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50ee10;
  goto L_50ef94;
L_50ed94:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = x[8] + (1736);
  x[14] = x[10];
L_50eda8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 0), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 8), 8); x[16] = (uint64_t)t; }
  x[13] = x[13] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 2); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (-4));
  x[16] = (uint32_t)((uint32_t)x[16] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  if (!fz) goto L_50eda8;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_50ee08;
L_50ede4:;
  x[12] = x[8] + (1728);
L_50ede8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[10] << 3))), 8); x[13] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 2); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ede8;
L_50ee08:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ef94;
L_50ee10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1268))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1276))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ef94;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc524f0UL)), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ef94;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ef34;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5398UL)), 8); x[10] = (uint64_t)t; }
  x[9] = 0ULL;
  x[11] = (uint32_t)(0x2ULL);
  goto L_50ee6c;
L_50ee4c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[12] + (2094))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfeULL);
L_50ee58:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[10]), &t, 2); }
L_50ee5c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[12] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_50eeac;
L_50ee6c:;
  x[12] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1728))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50ee5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (2008))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (20))), 2); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_50ee4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1720))), 8); x[14] = (uint64_t)t; }
  x[13] = x[14] + (x[13] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (-7))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_50ee4c;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (2094))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] | 0x1ULL);
  goto L_50ee58;
L_50eeac:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ef34;
  x[22] = (uint32_t)(0xd8ULL);
L_50eeb8:;
  x[20] = x[22] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50f3e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_CharActiveStateP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x64ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[19] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51fa6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Call_CharFuncP11CHAR_ACTIONi
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x532ae0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_ReverieP11CHAR_ACTION
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x536394UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_WaitReactionP11CHAR_ACTION
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x535bd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_MentalReactionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (2154))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512614UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_EquipmentDataP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51231cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_AccessoryDataP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x541ff4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_MyFormationP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[10] = x[22] + (-215);
  x[22] = x[22] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50eeb8;
L_50ef34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1720))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (1720))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ef78;
  x[9] = 0ULL;
  x[10] = (uint32_t)(0x4ULL);
L_50ef58:;
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_50ef58;
L_50ef78:;
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x4ULL);
  x[11] = (uint32_t)(0x81ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6598))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50f4f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z24Set_BattleFirstTurnStatev
L_50ef94:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_50efdc;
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
L_50efc8:;
  x[9] = (uint32_t)(0x2ULL);
L_50efcc:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52458UL) + (x[8] << 2))), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52458UL);
  goto L_50e940;
L_50efdc:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_50ded8(0x50ded8UL, (void *)&asm_50ded8);
