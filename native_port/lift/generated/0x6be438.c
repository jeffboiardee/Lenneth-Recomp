#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5be438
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

static lift_x01 asm_5be438(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (34))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  if (x[8] == 0) goto L_5be490;
L_5be47c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_5be4a0;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (36))), &t, 2); }
  goto L_5be918;
L_5be490:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_5be918;
  goto L_5be47c;
L_5be4a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (16))), &t, 8); }
  x[20] = x[8] << 1;
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91568aUL) + (x[20] << 0))), 2); x[22] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[0] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[3] = sp + (36);
  x[4] = sp + (32);
  x[5] = sp + (28);
  x[23] = x[8] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); v[2] = (u128)t; }
  x[0] = (uint32_t)(0x3b800000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[4] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  v[4] = (u128)(uint64_t)((uint32_t)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91568eUL) + (x[20] << 0))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (5416))), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  x[0] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[0] & 31));
  v[4] = lift_fbits((lift_f32(v[5]) * lift_f32(v[4])));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (26))), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 8));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> 8));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[4] >> 8));
  x[14] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  v[18] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  v[19] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  v[20] = lift_fbits((float)((int32_t)(uint32_t)x[4]));
  v[21] = lift_fbits((float)((int32_t)(uint32_t)x[3]));
  x[3] = (uint32_t)((uint32_t)x[14] << 6);
  v[7] = lift_fbits((lift_f32(v[4]) + lift_f32(v[18])));
  v[18] = lift_fbits((lift_f32(v[19]) + lift_f32(v[18])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[3]));
  x[7] = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL));
  v[18] = lift_fbits((lift_f32(v[19]) + lift_f32(v[20])));
  x[0] = (uint32_t)((uint32_t)x[0] >> 4);
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[16] = lift_fbits((lift_f32(v[4]) + lift_f32(v[20])));
  v[20] = lift_fbits((lift_f32(v[18]) - lift_f32(v[6])));
  x[0] = (uint32_t)((uint32_t)x[0] & 0x10ULL);
  x[2] = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL));
  v[22] = lift_fbits((lift_f32(v[19]) - lift_f32(v[6])));
  x[1] = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL));
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[0]);
  x[8] = 0ULL;
  x[11] = (uint32_t)(0x39800000ULL);
  v[0] = (u128)(uint64_t)(0x40800000ULL);
  x[12] = (uint32_t)(0x43580000ULL);
  v[1] = (u128)(uint64_t)(0x41000000ULL);
  x[13] = (uint32_t)(0x43c30000ULL);
  x[17] = x[22] << 3;
  v[17] = lift_fbits((lift_f32(v[4]) + lift_f32(v[21])));
  v[18] = lift_fbits((lift_f32(v[19]) + lift_f32(v[21])));
  x[24] = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL));
  x[0] = (uint32_t)((uint32_t)x[14] | 0x100ULL);
  x[4] = (uint32_t)((uint32_t)x[2]);
  x[5] = (uint32_t)((uint32_t)x[1]);
  v[22] = v[3];
  x[25] = (uint32_t)((uint32_t)x[1]);
  v[21] = v[3];
  x[6] = (uint32_t)((uint32_t)x[7]);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (8))), &t, 8); }
  goto L_5be620;
L_5be5f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[3]);
  x[2] = (uint32_t)((uint32_t)x[14]);
  x[24] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint32_t)((uint32_t)x[30]);
  v[18] = v[19];
  x[5] = (uint32_t)((uint32_t)x[22]);
  x[7] = (uint32_t)((uint32_t)x[27]);
  x[25] = (uint32_t)((uint32_t)x[28]);
  x[6] = (uint32_t)((uint32_t)x[26]);
  if (fz) goto L_5be850;
