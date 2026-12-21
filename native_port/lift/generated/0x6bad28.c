#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5bad28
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

static lift_x01 asm_5bad28(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-336);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  x[29] = sp + (320);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[2] = (uint64_t)t; }
  x[27] = 0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (88))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (88))) + 4), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (110))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (40))), 8); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (96))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (96))) + 4), 4); x[15] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (106))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (108))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((sp + (88))), &t, 8); }
  x[16] = (uint32_t)((uint32_t)x[9] >> 10);
  x[17] = (uint32_t)((uint32_t)x[14] >> 10);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (114))), &t, 2); }
  x[16] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (116))), &t, 2); }
  x[17] = (uint32_t)((uint32_t)x[16] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (88))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] + (255));
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[13] + (255));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[14] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[13]));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  x[8] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (96))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (92))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[0] + (92))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (100))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(((sp + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (104))) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (421))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 8); x[21] = (uint64_t)t; }
  x[23] = (uint32_t)(0ULL);
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 9));
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 9));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  x[22] = x[8] + (1120);
  x[25] = (uint32_t)((uint32_t)x[9] + (8));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (100))), &t, 4); }
  goto L_5baee0;
L_5bae24:;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[28] + x[27];
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (14))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[9] & 31)));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24]) + 4), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (12))), &t, 2); }
  x[3] = sp + (144);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[20]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (14))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[12] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  x[12] = (uint32_t)(0x101ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000ULL);
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[11] >> 8);
  x[4] = sp + (120);
  x[5] = sp + (140);
  x[26] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24]) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint64_t)t; }
  x[0] = x[22];
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[4] = (uint32_t)((uint32_t)x[25]);
  x[5] = x[21];
  x[6] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((sp + (140))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
L_5baed4:;
  x[27] = x[27] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x900ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5baf0c;
L_5baee0:;
  x[26] = x[28] + x[27];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (22))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5baed4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (18))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (16))), &t, 2); }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_5bae24;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (22))), &t, 2); }
  goto L_5baed4;
L_5baf0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  if ((fc && !fz)) goto L_5bbb74;
  x[10] = 0x5baf4cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919662UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[28] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (96))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919662UL);
  switch (x[10]) { case 0x5baf4cULL: goto L_5baf4c; case 0x5bb164ULL: goto L_5bb164; case 0x5bb1c8ULL: goto L_5bb1c8; case 0x5bb3acULL: goto L_5bb3ac; case 0x5bb3f4ULL: goto L_5bb3f4; case 0x5bb474ULL: goto L_5bb474; case 0x5bb688ULL: goto L_5bb688; case 0x5bb884ULL: goto L_5bb884; case 0x5bbb50ULL: goto L_5bbb50; default: abort(); }  // jump table
L_5baf4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[20] = (uint64_t)t; }
  x[25] = x[19];
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[19] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)(0x3caULL);
  x[21] = x[20] + x[19] * x[8];
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[22] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (92))), 4); x[23] = (uint64_t)t; }
  x[24] = x[0];
  x[1] = (uint32_t)(0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (512))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (96))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (516))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (100))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (520))), &t, 4); }
  x[0] = (uint32_t)(0xffffffffffffffc0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (516))), 4); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[0] << 10));
  x[0] = (uint32_t)(0xffffffffffffffd0ULL);
  x[1] = (uint32_t)(0x30ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (524))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (520))), 4); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[0] << 10));
  x[0] = (uint32_t)(0xfffffffffffffffcULL);
  x[1] = (uint32_t)(0x58ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (528))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[0] << 10));
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (532))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] << 10);
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (536))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] << 10);
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (540))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[11] = (uint32_t)((uint32_t)x[0] << 10);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (544))), &t, 4); }
  if ((fn != fv)) goto L_5bb658;
  x[15] = (uint32_t)(0x3caULL);
  x[15] = x[20] + x[19] * x[15];
  x[8] = 0ULL;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[22] + (-75));
  x[12] = (uint32_t)(-(uint32_t)x[22]);
  x[13] = (uint32_t)(0x38ULL);
  x[14] = (uint32_t)(0xe0ULL);
  x[15] = x[15] + (2);
  x[16] = (uint32_t)(0x200020ULL);
  goto L_5bb11c;
