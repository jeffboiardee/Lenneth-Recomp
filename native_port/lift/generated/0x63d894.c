#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17DrawStatusWindow3v @ 0x53d894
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

static lift_x01 asm_53d894(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52768UL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b22ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52768UL)), &t, 4); }
  x[9] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[10] == 0) goto L_53e2c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (116))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53d94c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_53d918;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_53d918:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6648))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2368))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6652))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6648))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2372))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53e2c0;
  goto L_53df54;
L_53d94c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)(0x101ULL);
  x[1] = x[8] + (1384);
  x[19] = x[10] + (1216);
  x[11] = (uint32_t)((uint32_t)x[9] << 4);
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[19];
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | 0x10000ULL);
  x[20] = x[24];
  x[24] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc527c4UL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] | 0x8ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc527c4UL)), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn != fv)) goto L_53da34;
  x[9] = x[11] + x[12];
  x[25] = 0ULL;
  x[20] = (uint32_t)((uint32_t)x[24] + (352));
  x[26] = x[9] + (20);
  x[27] = (uint32_t)(0xeULL);
  goto L_53da10;
L_53d9c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2160))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (64));
L_53d9cc:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[7] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[23]);
  x[5] = x[26] + x[8] * x[27];
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[25] = x[25] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53da30;
L_53da10:;
  x[8] = x[8] + (x[25] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d9c0;
  x[9] = (uint32_t)(0x40ULL);
  goto L_53d9cc;
L_53da30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1988))), 4); x[10] = (uint64_t)t; }
L_53da34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52878UL)), 1); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2160))), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (1988))), &t, 4); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_53da68;
  x[10] = (uint32_t)((uint32_t)x[12] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (2160))), &t, 4); }
  if ((!fz && fn == fv)) goto L_53da80;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (2168))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (2160))), &t, 4); }
  goto L_53da80;
L_53da68:;
  x[10] = (uint32_t)((uint32_t)x[12] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (2160))), &t, 4); }
  if (!fz) goto L_53da80;
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2168))), &t, 1); }
L_53da80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5287cUL)), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52874UL)), 4); x[11] = (uint64_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((((uint32_t)x[12] >> 0) & 1) == 0) goto L_53dab0;
  x[11] = (uint32_t)((uint32_t)x[11] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (2164))), &t, 4); }
  if ((!fz && fn == fv)) goto L_53dac8;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (2172))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (2164))), &t, 4); }
  goto L_53dac8;
L_53dab0:;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (2164))), &t, 4); }
  if (!fz) goto L_53dac8;
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (2172))), &t, 1); }
L_53dac8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[24] + (352));
  if ((fn != fv)) goto L_53dbbc;
  x[22] = 0ULL;
  x[25] = (uint32_t)(0x18ULL);
  x[26] = (uint32_t)(0xeULL);
  goto L_53daf4;
L_53dae4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[22] = x[22] + (1);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53dbbc;
L_53daf4:;
  x[9] = x[8] + (x[22] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53db18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (424))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (423))), 1); x[11] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  goto L_53db1c;
L_53db18:;
  x[21] = (uint32_t)(0ULL);
L_53db1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[9] + (32));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  if ((fn != fv)) goto L_53db60;
L_53db50:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  x[21] = (uint32_t)x[21];
  x[9] = x[9] + x[10];
  if (!fz) goto L_53db50;
L_53db60:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[28] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_53dae4;
  x[21] = x[9] + (20);
L_53db6c:;
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[26] : (uint64_t)(x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  x[21] = x[21] + x[8];
  if (!fz) goto L_53db6c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  goto L_53dae4;
L_53dbbc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6648))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)((uint32_t)x[24] + (332));
  x[2] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0xaULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x540d44UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_540d44
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x9ULL);
  x[21] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[25] = (uint64_t)t; }
  if ((uint32_t)x[25] == 0) goto L_53dcc0;
  x[21] = (uint32_t)((uint32_t)x[24] + (333));
  x[22] = x[9] + (20);
  x[26] = (uint32_t)(0x18ULL);
  x[28] = (uint32_t)(0xeULL);
