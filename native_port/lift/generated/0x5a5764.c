#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field18SetCharPrimPolyFT4EP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAffiiP11MAPINFODATA @ 0x4a5764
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

static lift_x01 asm_4a5764(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-128)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-128)) + 8), &t, 8); }
  sp = sp + (-128);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (32))), &t, 8); }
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
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (44))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (12))), 1); x[8] = (uint64_t)t; }
  x[22] = x[5];
  x[23] = (uint32_t)((uint32_t)x[4]);
  x[19] = (uint32_t)((uint32_t)x[3]);
  v[8] = v[1];
  v[9] = v[0];
  x[20] = x[2];
  x[24] = x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[0];
  if ((fc && !fz)) goto L_4a57e4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (45))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[10] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 6));
  goto L_4a5850;
L_4a57e4:;
  x[2] = sp + (44);
  x[3] = sp + (40);
  x[0] = x[21];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6c8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15RealTimeMoveTexEP8CHARDATAP14MOTION_TEXDATAR13pointchar_tagRt
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (252))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_4a5830;
  x[11] = (uint32_t)(0x30ULL);
  x[8] = x[9] + x[8] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 2); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[9] << 6);
  x[8] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[8]);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0x3fULL) | (((uint32_t)x[8] >> 4) & 0x3fULL));
  goto L_4a5850;
L_4a5830:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x30ULL);
  x[8] = x[9] + x[8] * x[12];
  x[11] = x[11] >> 5;
  x[11] = x[11] & 0x7feULL;
  x[8] = x[8] + x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[8] << 6);
L_4a5850:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1b89ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03f8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((fz) ? 1ULL : 0ULL);
  if ((((uint32_t)x[10] >> 6) & 1) != 0) goto L_4a58a8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  if ((((uint32_t)x[23] >> 0) & 1) != 0) goto L_4a58fc;
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  goto L_4a5910;
L_4a58a8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  if ((((uint32_t)x[23] >> 0) & 1) != 0) goto L_4a5944;
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 2); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[4] = lift_fbits((lift_f32(v[2]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[2]) + lift_f32(v[9])));
  goto L_4a5984;
L_4a58fc:;
  v[0] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
L_4a5910:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  if ((((uint32_t)x[23] >> 1) & 1) != 0) goto L_4a59e4;
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (5))), 1); v[3] = (u128)t; }
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  if ((((uint32_t)x[23] >> 4) & 1) != 0) goto L_4a5a00;
  goto L_4a5a78;
L_4a5944:;
  v[0] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 2); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[9]) - lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[4] = lift_fbits((lift_f32(v[9]) - lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[9]) - lift_f32(v[2])));
L_4a5984:;
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[26] + (372))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  if ((((uint32_t)x[23] >> 1) & 1) != 0) goto L_4a5e18;
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[6] = lift_fbits((lift_f32(v[3]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[26] + (336))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[26] + (376))), &t, 4); }
  if ((((uint32_t)x[23] >> 4) & 1) != 0) goto L_4a5e60;
  goto L_4a5f48;
L_4a59e4:;
  v[2] = lift_fbits((lift_f32(v[8]) - lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (5))), 1); v[3] = (u128)t; }
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  if ((((uint32_t)x[23] >> 4) & 1) == 0) goto L_4a5a78;
L_4a5a00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[4] = (u128)t; }
  x[10] = (uint32_t)(0x47800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[5] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[5])));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[4] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[4] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[8])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[4] = (u128)t; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
L_4a5a78:;
  if ((((uint32_t)x[23] >> 3) & 1) == 0) goto L_4a5b0c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[5] = (u128)t; }
  x[10] = (uint32_t)(0x47800000ULL);
  v[6] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[6])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[4]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[7] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[6])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[6])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[7])));
  v[2] = lift_fbits((lift_f32(v[5]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (54))), 2); v[16] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[7])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[1] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (54))), 2); v[7] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[4])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[3] = lift_fbits((lift_f32(v[5]) + lift_f32(v[3])));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
L_4a5b0c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (336))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (372))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (376))), &t, 4); }
  if ((((uint32_t)x[23] >> 2) & 1) == 0) goto L_4a5f50;
L_4a5b20:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); v[3] = (u128)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[23]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[4] = lift_fbits(-(lift_f32(v[1])));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[1] = lift_fbits((fz) ? lift_f32(v[1]) : lift_f32(v[4]));
  v[9] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  v[8] = lift_fbits((lift_f32(v[3]) + lift_f32(v[8])));
  if ((((uint32_t)x[23] >> 3) & 1) == 0) goto L_4a5b84;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[4] = (u128)t; }
  x[8] = (uint32_t)(0x47800000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[8]);
  v[6] = lift_fbits((lift_f32(v[9]) - lift_f32(v[1])));
  v[7] = lift_fbits((lift_f32(v[8]) - lift_f32(v[3])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[7]) * lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[6]) / lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[5]) / lift_f32(v[4])));
  v[9] = lift_fbits((lift_f32(v[1]) + lift_f32(v[6])));
  v[8] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
