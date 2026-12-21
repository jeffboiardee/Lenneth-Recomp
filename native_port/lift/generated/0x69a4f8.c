#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z20PrismicMissile_PartsPv @ 0x59a4f8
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

static lift_x01 asm_59a4f8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[24] = x[0];
  x[1] = (uint32_t)(0x5aULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[25] = (uint64_t)t; }
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5455d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CamDefencerP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (59))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_59a56c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (59))), &t, 1); }
  if (!fz) goto L_59ac28;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x9bULL);
  x[3] = (uint32_t)(0x58ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
L_59a56c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (798))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (88))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[12] = (uint64_t)t; }
  x[8] = x[12] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  if (!fz) goto L_59a63c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (82))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (68))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (64))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (66))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[14] = (uint32_t)(((uint32_t)x[14] >> 25) & 0x3fULL);
  x[14] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (72))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (74))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[14] >> 6));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (80))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (78))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[17]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (68))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[12]);
  x[11] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[15]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[15] = (uint32_t)x[15];
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17]);
  if ((fz || fn != fv)) goto L_59a64c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (76))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[14] << 16);
  x[1] = (uint32_t)((uint32_t)x[13] + (40));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[24] + (82))), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[16]);
  x[17] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[17] / (int32_t)(uint32_t)x[0]) : 0);
  x[0] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[15]);
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[17]);
  x[0] = (uint32_t)(0xffffULL);
  x[13] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[14] - (uint64_t)((int32_t)(uint32_t)x[13] >> 16));
  x[14] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (12))), &t, 4); }
  goto L_59a688;
L_59a63c:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (8))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[2] = (uint64_t)t; }
  goto L_59a734;
L_59a64c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (62))), 2); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[16]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (12))), &t, 4); }
  x[13] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[13] << 16);
  x[13] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[15]) : 0);
  x[15] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[12]);
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[15]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[13]);
  x[15] = (uint32_t)(0xffffULL);
  x[15] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[14] - (uint64_t)((int32_t)(uint32_t)x[13] >> 16));
L_59a688:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (84))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (60))), 2); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[14] + (1024));
  x[14] = (uint32_t)((uint32_t)x[14] & 0xfffULL);
  x[17] = (uint32_t)((uint32_t)x[17] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[17] << 1))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)(0x1b26ULL);
  x[0] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12] * (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[17] << 0))), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[16]);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[10] + (4095));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[2] = (uint32_t)((uint32_t)x[11] - (uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_59a71c;
  x[11] = x[25] + (186);
  x[9] = 0ULL;
  x[10] = x[11];
L_59a6f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10] + (-6)), 4); x[12] = (uint64_t)t; }
  x[10] = x[10] + (-6);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (-2))), 2); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (4))), &t, 2); }
  x[11] = x[25] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (222))), 1); x[12] = (uint64_t)t; }
  x[9] = x[9] + (-1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1fULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (223))), &t, 1); }
  x[11] = x[10];
  if (!fz) goto L_59a6f0;
L_59a71c:;
  x[9] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[25]), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[25] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[25] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (192))), &t, 1); }
L_59a734:;
  x[8] = x[8] + (128);
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (66))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (78))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[10] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[12]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (1024));
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] >> 10);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 38)) >> 48));
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 1));
  x[10] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[21] = (uint32_t)((uint32_t)x[14] - ((uint32_t)x[10] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (96))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (238))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (239))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (240))), 1); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[16] = (uint64_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 10);
  x[19] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[9]);
  x[15] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[12]);
  x[8] = 0ULL;
  x[23] = (uint32_t)((uint32_t)x[11] >> 5);
  x[28] = (uint32_t)((uint32_t)x[10] >> 5);
  x[17] = (uint32_t)((uint32_t)x[9] >> 5);
  x[13] = x[25] + (193);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (16))), &t, 8); }
L_59a804:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_59a820;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[8] << 0))), 1); x[14] = (uint64_t)t; }
  x[12] = x[8] + (1);
  x[8] = x[12];
  if ((uint32_t)x[14] != 0) goto L_59a804;
  goto L_59a824;
L_59a820:;
  x[12] = (uint32_t)((uint32_t)x[8]);
L_59a824:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[25] = x[27];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (64))), &t, 8); }
  if ((fn != fv)) goto L_59aa80;
  x[11] = (uint32_t)(((uint32_t)x[11] >> 5) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (56))) + 4), &t, 4); }
  x[13] = (uint32_t)(((uint32_t)x[10] >> 5) & 0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[10] = (uint64_t)t; }
  x[14] = (uint32_t)(((uint32_t)x[9] >> 5) & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[12]);
  x[22] = 0ULL;
  x[26] = x[10] + (10);
  x[20] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[14]);
  x[27] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[13]);
  x[24] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[8] = x[9] + (-1);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (48))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