L_5bb038:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (536))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (540))), 4); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[24] + (548))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[14]);
  x[3] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[14]);
  x[2] = (uint32_t)((uint32_t)x[0] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[0]));
  x[4] = (uint32_t)((uint32_t)x[3] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 8));
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[3]));
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 8));
  x[3] = (uint32_t)(0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[24] + (536))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (540))), &t, 4); }
L_5bb07c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (512))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (524))), 4); x[5] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (516))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (528))), 4); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[3]) : (uint64_t)(uint32_t)x[3]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (520))), 4); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[2]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (532))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  x[1] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[1]) : (uint64_t)(uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[1] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  x[4] = (uint32_t)((uint32_t)x[4] >> 10);
  x[11] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[24] + (536))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (540))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (544))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)(x[17]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (516))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (1);
  x[11] = (uint32_t)((uint32_t)x[11] >> 10);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (320))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (520))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 10);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (640))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (536))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (512))), 8); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (544))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (520))), 4); x[17] = (uint64_t)t; }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[24] + (512))), &t, 8); }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[24] + (520))), &t, 4); }
  if (fz) goto L_5bb658;
L_5bb11c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[15] + (x[8] << 1);
  if ((fn == fv)) goto L_5bb038;
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (536))), 4); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] << 1));
  x[1] = (uint32_t)((uint32_t)x[1] << 7);
  x[3] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[0]) : 0);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[24] + (548))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[1]);
  x[4] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (540))), 4); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] << 7);
  x[1] = (uint32_t)(((uint32_t)x[1]) ? (uint64_t)((int32_t)(uint32_t)x[4] / (int32_t)(uint32_t)x[1]) : 0);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[24] + (550))), &t, 2); }
  goto L_5bb07c;
L_5bb164:;
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5bc520UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5bc520
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5346cUL)), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5bbdf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (258))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (256))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[20] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[21]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20] * (uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  if ((uint32_t)x[0] == 0) goto L_5bbba0;
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  x[9] = (uint32_t)(0x34ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  goto L_5bbba4;
L_5bb1c8:;
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (88))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[10] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (421))), 1); x[9] = (uint64_t)t; }
  x[20] = x[19] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0x68ULL);
  x[23] = x[10] + (642);
  x[24] = (uint32_t)((uint32_t)x[9] + (8));
  x[8] = x[8] + (x[11] << 3);
  x[25] = x[8] + (160);
  x[26] = (uint32_t)(0x380ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (326))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5bb22c;
L_5bb214:;
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
L_5bb218:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[22] = (uint64_t)r; }
  x[22] = (uint32_t)x[22];
  x[23] = x[23] + (970);
  if (fz) goto L_5bb318;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (326))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5bb214;
L_5bb22c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (324))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5bb240;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (324))), &t, 2); }
  goto L_5bb218;
L_5bb240:;
  x[8] = x[23] + (-642);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[3] = sp + (144);
  x[4] = sp + (120);
  x[5] = sp + (140);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = x[23] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 1);
  x[10] = x[8] + (-640);
  x[11] = x[8] + (-320);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[0] = (uint64_t)t; }
  x[19] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (10));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x380ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[26]));
  x[27] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (320))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (322))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (327))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[27] >> 4));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[11] << 3))), 8); x[5] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[0] = x[25];
  x[4] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5bb2f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  goto L_5bb218;
L_5bb2f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (326))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (326))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  goto L_5bb218;
L_5bb318:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  x[9] = (uint32_t)(0xec4fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[21] << 2));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x4ec40000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (138))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11564UL)), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xb11000UL);
  if ((!fz && fn == fv)) goto L_5bb388;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2632))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4048))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53460UL)), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
L_5bb388:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5bbdfc;
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5bc520UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5bc520
  goto L_5bbdfc;
L_5bb3ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5bc520UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5bc520
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (33))), &t, 1); }
  if (!fc) goto L_5bbdf4;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53464UL)), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (33))), &t, 1); }
  goto L_5bb67c;
