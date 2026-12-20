#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp20CampSkillStudyScrollEP10ACTIONDATA @ 0x4258f0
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

static lift_x01 asm_4258f0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[15] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff48UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1028UL)), 8); x[21] = (uint64_t)t; }
  x[11] = (uint32_t)(0xecULL);
  x[8] = x[10] + x[8] * x[11];
  x[19] = x[0];
  x[24] = x[8] + (-236);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4259c4;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[23] = x[19];
  x[8] = (uint32_t)(0ULL);
  x[11] = (uint32_t)((uint32_t)x[9] >> 23);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 0));
  x[11] = (uint32_t)(0x8889ULL);
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = x[10] >> 39;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int64_t)(uint32_t)x[9] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[23] + (16)), &t, 2); }
  x[23] = x[23] + (16);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (2))), &t, 4); }
  goto L_4259d0;
L_4259c4:;
  x[23] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (16)), 2); x[9] = (uint64_t)t; }
  x[23] = x[23] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 2); x[8] = (uint64_t)t; }
L_4259d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfd30UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[10] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[22] = (uint64_t)t; }
  x[27] = x[9] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[9] = (uint64_t)t; }
  x[28] = x[8] + x[10];
  if (!fz) goto L_425bdc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0280UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9029a0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (17))), &t, 1); }
  x[0] = sp + (16);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (28))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1099));
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (30))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-18));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x400ULL);
  x[0] = (uint32_t)((uint32_t)x[8] + (-1));
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp + (16);
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  x[8] = (uint32_t)(0x148ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x5c0000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (28))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[26] = x[22];
  x[22] = x[24] + (103);
  x[8] = x[8] + x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-1))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x40ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x42400cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_42400c
  x[0] = sp + (16);
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  x[8] = (uint32_t)(0x1b0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xbULL);
  x[25] = x[24];
  x[8] = x[8] + (-1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2df8UL)), 8); x[11] = (uint64_t)t; }
  x[24] = x[24] + (56);
  x[1] = (uint32_t)(0x40ULL);
  x[2] = x[21];
  x[9] = x[11] + x[8] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[3] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x42400cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_42400c
  x[0] = sp + (16);
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_425f38;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1290))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_425b98;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[9] = (uint64_t)r; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  if (fz) goto L_425ce0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_425ce0;
L_425b98:;
  x[8] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (2))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48d10UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
L_425bc8:;
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[15] = (uint64_t)t; }
  goto L_425f38;
L_425bdc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_425f38;
  x[8] = x[27] + x[28];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-1))), 1); x[8] = (uint64_t)t; }
  x[26] = x[24];
  if ((uint32_t)x[8] == 0) goto L_425e68;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1c0ffffULL);
  x[0] = sp + (16);
  x[4] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1099));
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[24] = x[15];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[0] >> 16);
  x[25] = (uint32_t)((uint32_t)x[10] + (20));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_425dd0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_425dd0;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[20] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[22] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d38UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (35))), &t, 1); }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_425d80;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2440))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0xdcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[25]);
  x[11] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (30))), &t, 2); }
  goto L_425dbc;
L_425ce0:;
  if ((uint32_t)x[9] == 0) goto L_425f68;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_425f68;
  x[8] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (208))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (208))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  x[8] = x[8] + x[24];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-1))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (-1))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48d10UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff48UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[8] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fde0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18SetBattleParamateriP9PARTYDATAPK12ITEMINITDATAb
  x[0] = (uint32_t)(0x6ULL);
  goto L_425bc8;
L_425d80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2440))), 8); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xdcULL);
  x[10] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[10] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffefULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 4); }
L_425dbc:;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  x[22] = x[12];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_425dd0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[9] = (uint64_t)t; }
  x[15] = x[24];
  if ((uint32_t)x[8] == 0) goto L_425e68;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_425e00;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_425e68;
L_425e00:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_425e24;
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_425e68;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c08UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xccULL);
  x[2] = (uint32_t)(0x26ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  goto L_425e54;
L_425e24:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xdcULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[25]);
  x[8] = x[20] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x30ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x424e88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp19SkillExplanationOutEsi
L_425e54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[17] = (uint64_t)t; }
  x[15] = x[24];
L_425e68:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_425f38;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_425f34;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[9] == 0) goto L_425ebc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
  x[9] = x[17] + (x[11] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_425f38;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffeffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
L_425ebc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[9] == 0) goto L_426050;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_425fd0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x20ULL);
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[11] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[17]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (12))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[17] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (16))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[17] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (20))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (24))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[17] + (16))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[17] + (20))), &t, 2); }
  goto L_42603c;
