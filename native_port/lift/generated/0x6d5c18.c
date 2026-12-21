#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5d5c18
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

static lift_x01 asm_5d5c18(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1a13ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 3);
  x[25] = x[9] + (160);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (56))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_5d5c84;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[28] = (uint64_t)t; }
  goto L_5d5cc0;
L_5d5c84:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[12] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[19] + (32))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[12] + (160));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x400ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (54))), &t, 2); }
L_5d5cc0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[28] >> 8));
  x[3] = sp + (72);
  x[4] = sp + (68);
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[23] >> 8));
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[5] = sp + (64);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0x160ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x7878ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x780000ULL);
  x[7] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[0] * (uint32_t)x[9]);
  x[4] = (uint32_t)((uint32_t)x[8] + (1032));
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a13ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5d6014;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 2); }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_5d5e4c;
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (52))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x1eULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[26] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d5e48;
  { uint64_t t = (uint64_t)(0x5d605cULL); memcpy((void *)(x[0]), &t, 8); }
  x[9] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[0];
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[0] = sp + (72);
  x[1] = (uint32_t)(0x65ULL);
  x[23] = (uint32_t)(-((uint32_t)x[8] >> 7));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[28] & 0xffffff00ULL);
  x[0] = (uint32_t)(0xffffffffffffffc0ULL);
  x[8] = x[8] + (20);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff00ULL);
  x[1] = (uint32_t)(0x140ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[25] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[25] + (32))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[25] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[25] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (1024));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (54))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[25] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[25] + (44))) + 4), &t, 4); }
L_5d5e48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[23] = (uint64_t)t; }
L_5d5e4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[25] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[21] + (-8));
  x[2] = (uint32_t)((uint32_t)x[21] + (8));
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[4] = x[25];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5d5e90;
  x[1] = (uint32_t)((uint32_t)x[24] + (-8));
  x[3] = (uint32_t)((uint32_t)x[24] + (8));
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[4] = x[25];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5d6044;
L_5d5e90:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5d5ffc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (52))), &t, 4); }
  x[23] = (uint32_t)(0x1cULL);
  x[26] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x3e8ULL);
  x[10] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[20];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x91a398UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91a390UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x12ULL);
  x[9] = (uint32_t)(0xbb8ULL);
  x[10] = (uint32_t)(0x898ULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0x8ULL);
  x[0] = x[20];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x91a398UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91a390UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d5fcc;
  { uint64_t t = (uint64_t)(0x5d605cULL); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[8] = (uint64_t)t; }
  x[23] = x[0];
  x[0] = sp + (72);
  x[1] = (uint32_t)(0x65ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[28] & 0xffffff00ULL);
  x[0] = (uint32_t)(0xffffffffffffffc0ULL);
  x[8] = x[8] + (20);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff00ULL);
  x[1] = (uint32_t)(0x140ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[23] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[23] + (32))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[23] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91a388UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (54))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (44))), &t, 8); }
L_5d5fcc:;
  x[0] = (uint32_t)(0x9fULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfff4ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0x65ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xffecULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
L_5d5ffc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (792))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (58))), &t, 1); }
L_5d600c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5d6014:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5d6058;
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
L_5d6044:;
  x[8] = (uint32_t)((uint32_t)x[28] + (40960));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x641ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5d600c;
  goto L_5d6014;
L_5d6058:;
  abort();
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (54))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[2] = (uint64_t)t; }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  x[9] = (uint32_t)((uint32_t)x[9] + (56));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (54))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[8] = x[8] + (x[10] << 3);
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (32))), &t, 8); }
  x[0] = (uint32_t)((uint32_t)x[10] >> 8);
  x[1] = (uint32_t)((uint32_t)x[9] >> 8);
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[5] = sp + (12);
  x[20] = x[8] + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((sp + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x68ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[5] = (uint64_t)t; }
  x[0] = x[20];
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[8] + (3));
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (421))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff00ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)((uint32_t)x[10] << 9);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[6] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[4] = (uint32_t)((uint32_t)x[11] + (8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-5));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (52))), &t, 2); }
  if ((!fz && fn == fv)) goto L_5d618c;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5d618c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5d61b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_5d61b0:;
  abort();
  if (x[0] == 0) goto L_5d61c4;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 8); }
L_5d61c4:;
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5d5c18(0x5d5c18UL, (void *)&asm_5d5c18);