L_5bb3f4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (122))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b2cULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (-32));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (122))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (134))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 26) & 0x1fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[1] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 53));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5bc520UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5bc520
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (134))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (136))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (134))), &t, 2); }
  if ((!fz && fn == fv)) goto L_5bbdfc;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (134))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b2bULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  goto L_5bbb44;
L_5bb474:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53468UL)), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5bbdf4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 4), 4); x[23] = (uint64_t)t; }
  x[21] = (uint32_t)(0x1cULL);
  x[8] = (uint32_t)(0x32ULL);
  x[22] = (uint32_t)(0xe80ULL);
  x[20] = (uint32_t)(0x180ULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x5ULL);
  x[0] = x[28];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9196baUL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9196d4UL);
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0x9196baUL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x9196d4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(0x41ULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0xbULL);
  x[0] = x[28];
  x[1] = x[24];
  x[2] = x[25];
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(0x50ULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x11ULL);
  x[0] = x[28];
  x[1] = x[24];
  x[2] = x[25];
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(0x5fULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x17ULL);
  x[0] = x[28];
  x[1] = x[24];
  x[2] = x[25];
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)(0x6eULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x1dULL);
  x[0] = x[28];
  x[1] = x[24];
  x[2] = x[25];
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[1] = x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(0x7dULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0x23ULL);
  x[0] = x[28];
  x[2] = x[25];
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9196f4UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9196f4UL)) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x919714UL)), 8); x[8] = (uint64_t)t; }
  x[3] = sp + (144);
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (144))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (144))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (176))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_5bb678;
L_5bb658:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x68ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (112))), &t, 2); }
  if ((fn != fv)) goto L_5bbdf4;
L_5bb678:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
L_5bb67c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  goto L_5bbdf4;
L_5bb688:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (110))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5bb69c;
  x[8] = (uint32_t)((uint32_t)x[8] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (110))), &t, 2); }
L_5bb69c:;
  x[1] = (uint32_t)(0x7ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5bc520UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5bc520
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (126))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (132))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (12));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (24));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x140ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (126))), &t, 2); }
  x[8] = (uint32_t)(0x140ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[10] + (2));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (132))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (138))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5bbdfc;
  x[8] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x8000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (110))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (96))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x1b2bULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xff0000ULL);
  x[1] = (uint32_t)(0x4bULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 4); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x91971cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[8] = (uint32_t)(0x58ULL);
  x[9] = (uint32_t)(0x48ULL);
  x[10] = (uint32_t)(0x38ULL);
  x[3] = (uint32_t)(0x70ULL);
  x[4] = (uint32_t)(0x50ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0xeULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x300ULL);
  x[9] = (uint32_t)(0xc8ULL);
  x[10] = (uint32_t)(0xb0ULL);
  x[11] = (uint32_t)(0x98ULL);
  x[1] = (uint32_t)(0xffe8ULL);
  x[3] = (uint32_t)(0xb0ULL);
  x[4] = (uint32_t)(0x80ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x10ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5bb81c;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915560UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x20ULL);
  x[23] = x[0];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x5bc6d8ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  x[9] = 0x5bc6d8ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (48))), &t, 4); }
L_5bb81c:;
  x[0] = (uint32_t)(0xb8ULL);
  x[3] = (uint32_t)(0x58ULL);
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91972cUL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91972cUL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91974cUL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91974cUL)) + 16), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91976cUL)), 16); v[3] = (u128)t; }
  x[3] = sp + (144);
  x[2] = (uint32_t)(0x4ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  x[4] = (uint32_t)(0ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((sp + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((sp + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((sp + (192))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (144))), &t, 16); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x91972cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  x[8] = (uint32_t)(0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (100))), &t, 4); }
  goto L_5bbdf4;
L_5bb884:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6ULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (138))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5bc520UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5bc520
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (122))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (126))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (48));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (122))), &t, 2); }
  if ((fn != fv)) goto L_5bb8cc;
  x[9] = (uint32_t)((uint32_t)x[9] + (-12));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (126))), &t, 2); }
L_5bb8cc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (132))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5bb8e8;
  x[9] = (uint32_t)((uint32_t)x[9] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (132))), &t, 2); }