L_53dc74:;
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x28ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = x[22];
  x[6] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[28] : (uint64_t)(x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[25] = (uint64_t)r; }
  x[25] = (uint32_t)x[25];
  x[22] = x[22] + x[8];
  if (!fz) goto L_53dc74;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_53dcc0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6652))), 2); x[9] = (uint64_t)(int64_t)t; }
  if (x[9] == 0) goto L_53ddb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6648))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[4] = x[9] - x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53ddb0;
  x[9] = (uint32_t)(0x1b23ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914824UL) + (x[4] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 4); x[5] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfffffffffffffff6ULL);
  x[21] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[2] = (uint32_t)((uint32_t)x[21] + (54));
  x[1] = (uint32_t)(0xc5ULL);
  x[3] = (uint32_t)(0xaULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x540d44UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_540d44
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (2164))), 4); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)(0x65ULL);
  x[25] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[25] = (uint64_t)t; }
  if ((uint32_t)x[25] == 0) goto L_53ddb0;
  x[8] = (uint32_t)((uint32_t)x[22] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfcULL);
  x[21] = (uint32_t)((uint32_t)x[21] + (45));
  x[22] = x[9] + (20);
  x[26] = (uint32_t)(0x18ULL);
  x[23] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[27] = (uint32_t)(0xeULL);
L_53dd68:;
  x[1] = (uint32_t)(0xbaULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[5] = x[22];
  x[7] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[27] : (uint64_t)(x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[25] = (uint64_t)r; }
  x[25] = (uint32_t)x[25];
  x[22] = x[22] + x[8];
  if (!fz) goto L_53dd68;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_53ddb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[8] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[22] = x[8] + x[9];
  x[21] = x[22] + (20);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[22] = x[22] + (34);
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[5] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6948))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53df34;
  x[20] = (uint32_t)((uint32_t)x[24] + (337));
  x[23] = (uint32_t)((uint32_t)x[24] + (367));
  x[24] = (uint32_t)(0x7575ULL);
  x[28] = (uint32_t)(0xf4f5ULL);
  x[26] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x750000ULL);
  x[27] = (uint32_t)(0x1b22ULL);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | 0xfff40000ULL);
L_53de4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53deb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6948))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53df00;
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[5] = x[22];
  x[7] = (uint32_t)((uint32_t)x[24]);
  goto L_53defc;
L_53deb0:;
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[7] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x22ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[22];
L_53defc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_53df00:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53df34;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53df34;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  x[25] = (uint32_t)((uint32_t)x[25] + (-1));
  x[20] = (uint32_t)((uint32_t)x[20] + (-15));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[28]);
  x[23] = (uint32_t)((uint32_t)x[23] + (15));
  goto L_53de4c;
L_53df34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53e2c0;
L_53df54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x24ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  x[11] = x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[10] = (uint64_t)t; }
  x[11] = x[11] + (20);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53e2a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[26] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  x[27] = 0ULL;
  x[20] = (uint32_t)(0x18ULL);
  x[21] = x[9] + (20);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[22] = (uint64_t)t; }
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[22] != 0) goto L_53e074;
  goto L_53e05c;
L_53dfb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[5] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b18ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[11] = (uint64_t)t; }
  x[3] = (uint32_t)(0x54ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[11] + (-5));
  x[6] = (uint32_t)((uint32_t)x[9] >> 1);
  x[9] = (uint32_t)((uint32_t)x[10] >> 1);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0x7f00ULL) | (((uint32_t)x[9] << 8) & 0x7f00ULL));
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0x7f0000ULL) | (((uint32_t)x[8] << 16) & 0x7f0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2cULL);
  x[5] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[8] + (178));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5409bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawMildWindowPmiiiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[27] = x[27] + (1);
  x[24] = x[20];
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  x[20] = (uint32_t)(0x18ULL);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53e2a0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_53e074;
L_53e05c:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[23]), &t, 8); }
L_53e074:;
  x[8] = x[8] + (x[27] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (80))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2020))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2016))), 4); x[9] = (uint64_t)t; }
  x[10] = x[10] + x[27] * x[20];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (4))), &t, 4); }
  if ((fn != fv)) goto L_53e0ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (80))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[27] * x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (8))), &t, 4); }
L_53e0ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_53e0c8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[23]), &t, 8); }
L_53e0c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[23] = x[27] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (80))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b23ULL);
  x[8] = x[8] + x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + x[27] * x[20];
  x[13] = (uint32_t)(0xaaabULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2054))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914620UL) + (x[27] << 1))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2020))), 4); x[9] = (uint64_t)t; }
  x[13] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[13]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2016))), 4); x[8] = (uint64_t)t; }
  x[10] = x[11] + x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1480))), 1); x[3] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[10] >> 2)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[13] >> 35;
  if ((fz || fn != fv)) goto L_53e16c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 1)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  goto L_53e170;