L_59a870:;
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((sp + (80))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (-4))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (88))), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[17]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[2] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[28] & 0xffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (66))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (78))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[23] & 0xffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xff00ULL) | (((uint32_t)x[15] << 8) & 0xff00ULL));
  x[15] = (uint32_t)((uint32_t)x[15] << 6);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  x[5] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[27] / (int32_t)(uint32_t)x[2]) : 0);
  x[16] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  x[15] = (uint32_t)((uint32_t)x[15] & 0x3f00ULL);
  x[12] = (uint32_t)((uint32_t)x[12] << 8);
  x[17] = (uint32_t)((uint32_t)x[16] >> 2);
  x[0] = (uint32_t)((uint32_t)x[5] & 0xffULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0x3fULL) | (((uint32_t)x[23] >> 2) & 0x3fULL));
  x[11] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
  x[28] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[20] / (int32_t)(uint32_t)x[2]) : 0);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0x3f0000ULL) | (((uint32_t)x[17] << 16) & 0x3f0000ULL));
  x[17] = (uint32_t)((uint32_t)x[0] << 6);
  x[11] = (uint32_t)((uint32_t)x[11] + (1024));
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xff0000ULL) | (((uint32_t)x[16] << 16) & 0xff0000ULL));
  x[16] = (uint32_t)((uint32_t)x[28] & 0xffULL);
  x[23] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[2]) : 0);
  x[17] = (uint32_t)((uint32_t)x[17] & 0x3f00ULL);
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[16] >> 2);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0x3fULL) | (((uint32_t)x[23] >> 2) & 0x3fULL));
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0x3f0000ULL) | (((uint32_t)x[1] << 16) & 0x3f0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 4), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] >> 10);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 38)) >> 48));
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 1));
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[2] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[21] << 16));
  x[21] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (96))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[23] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1384))), 8); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xff00ULL) | (((uint32_t)x[0] << 8) & 0xff00ULL));
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 10);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xff0000ULL) | (((uint32_t)x[16] << 16) & 0xff0000ULL));
  x[16] = x[9] + (40);
  x[19] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[8]);
  x[3] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[3] << 16));
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[12] + (1384))), &t, 8); }
  x[12] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[19] << 16));
  x[10] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[21] << 16));
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[3]));
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[9] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[9] + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[9] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[9] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[9] + (16))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[16] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3aULL);
  x[11] = x[12] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[9] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[22] = x[22] + (1);
  x[26] = x[26] + (6);
  x[11] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 8); x[11] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[16] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[11] = (uint64_t)t; }
  x[12] = x[11] + (40);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[11] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[11] + (24))) + 4), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[11] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[11] + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[9] << 16));
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[11] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[11] + (16))) + 4), &t, 4); }
  x[9] = x[10] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[11] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[11] + (8))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[11] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[28]);
  x[28] = (uint32_t)((uint32_t)x[5]);
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[8]);
  x[11] = (x[11] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[16] + (40))), &t, 8); }
  x[20] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[9] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  x[16] = (uint32_t)((uint32_t)x[9]);
  if (!fz) goto L_59a870;
L_59aa80:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[23] = (uint64_t)t; }
  x[4] = 0ULL;
  x[9] = x[23] + (16);
  x[0] = x[23];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = (x[23] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[10] + (40))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_59abb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (88))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59abb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_59abb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[3] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10] * (uint32_t)x[9]);
  x[1] = x[24];
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9181a6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_59abb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (89))), 1); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[6] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (86))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x3cULL);
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x59a3b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_CircleHitMarkP11CHAR_ACTIONiiiiiS0_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xb8ULL);
  x[3] = (uint32_t)(0x70ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xf0ULL);
  x[0] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_59abc0;
  x[1] = (uint32_t)((uint32_t)x[19] << ((uint32_t)x[0] & 31));
  x[0] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
  goto L_59abc0;
L_59abb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_59abf0;
L_59abc0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (88))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (232))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (236))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b39ULL);
  x[8] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2))), &t, 1); }
L_59abf0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_59ac08;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (192))), &t, 1); }
  if (!fz) goto L_59ac28;
L_59ac08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
L_59ac28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59ac58;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_59ac58:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_59a4f8(0x59a4f8UL, (void *)&asm_59a4f8);