L_5bb8e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[10] = (uint32_t)(0x1b2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[9] = x[8] * x[9];
  x[11] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 35);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[11] = x[19];
  x[19] = (uint32_t)(0x14ULL);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[19]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (33))), &t, 1); }
  if (!fz) goto L_5bb9c0;
  x[8] = (uint32_t)(0xc8ULL);
  x[20] = (uint32_t)(0x8ULL);
  x[22] = sp + (120);
  x[7] = sp + (144);
  x[0] = x[28];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[26]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xb115bcUL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (144))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (120))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp) + 8), &t, 8); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xb115bcUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[7] = sp + (144);
  x[5] = (uint32_t)(0xaULL);
  x[0] = x[28];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[26]);
  x[4] = (uint32_t)(0ULL);
  x[6] = x[21];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 4); x[8] = (uint64_t)t; }
L_5bb9c0:;
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)(0xcULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5bba3c;
  x[8] = (uint32_t)(0x358ULL);
  x[9] = (uint32_t)(0x90ULL);
  x[10] = (uint32_t)(0x70ULL);
  x[11] = (uint32_t)(0x68ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x60ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
L_5bba3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5bbdfc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[1] = (uint64_t)t; }
  x[0] = x[28];
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (254))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9196dcUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  x[19] = (uint32_t)(0x358ULL);
  x[20] = (uint32_t)(0x68ULL);
  x[21] = (uint32_t)(0x48ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x60ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x80ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x60ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x78ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x12c0000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (104))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (108))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (134))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (138))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b2dULL);
  x[10] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[28];
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_BgBlackOutP11CHAR_ACTIONbi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (33))), &t, 1); }
L_5bbb44:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  goto L_5bbdfc;
L_5bbb50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (33))), &t, 1); }
  if (!fc) goto L_5bbdf4;
  x[8] = (uint32_t)(0x9ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 2); }
  goto L_5bbdf4;
L_5bbb74:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  if ((!fz && fn == fv)) goto L_5bbdfc;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53470UL)), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  goto L_5bc4e8;
L_5bbba0:;
  x[8] = (uint32_t)(0ULL);
L_5bbba4:;
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[8] = (uint32_t)((uint32_t)x[10] >> 4);
  x[10] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (104))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (106))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (108))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (316))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[25] = 0ULL;
  x[11] = (uint64_t)&LIFT_DATA_AT(0xb11568UL) + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (72))), &t, 8); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xb11568UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb11578UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x915604UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc53474UL);
L_5bbc04:;
  x[28] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[28] - ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[12] = (uint32_t)(0xec4fULL);
  x[9] = (uint32_t)((0 - (uint32_t)x[10] * (uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x4ec40000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[1] = (uint64_t)t; }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[8] >> 63;
  x[8] = x[8] >> 38;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[12] = x[9] >> 63;
  x[9] = x[9] >> 38;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[3] = sp + (144);
  x[4] = sp + (120);
  x[5] = sp + (132);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[21] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10] * (uint32_t)x[11]);
  x[23] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[27]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (2))), &t, 2); }
  x[24] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  x[3] = sp + (140);
  x[4] = sp + (136);
  x[5] = sp + (132);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[28]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[7] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] << 16);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint64_t)((int32_t)(uint32_t)x[8] >> 15));
  x[9] = (uint32_t)((uint32_t)x[8] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] + (2048));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (124))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[7]), &t, 2); }
  x[8] = (uint32_t)(0x8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[26]);
  x[4] = (uint32_t)((uint32_t)x[28]);
  x[5] = (uint32_t)((uint32_t)x[25]);
  x[6] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0xc5347cUL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 8), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc5347cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5bbd40;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[24] = (uint64_t)t; }
  x[25] = x[25] + (5);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (316))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (106))), 2); x[8] = (uint64_t)t; }
  x[20] = x[20] + (34);
  x[22] = x[22] + (2);
  goto L_5bbc04;
L_5bbd40:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 4), 4); x[20] = (uint64_t)t; }
  x[19] = (uint32_t)(0x58ULL);
  x[21] = (uint32_t)(0x48ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x30ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x50ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[28] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (138))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (32))), &t, 1); }