L_53e16c:;
  x[8] = (uint32_t)(0x2ULL);
L_53e170:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914818UL) + (x[8] << 2))), 4); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20] + (5));
  x[2] = (uint32_t)((uint32_t)x[25] + (183));
  x[4] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0x18aULL);
  x[0] = x[19];
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914818UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20] + (61));
  x[2] = (uint32_t)((uint32_t)x[25] + (206));
  x[3] = (uint32_t)(0xbULL);
  x[8] = x[8] + x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[4] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x540d44UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_540d44
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20] + (15));
  x[2] = (uint32_t)((uint32_t)x[25] + (204));
  x[3] = (uint32_t)(0x34ULL);
  x[8] = x[8] + x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2ULL);
  x[7] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2020))), 4); x[6] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540ff8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Draw_DmeBarPmiiiiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20] + (12));
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (32))), &t, 8); }
  x[8] = x[8] + x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[25] + (203));
  x[25] = (uint32_t)(0x2080ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2054))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (40))) + 4), &t, 4); }
  x[20] = x[24];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53dfb8;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[24] = (uint64_t)t; }
  x[22] = (uint32_t)(0ULL);
L_53e238:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (1896))), 4); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = x[8] & 0xf80ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[9] = (uint32_t)(((uint32_t)x[8] >> 25) & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 6) & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] ^ (uint32_t)x[25]);
  x[7] = (uint32_t)((uint32_t)x[8] | 0x200000ULL);
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  x[24] = (uint32_t)((uint32_t)x[24] + (4));
  x[8] = x[8] + (x[27] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2054))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53e238;
  goto L_53dfb8;
L_53e2a0:;
  x[1] = x[8] + (1384);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53e2e0;
L_53e2c0:;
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
L_53e2e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53e2c0;
  x[9] = x[9] & 0x3ULL;
  x[10] = (uint32_t)(0x74ULL);
  x[8] = x[8] + x[9] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1832))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549f5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12MessageWidthis
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b23ULL);
  x[10] = (uint32_t)((uint32_t)x[0] + (100));
  x[11] = (uint32_t)(0xaaabULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[21] = x[19] + (8);
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[10] = (uint32_t)(0x1cULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[1] = x[8] + (1384);
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  x[22] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (120))), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[27] = (uint64_t)t; }
  if ((uint32_t)x[27] == 0) goto L_53e40c;
  x[28] = (uint32_t)(0ULL);
  x[24] = x[8] + (20);
  x[26] = (uint32_t)((uint32_t)x[23] + (-8));
  x[20] = (uint32_t)((uint32_t)x[23] + (-42));
  x[25] = (uint32_t)(0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53e3dc;
  goto L_53e3f4;
L_53e398:;
  x[8] = (uint32_t)(0x2aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 2); }
L_53e3a0:;
  x[6] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)(0x12ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)(0ULL);
  x[5] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (14);
  if (fz) goto L_53e40c;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53e3f4;
L_53e3dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53e3a0;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53e404;
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[24] + (12))), &t, 1); }
  goto L_53e3a0;
L_53e3f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53e398;
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[24] + (8))), &t, 2); }
  goto L_53e3a0;
L_53e404:;
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[24] + (12))), &t, 1); }
  goto L_53e3a0;
L_53e40c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)(0x18aULL);
  x[2] = (uint32_t)(0x12ULL);
  x[4] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[1] = x[8] + (1384);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[20] = x[19] + (16);
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[20];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[9] = (uint64_t)t; }
  x[1] = x[8] + (1384);
  x[9] = x[9] & 0x3ULL;
  x[9] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2020))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 5);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[21] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x210000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  x[0] = x[20];
  x[12] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  x[12] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)(0xc060ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x40600000ULL);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  x[8] = x[13] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  x[8] = (uint32_t)(0x8040ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x40400000ULL);
  x[10] = (uint32_t)((uint32_t)x[12] + (65536));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x220000ULL);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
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
  x[1] = x[8] + (1384);
  sp = sp + (144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53d894(0x53d894UL, (void *)&asm_53d894);