L_4a5b84:;
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[3] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[11] = lift_fbits(__builtin_sqrt(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x39800000ULL);
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[10] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[9]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (332))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (336))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[3] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[11] = lift_fbits(__builtin_sqrt(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[9]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (352))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (356))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (336))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[3] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[11] = lift_fbits(__builtin_sqrt(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[9]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (372))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (376))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[3] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[11] = lift_fbits(__builtin_sqrt(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[9]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (372))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (376))), &t, 4); }
L_4a5d34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (267))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (266))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (265))), 1); x[10] = (uint64_t)t; }
  x[24] = x[26] + (292);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (300))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (328))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (348))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (368))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffULL);
  x[9] = (uint32_t)(0x7cULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  x[8] = x[26] + (396);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (331))), &t, 1); }
  x[10] = x[26] + (404);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (303))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (304))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (388))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x2ULL) | (((uint32_t)x[8] << 1) & 0x2ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (303))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (44))), 1); v[10] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (45))), 1); v[11] = (u128)t; }
  v[9] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[8] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  if ((((uint32_t)x[23] >> 4) & 1) == 0) goto L_4a5dd0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48c718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16ExpansionCorrectEi
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[9] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  v[8] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
L_4a5dd0:;
  v[1] = lift_fbits((float)((uint64_t)(v[10] & 0xffffffffULL)));
  v[0] = lift_fbits((float)((uint64_t)(v[11] & 0xffffffffULL)));
  if ((uint32_t)x[23] != 0) goto L_4a5de4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4a613c;
L_4a5de4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4a5e00;
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a6124;
L_4a5e00:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)(0xbf800000ULL);
  if ((uint32_t)x[8] == 0) goto L_4a60a0;
  v[9] = lift_fbits((lift_f32(v[9]) + lift_f32(v[2])));
  v[8] = lift_fbits((lift_f32(v[8]) + lift_f32(v[2])));
  goto L_4a60fc;
L_4a5e18:;
  v[2] = lift_fbits((lift_f32(v[8]) - lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[6] = lift_fbits((lift_f32(v[8]) - lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[26] + (336))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[8]) - lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[7] = lift_fbits((lift_f32(v[8]) - lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[26] + (376))), &t, 4); }
  if ((((uint32_t)x[23] >> 4) & 1) == 0) goto L_4a5f48;
L_4a5e60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  x[10] = (uint32_t)(0x47800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[17] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[17])));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[16])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[17])));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[9])));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[17])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[9])));
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[17])));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[16])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[17])));
  v[6] = lift_fbits((lift_f32(v[6]) - lift_f32(v[8])));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[5]) / lift_f32(v[16])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[26] + (372))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[17])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[8])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[17])));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[16])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[7] = lift_fbits((lift_f32(v[7]) - lift_f32(v[8])));
  v[7] = lift_fbits((lift_f32(v[7]) * lift_f32(v[17])));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[6] = lift_fbits((lift_f32(v[6]) / lift_f32(v[16])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[26] + (336))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (188))), 4); v[16] = (u128)t; }
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[7] = lift_fbits((lift_f32(v[7]) / lift_f32(v[16])));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[26] + (376))), &t, 4); }
L_4a5f48:;
  if ((((uint32_t)x[23] >> 3) & 1) != 0) goto L_4a5fa4;
  if ((((uint32_t)x[23] >> 2) & 1) != 0) goto L_4a5b20;
L_4a5f50:;
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a607c;
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a634c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4a634c;
L_4a5f78:;
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a632c;
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a634c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4a634c;
  goto L_4a5d34;
L_4a5fa4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[16] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[17] = (u128)t; }
  x[10] = (uint32_t)(0x47800000ULL);
  v[18] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[16])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[18])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[17])));
  v[0] = lift_fbits((lift_f32(v[16]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[17] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[18])));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[17])));
  v[1] = lift_fbits((lift_f32(v[16]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (332))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[17] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[18])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[16])));
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[18])));
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[17])));
  v[4] = lift_fbits((lift_f32(v[16]) + lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[4] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[5]) / lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[16]) + lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[26] + (372))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[5] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (316))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[5] = (u128)t; }
  v[6] = lift_fbits((lift_f32(v[6]) - lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[6]) / lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[26] + (336))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[5] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[18])));
  v[6] = lift_fbits((lift_f32(v[7]) - lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[4]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (356))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 4); v[5] = (u128)t; }
  v[5] = lift_fbits((lift_f32(v[6]) / lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[26] + (376))), &t, 4); }
  if ((((uint32_t)x[23] >> 2) & 1) == 0) goto L_4a5f50;
  goto L_4a5b20;