L_5bbdf4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
L_5bbdfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[1] = (uint64_t)t; }
  x[3] = sp + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[4] = sp + (120);
  x[5] = sp + (140);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[8] = x[8] + (x[9] << 3);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[27] = x[8] + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5bc080;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5bc080;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[20] = (uint32_t)(0xec4fULL);
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | 0x4ec40000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[20]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[0] = (uint32_t)(0x12ULL);
  x[19] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[19]);
  x[0] = (uint32_t)(0x8ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (138))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[9] = (uint32_t)(0x415dULL);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xae4c0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[19]));
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[3] = x[8] >> 42;
  x[8] = (uint32_t)((uint32_t)x[9] << 5);
  x[21] = (uint32_t)(0xd8ULL);
  x[9] = (uint32_t)((uint32_t)x[11] << 6);
  x[15] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[21]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[8]));
  x[15] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 3));
  x[14] = (uint32_t)((uint32_t)x[12] + (127));
  x[11] = (uint32_t)((uint32_t)x[11] << 4);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(0x70ULL);
  x[13] = (uint32_t)((uint32_t)x[13] << 3);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[22]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[14] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[10] + (127));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[10]));
  x[4] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 7));
  x[8] = (uint32_t)((uint32_t)x[11] >> 7);
  x[9] = (uint32_t)((uint32_t)x[13] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[23] = (uint32_t)(0x3ULL);
  x[0] = x[27];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xeULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (138))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[20]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[20] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[26]);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (138))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[26]);
  x[9] = (uint32_t)(0xaaabULL);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[25]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[19]));
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[3] = x[8] >> 41;
  x[8] = (uint32_t)((uint32_t)x[9] << 5);
  x[9] = (uint32_t)((uint32_t)x[11] << 6);
  x[16] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[21]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[8]));
  x[16] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 3));
  x[14] = (uint32_t)((uint32_t)x[12] + (127));
  x[11] = (uint32_t)((uint32_t)x[11] << 4);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] << 3);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[22]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[14] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[24]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[24] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[10] + (127));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[10]));
  x[4] = (uint32_t)(((uint32_t)x[16] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 7));
  x[8] = (uint32_t)((uint32_t)x[11] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[0] = x[27];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (138))), 2); x[8] = (uint64_t)t; }
  goto L_5bc268;
L_5bc080:;
  x[24] = x[19];
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (134))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5bc268;
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[21] = x[27];
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (136))), 2); x[27] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[19]);
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[10] = (uint32_t)(0xc8ULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 10);
  x[17] = (uint32_t)(0x98ULL);
  x[22] = (uint32_t)(0xe0ULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x98ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(0xf0ULL);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  x[15] = (uint32_t)((uint32_t)x[10] + (127));
  x[3] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)(0x38ULL);
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[23]);
  x[16] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)(0x58ULL);
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[10] = (uint32_t)((uint32_t)x[12] + (127));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[15] = (uint32_t)((uint32_t)x[13] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[14] + (127));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  x[4] = (uint32_t)(((uint32_t)x[15] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[13] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[27] = (uint32_t)(0x3ULL);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (134))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[28] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (136))), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[19] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[28] >> 1));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[19]);
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[10] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 7);
  x[11] = (uint32_t)(0xc8ULL);
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[9] = x[9] >> 40;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1caULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(0x98ULL);
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[11] + (127));
  x[3] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[23]);
  x[9] = (uint32_t)((uint32_t)x[12] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[25]);
  x[11] = (uint32_t)((uint32_t)x[13] + (127));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[26]);
  x[12] = (uint32_t)((uint32_t)x[14] + (127));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[15] + (127));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[15]));
  x[4] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[12] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  goto L_5bc4e8;
L_5bc268:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5bc4e8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (144))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (140))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  x[20] = (uint32_t)(0xec4fULL);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 48) << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (144))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[19]), &t, 2); }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | 0x4ec40000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[20]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (142))), 2); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[0] = (uint32_t)(0x30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2))), &t, 2); }
  x[21] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (138))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (144))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)(0x101ULL);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (4))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (72))), 8); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 37);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | 0x10000ULL);
  x[3] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[7] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  x[4] = (uint32_t)(0x400ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (118))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (138))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[20]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[21] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[0]);
  x[3] = sp + (144);
  x[4] = sp + (120);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (116))), 2); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  x[5] = sp + (140);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[21] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (114))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (120))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (138))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (80))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[20]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[4] = (uint32_t)(0x400ULL);
  x[0] = x[27];
  x[7] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (120))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (118))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (48));
  x[9] = (uint32_t)((uint32_t)x[9] + (-6));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (120))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (118))), &t, 2); }
  if ((!fz && fn == fv)) goto L_5bc408;
  x[8] = (uint32_t)(0xa0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (118))), &t, 4); }