L_5be620:;
  x[14] = (uint32_t)((uint32_t)x[8] + (1365));
  x[3] = x[10] + (x[8] << 1);
  x[14] = x[14] & 0xfffULL;
  v[23] = v[21];
  v[24] = v[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (682))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[14] << 1))), 2); v[21] = (u128)t; }
  v[20] = v[22];
  v[22] = (u128)(uint64_t)((uint32_t)x[11]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[25] = lift_fbits((lift_f32(v[7]) * lift_f32(v[19])));
  v[26] = lift_fbits((lift_f32(v[4]) * lift_f32(v[19])));
  v[27] = lift_fbits((lift_f32(v[16]) * lift_f32(v[19])));
  v[19] = lift_fbits((lift_f32(v[17]) * lift_f32(v[19])));
  v[28] = lift_fbits((lift_f32(v[7]) * lift_f32(v[21])));
  v[29] = lift_fbits((lift_f32(v[4]) * lift_f32(v[21])));
  v[30] = lift_fbits((lift_f32(v[16]) * lift_f32(v[21])));
  v[8] = lift_fbits((lift_f32(v[17]) * lift_f32(v[21])));
  v[25] = lift_fbits((lift_f32(v[25]) / lift_f32(v[5])));
  v[27] = lift_fbits((lift_f32(v[27]) / lift_f32(v[5])));
  v[9] = lift_fbits((lift_f32(v[19]) / lift_f32(v[5])));
  v[19] = lift_fbits((lift_f32(v[28]) * lift_f32(v[22])));
  v[28] = lift_fbits((lift_f32(v[29]) * lift_f32(v[22])));
  v[29] = lift_fbits((lift_f32(v[30]) * lift_f32(v[22])));
  v[22] = lift_fbits((lift_f32(v[8]) * lift_f32(v[22])));
  v[31] = lift_fbits((lift_f32(v[26]) / lift_f32(v[5])));
  v[26] = lift_fbits((lift_f32(v[25]) + lift_f32(v[3])));
  v[25] = lift_fbits((lift_f32(v[27]) + lift_f32(v[3])));
  v[30] = lift_fbits((lift_f32(v[28]) + lift_f32(v[2])));
  v[27] = lift_fbits((lift_f32(v[29]) + lift_f32(v[2])));
  v[29] = lift_fbits((lift_f32(v[22]) + lift_f32(v[2])));
  v[21] = lift_fbits((lift_f32(v[31]) + lift_f32(v[3])));
  v[27] = lift_fbits((lift_f32(v[27]) - lift_f32(v[6])));
  v[31] = lift_fbits((lift_f32(v[30]) - lift_f32(v[6])));
  v[28] = lift_fbits((lift_f32(v[29]) - lift_f32(v[6])));
  x[8] = x[8] + (341);
  { double a = lift_f32(v[24]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[19] = lift_fbits((lift_f32(v[19]) + lift_f32(v[2])));
  x[14] = (uint32_t)((uint64_t)(v[26] & 0xffffffffULL));
  x[30] = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL));
  x[27] = (uint32_t)((uint64_t)(v[30] & 0xffffffffULL));
  x[26] = (uint32_t)((uint64_t)(v[29] & 0xffffffffULL));
  x[3] = (uint32_t)((uint64_t)(v[27] & 0xffffffffULL));
  x[28] = (uint32_t)((uint64_t)(v[31] & 0xffffffffULL));
  x[22] = (uint32_t)((uint64_t)(v[28] & 0xffffffffULL));
  v[22] = lift_fbits((lift_f32(v[9]) + lift_f32(v[3])));
  if ((fz || fn != fv)) goto L_5be5f4;
  v[8] = (u128)(uint64_t)((uint32_t)x[12]);
  { double a = lift_f32(v[21]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5be5f4;
  v[8] = (u128)(uint64_t)((uint32_t)x[12]);
  { double a = lift_f32(v[23]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5be5f4;
  { double a = lift_f32(v[22]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_5be5f4;
  { double a = lift_f32(v[20]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_5be5f4;
  v[8] = (u128)(uint64_t)((uint32_t)x[13]);
  { double a = lift_f32(v[19]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5be5f4;
  v[8] = (u128)(uint64_t)((uint32_t)x[13]);
  { double a = lift_f32(v[24]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5be5f4;
  { double a = lift_f32(v[19]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_5be5f4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  x[15] = x[21];
  x[9] = (uint32_t)(0x8078ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (1384))), 8); x[21] = (uint64_t)t; }
  x[16] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 4); }
  x[9] = (uint32_t)(0xff00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[21] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[21] + (24))) + 4), &t, 4); }
  x[24] = 0x200000000ULL;
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[21]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)((x[21] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[26] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[27] & 0xffffffffULL)); memcpy((void *)(((x[21] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[21] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[21] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[30] & 0xffffffffULL)); memcpy((void *)(((x[21] + (64))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[21] + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[31] & 0xffffffffULL)); memcpy((void *)(((x[21] + (72))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (92))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[21] + (108))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (100))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (116))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[17] << 0))), 8); x[7] = (uint64_t)t; }
  x[7] = x[7] & 0xfffffffffffffffcULL;
  x[7] = x[7] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[17] << 0))), 8); x[7] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[23] + (x[17] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (1384))), 8); x[7] = (uint64_t)t; }
  x[21] = x[15];
  x[7] = x[7] + (128);
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[20] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[7] = (uint64_t)t; }
  x[15] = (uint32_t)(0x8484ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x10840000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (1384))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[20] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(((x[20] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[29] & 0xffffffffULL)); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[20] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[28] & 0xffffffffULL)); memcpy((void *)(((x[20] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[20] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[20] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[20] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[20] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[20] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[20] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[26] & 0xffffffffULL)); memcpy((void *)(((x[20] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[27] & 0xffffffffULL)); memcpy((void *)(((x[20] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[20] + (76))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (92))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[20] + (108))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (100))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (116))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[17] << 0))), 8); x[1] = (uint64_t)t; }
  x[1] = x[1] & 0xfffffffffffffffcULL;
  x[1] = x[1] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[17] << 0))), 8); x[1] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[23] + (x[17] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (1384))), 8); x[1] = (uint64_t)t; }
  x[1] = x[1] + (128);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[7] + (1384))), &t, 8); }
  goto L_5be5f4;
L_5be850:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915692UL) + (x[14] << 0))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915696UL) + (x[14] << 0))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91569aUL) + (x[14] << 0))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (46))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[13]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0x20ULL);
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (24))), &t, 2); }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (30))), &t, 2); }
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_5be8e0;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
L_5be8e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_5be94c;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_5be958;
L_5be8f4:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5be960;
L_5be8f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 2); }
  if ((!fz && fn == fv)) goto L_5be918;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5be918:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5be968;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_5be94c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (26))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_5be8f4;
L_5be958:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (28))), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_5be8f8;
L_5be960:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (30))), &t, 2); }
  goto L_5be8f8;
L_5be968:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5be438(0x5be438UL, (void *)&asm_5be438);