L_4a607c:;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a634c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4a634c;
  goto L_4a5f78;
L_4a60a0:;
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a60d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (372))), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (312))), 4); v[3] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[3])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4a60d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (352))), 4); v[1] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[26] + (312))), &t, 4); }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (352))), &t, 4); }
  v[1] = (u128)(uint64_t)(0ULL);
L_4a60d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (376))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (316))), 4); v[4] = (u128)t; }
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[4])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[3] = (u128)(uint64_t)(0ULL);
  if ((fn != fv)) { double a = lift_f32(v[5]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  v[0] = lift_fbits((fn) ? lift_f32(v[3]) : lift_f32(v[0]));
L_4a60fc:;
  x[8] = (uint32_t)(0x437f0000ULL);
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  v[6] = (u128)(uint64_t)((uint32_t)x[8]);
  v[4] = lift_fbits((lift_f32(v[9]) + lift_f32(v[2])));
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[3]), b = lift_f32(v[6]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[9] = lift_fbits(((!fz && fn == fv)) ? lift_f32(v[4]) : lift_f32(v[9]));
  { double a = lift_f32(v[5]), b = lift_f32(v[6]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4a6124;
  v[8] = lift_fbits((lift_f32(v[8]) + lift_f32(v[2])));
L_4a6124:;
  if ((((uint32_t)x[23] >> 3) & 1) == 0) goto L_4a613c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (54))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[9] = lift_fbits((lift_f32(v[9]) - lift_f32(v[2])));
  v[8] = lift_fbits((lift_f32(v[8]) - lift_f32(v[2])));
L_4a613c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (320))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (324))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (344))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (360))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (340))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (364))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (380))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (384))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[26] + (306))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (245))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 6) & 1) != 0) goto L_4a61ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 4);
  x[13] = (uint32_t)((uint32_t)x[11] & 0x80ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x60ULL);
  x[12] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[11]);
  goto L_4a62b0;
L_4a61ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 3) & 1) != 0) goto L_4a61d0;
  x[11] = (uint32_t)(0xffffffffffff8400ULL);
  x[11] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffc0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a61d0;
  x[11] = (uint32_t)((uint32_t)x[27] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (306))), &t, 2); }
L_4a61d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (303))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (303))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (268))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 4);
  x[14] = (uint32_t)((uint32_t)x[11] & 0xfeULL);
  x[13] = (uint32_t)((uint32_t)x[13] & 0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[12]);
  if (!fz) goto L_4a62a8;
  x[11] = (uint32_t)((uint32_t)x[13] | (uint64_t)(uint32_t)((uint32_t)x[25] << 12));
  x[11] = (uint32_t)((uint32_t)x[11] | 0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (308))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 16), 16); v[3] = (u128)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[11] = (uint64_t)(int64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[0]) + 16), &t, 16); }
  x[13] = x[9] + x[11] * x[13];
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (80))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (80))) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (112))), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (64))), 16); v[1] = (u128)t; }
  x[14] = (uint64_t)(((int64_t)(x[19] << 32)) >> 32) << 3;
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (112))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0] + (64))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 0))), 8); x[11] = (uint64_t)t; }
  x[16] = x[0];
  x[11] = (x[11] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 0))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[15] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  x[11] = x[15] + (120);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[13] + (x[14] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (13))), 1); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 4);
  x[13] = (uint32_t)((uint32_t)x[13] & 0x80ULL);
  x[12] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] | 0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[26] + (308))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (268))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[26] + (308);
  if (!fz) goto L_4a62bc;
  x[14] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[26] + (306))), &t, 2); }
  goto L_4a62bc;
L_4a62a8:;
  x[11] = (uint32_t)(((uint32_t)x[11] & 0x3ULL) << 5);
  x[12] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[11]);
L_4a62b0:;
  x[13] = x[26] + (308);
  x[11] = x[0];
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[26] + (308))), &t, 4); }
L_4a62bc:;
  x[12] = (uint32_t)((uint32_t)x[12] | (uint64_t)(uint32_t)((uint32_t)x[25] << 12));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[13]), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 16), 16); v[3] = (u128)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[14] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[11] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[11]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[11]) + 16), &t, 16); }
  x[9] = x[9] + x[10] * x[14];
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (80))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[24] + (80))) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (112))), 8); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (64))), 16); v[1] = (u128)t; }
  x[15] = (uint64_t)(((int64_t)(x[19] << 32)) >> 32) << 3;
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[11] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[11] + (112))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (64))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[15] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[12] + (120);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (x[15] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  goto L_4a6350;
L_4a632c:;
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a634c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { double a = lift_f32(v[3]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4a5d34;
L_4a634c:;
  x[0] = 0ULL;
L_4a6350:;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[10] = (u128)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4a5764(0x4a5764UL, (void *)&asm_4a5764);