L_5bc408:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (126))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5bc4e8;
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (104))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (92))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (92))) + 4), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (106))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[19]);
  x[3] = sp + (144);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 1));
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] << 1));
  x[0] = (uint32_t)((uint32_t)x[8] >> 10);
  x[1] = (uint32_t)((uint32_t)x[9] >> 10);
  x[4] = sp + (120);
  x[5] = sp + (140);
  x[2] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (138))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (132))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[19] << 2));
  x[10] = (uint32_t)((uint32_t)x[10] << 5);
  x[11] = (uint32_t)(0xc8ULL);
  x[12] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[11]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[0] + (68));
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)(0xec4fULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x4ec40000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (124))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[12] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[3] = x[10] >> 37;
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[4] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] >> 7);
  x[9] = (uint32_t)(0x3ULL);
  x[0] = x[27];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[7] = (uint32_t)((uint32_t)x[6]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51abf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Draw_ParabolaPmiiiiihhhh
L_5bc4e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5bc51c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (336);
  return lift_x01{x[0], x[1]};
L_5bc51c:;
  abort();
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (92))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (92))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (100))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[24] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[1]);
  x[20] = x[0];
  x[22] = 0ULL;
  x[23] = (uint32_t)(0ULL);
  x[27] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[28] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  goto L_5bc5fc;
L_5bc568:;
  x[21] = x[24] + x[22];
  x[8] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)(0xfffffffffffffee0ULL);
  x[1] = (uint32_t)(0x120ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[0] = (uint32_t)(0xfffffffffffffee0ULL);
  x[1] = (uint32_t)(0x120ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (14))), &t, 2); }
  x[0] = (uint32_t)(0xfffffffffffffa00ULL);
  x[1] = (uint32_t)(0x600ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfffffffffffffa00ULL);
  x[1] = (uint32_t)(0x600ULL);
L_5bc5ac:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[27]);
  x[21] = x[24] + x[22];
  x[9] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[28]);
  x[0] = (uint32_t)(0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (96));
  x[0] = (uint32_t)(0x60ULL);
  x[1] = (uint32_t)(0xb0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (22))), &t, 2); }
L_5bc5f0:;
  x[22] = x[22] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x900ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5bc6bc;
L_5bc5fc:;
  x[26] = x[24] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (22))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5bc5f0;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5bc6bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5bc568;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5bc66c;
  x[21] = x[24] + x[22];
  x[8] = (uint32_t)(0x4ULL);
  x[0] = (uint32_t)(0xfffffffffffff900ULL);
  x[1] = (uint32_t)(0x700ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[0] = (uint32_t)(0xfffffffffffff900ULL);
  x[1] = (uint32_t)(0x700ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (14))), &t, 2); }
  x[0] = (uint32_t)(0xfffffffffffff700ULL);
  x[1] = (uint32_t)(0x900ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfffffffffffff700ULL);
  x[1] = (uint32_t)(0x900ULL);
  goto L_5bc5ac;
L_5bc66c:;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[21] = x[24] + x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (18))), &t, 2); }
  x[0] = (uint32_t)(0xfffffffffffffec0ULL);
  x[1] = (uint32_t)(0x140ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[0] = (uint32_t)(0x60ULL);
  x[1] = (uint32_t)(0x340ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (14))), &t, 2); }
  x[0] = (uint32_t)(0xffffffffffff6000ULL);
  x[1] = (uint32_t)(0xa000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfffffffffffff800ULL);
  x[1] = (uint32_t)(0x800ULL);
  goto L_5bc5ac;
L_5bc6bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5bad28(0x5bad28UL, (void *)&asm_5bad28);
