#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap6DispBGEv @ 0x4df064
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

static lift_x01 asm_4df064(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[26] = (uint64_t)t; }
  x[24] = x[8] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x88ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x80000ULL);
  x[0] = sp;
  x[2] = (uint32_t)(0x2ULL);
  x[3] = (uint32_t)(0ULL);
  x[23] = x[10] + x[8];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(sp), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0xb09650UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4de81cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10CalcScreenEPN8xpLibgte7DVECTOREPNS0_7SVECTOREii
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (866))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (866))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (868))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x5050ULL);
  x[10] = (uint32_t)(0x4000ULL);
  x[11] = (uint32_t)(0x40ffULL);
  x[14] = (uint32_t)(((uint32_t)x[13] >> 29) & 0x3ULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[13] >> 2);
  x[8] = 0ULL;
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2e500000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x7fbd0000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x6d0000ULL);
  x[12] = (uint32_t)(0x4f00ULL);
  x[13] = (uint32_t)((uint32_t)x[13] | 0xffffff00ULL);
  x[14] = (uint32_t)(0x4fffULL);
L_4df13c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(sp), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (2))), 2); x[17] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (4))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (6))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[13]);
  x[3] = (uint32_t)((uint32_t)x[17] + (-26));
  x[4] = (uint32_t)((uint32_t)x[16] + (256));
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  x[17] = (uint32_t)((uint32_t)x[17] + (-10));
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[0]);
  x[6] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[19]);
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[2]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[19]);
  x[3] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[0]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[1]);
  x[26] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[19]);
  x[27] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[16]);
  x[28] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[0]);
  x[30] = (uint32_t)((uint32_t)x[26] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[19]);
  x[5] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[7]);
  x[6] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[7]);
  x[28] = (uint32_t)((uint32_t)x[27] + (4095));
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[30] : (uint64_t)((uint32_t)x[26]));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[4]);
  x[27] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[27]));
  x[28] = (uint32_t)((uint32_t)x[6] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[0]);
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[6]));
  x[28] = (uint32_t)((uint32_t)x[3] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[16]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[5] + (4095));
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[3]));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[30] = (uint32_t)((uint32_t)x[16] + (4095));
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[5]));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[7] + (4095));
  x[4] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[4] >> 12));
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[30] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((sp + (32))), &t, 2); }
  x[16] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[16] >> 12));
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[7]));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (34))), &t, 2); }
  x[16] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[4] >> 12));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[17]));
  x[15] = x[24] + x[8];
  x[26] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[26] >> 12));
  x[27] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[27] >> 12));
  x[6] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[6] >> 12));
  x[3] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[3] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (36))), &t, 2); }
  x[16] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[17] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (38))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[15] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[15] + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[15] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[15] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[15] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[15] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[15] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[16] = (uint64_t)t; }
  x[8] = x[8] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (256));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (38))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[16] = (uint64_t)t; }
  x[17] = x[16] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[15]), &t, 8); }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[23]), &t, 8); }
  if (!fz) goto L_4df13c;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (2))), 2); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(sp), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (4))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (6))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[14] + (16));
  x[16] = (uint32_t)((uint32_t)x[14] + (-8));
  x[14] = (uint32_t)((uint32_t)x[14] + (-152));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[0]);
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[19]);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[10]);
  x[1] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15] * (uint32_t)x[19]);
  x[15] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[0]);
  x[2] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[16] * (uint32_t)x[19]);
  x[16] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16] * (uint32_t)x[0]);
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[14] * (uint32_t)x[19]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[0]);
  x[14] = (uint32_t)((uint32_t)x[1] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[15] + (4095));
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[1]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[2] + (4095));
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[15]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[14] >> 12));
  x[12] = (uint32_t)(0x1a8ULL);
  x[1] = (uint32_t)((uint32_t)x[16] + (4095));
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[2]));
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[17] + (4095));
  x[5] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[15] >> 12));
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((0 - (uint32_t)x[19] * (uint32_t)x[14]));
  x[14] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[14]);
  x[1] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[2] >> 12));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[19]);
  x[2] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[15] >> 12));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[17]));
  x[4] = (uint32_t)((uint32_t)x[13] + (4095));
  x[16] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[0]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[0]) : 0);
  x[1] = (uint32_t)((0 - (uint32_t)x[19] * (uint32_t)x[15]));
  x[3] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[17] >> 12));
  x[16] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[16]);
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[13]));
  x[14] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[14]);
  x[17] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[0]) : 0);
  x[1] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[19]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (26))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[13] >> 12));
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((sp + (10))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
  x[14] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[0]) : 0);
  x[17] = (uint32_t)((0 - (uint32_t)x[19] * (uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (30))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[14]);
  x[14] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[17] / (int32_t)(uint32_t)x[0]) : 0);
  x[17] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[19]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (14))), &t, 2); }
  x[13] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[17] / (int32_t)(uint32_t)x[0]) : 0);
  x[14] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = x[24] + x[8];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((sp + (34))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (18))), &t, 2); }
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_4df44c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4df458;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4df458;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4df458;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0xefULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4df4b8;
  goto L_4df458;
L_4df44c:;
  x[17] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[15]);
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)((uint32_t)x[16]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4df4b8;
L_4df458:;
  x[8] = x[24] + x[8];
  x[17] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (960))), 1); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1a8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (961))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (962))), 1); x[17] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[8] + (26))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[16] = x[15] | 0x3ULL;
  x[10] = (x[10] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  x[10] = x[8] + (32);
L_4df4b8:;
  x[8] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[13]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4df58c;
  x[8] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (964))), 1); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1a8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (965))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (966))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (10))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4df510;
  x[14] = (uint32_t)((uint32_t)x[8] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 15));
  goto L_4df51c;
L_4df510:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xefULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4df530;
  x[14] = (uint32_t)(0ULL);
L_4df51c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (14))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[13] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[13] >> 15));
  goto L_4df544;
L_4df530:;
  x[15] = (uint32_t)(0xf0ULL);
  x[14] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[10] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[10] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (14))), &t, 2); }
L_4df544:;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[14] = (uint64_t)t; }
  x[15] = x[10] + (32);
  x[16] = x[14] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[10]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  x[10] = x[15];
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4df58c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4df59c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4df59c;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4df59c;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xefULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4df634;
  goto L_4df59c;
L_4df58c:;
  x[8] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[12]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4df634;
L_4df59c:;
  x[8] = (uint32_t)(0x38ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (964))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (965))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (966))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (18))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (960))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (24))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (961))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (25))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (962))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a8ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (20))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (34))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (26))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); x[8] = (uint64_t)t; }
  x[9] = x[10] + (40);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[11] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  x[10] = x[9];
L_4df634:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[10] - x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4df670;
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
L_4df670:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4df064(0x4df064UL, (void *)&asm_4df064);