L_425f34:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_425f38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_426690;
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
L_425f68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_425f38;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xbcULL);
  x[10] = (uint32_t)(0x110ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x2cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)(0x28ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  goto L_425f38;
L_425fd0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xffffffffffffffe0ULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[10] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)(-(uint32_t)x[9]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[17]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (12))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (16))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[17] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (20))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[17] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (24))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (16))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (20))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
L_42603c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[17] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_425f38;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffeffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
L_426050:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  x[16] = x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 12) & 1) != 0) goto L_4260e8;
  if ((((uint32_t)x[9] >> 14) & 1) == 0) goto L_4261d8;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[10] = (uint64_t)(int64_t)t; }
  x[10] = x[20] + (x[10] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_426194;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4261d8;
  x[19] = x[15];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[15] = x[19];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[20] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_425f38;
L_4260e8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[20] + (x[9] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_426150;
  x[19] = x[15];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[15] = x[19];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[20] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_425f38;
L_426150:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9] + (8)), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (8);
  x[20] = x[15];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4262c8;
  x[10] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x100ULL);
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
L_426180:;
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[15] = x[20];
  goto L_425f38;
L_426194:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-9));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4261d8;
  x[9] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x100ULL);
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[1] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  x[19] = x[15];
  goto L_426648;
L_4261d8:;
  if ((((uint32_t)x[9] >> 15) & 1) != 0) goto L_42625c;
  if ((((uint32_t)x[9] >> 13) & 1) != 0) goto L_426290;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_426418;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_426204;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_426418;
L_426204:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[13] = x[20] + (x[8] << 4);
  x[12] = x[13];
  { int16_t t = 0; memcpy(&t, (const void *)(x[12] + (8)), 2); x[8] = (uint32_t)(int32_t)t; }
  x[12] = x[12] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[8] + (9));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_426398;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[12]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[19] = x[15];
  x[10] = x[20] + (x[9] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-9));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4265f8;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[10]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[20] + (x[9] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[10] = (uint64_t)t; }
  goto L_4265fc;
L_42625c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4262f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  x[21] = x[15];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x101ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_426320;
  x[9] = (uint32_t)((uint32_t)x[9] + (-240));
  goto L_426344;
L_426290:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 2); }
  if ((fn != fv)) goto L_426328;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[21] = x[15];
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x18ULL);
  x[11] = (uint32_t)(0x1e0ULL);
  goto L_426314;
L_4262c8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[15] = x[20];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3680UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  goto L_425f38;
L_4262f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[21] = x[15];
  x[8] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0x108ULL);
  x[11] = (uint32_t)(0xfe20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (16))), &t, 2); }
L_426314:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  goto L_42635c;
L_426320:;
  x[9] = (uint32_t)(0xf0ULL);
  goto L_426358;
L_426328:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  x[21] = x[15];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_426354;
  x[9] = (uint32_t)((uint32_t)x[9] + (240));
L_426344:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  goto L_42635c;
L_426354:;
  x[9] = (uint32_t)(0xff10ULL);
L_426358:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (20))), &t, 2); }
L_42635c:;
  x[8] = x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint32_t)((uint32_t)x[8] + (78));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[15] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  goto L_425f38;
L_426398:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_426418;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_426418;
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_426418;
  x[19] = x[15];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[15] = x[19];
  x[8] = x[20] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)(~(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[11] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_425f38;
L_426418:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_4264b8;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_426434;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_4264b8;
L_426434:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[20] + (x[9] << 4);
  x[11] = x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11] + (8)), 2); x[9] = (uint64_t)t; }
  x[11] = x[11] + (8);
  if ((uint32_t)x[9] == 0) goto L_426468;
  x[8] = (uint32_t)((uint32_t)x[9] + (-9));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[11] = x[20] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[11] + (8)), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = x[11] + (8);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_426614;
  x[19] = x[15];
  goto L_426628;
L_426468:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4264b8;
  x[19] = x[15];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[15] = x[19];
  x[8] = x[20] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[11] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_425f38;
L_4264b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_42655c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[28] << 0))), 1); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_42655c;
  x[8] = x[10] + (-1);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2df8UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xbULL);
  x[9] = x[16] + x[8];
  x[20] = x[15];
  x[12] = x[10] + x[8] * x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (103))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (10))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_426574;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ec0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  x[15] = x[20];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2010UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3680UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  goto L_425f38;
L_42655c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1290))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_425f38;
  x[19] = x[15];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4257f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp26CampSkillSelectPartyCancelEPv
  goto L_42664c;
L_426574:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[19] = (uint64_t)t; }
  x[12] = (uint32_t)(0xbULL);
  x[8] = x[10] + x[8] * x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (56))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48d10UL)), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (208))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fz || fn != fv)) goto L_426654;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ec0UL)), 8); x[9] = (uint64_t)t; }
  x[15] = x[20];
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac46c0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3680UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  goto L_425f38;
L_4265f8:;
  x[10] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
L_4265fc:;
  x[9] = x[17] + (x[9] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 2); }
  goto L_42663c;
L_426614:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[11]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[19] = x[15];
  x[10] = x[20] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[10] = (uint64_t)t; }
L_426628:;
  x[8] = x[17] + (x[8] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6))), &t, 2); }
L_42663c:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
L_426648:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_42664c:;
  x[15] = x[19];
  goto L_425f38;
L_426654:;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902998UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x2cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  goto L_426180;
L_426690:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4258f0(0x4258f0UL, (void *)&asm_4258f0);
