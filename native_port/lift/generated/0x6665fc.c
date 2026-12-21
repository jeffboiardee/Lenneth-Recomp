#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5665fc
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

static lift_x01 asm_5665fc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  if (x[8] == 0) goto L_566654;
L_566640:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_566664;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (36))), &t, 2); }
  goto L_566adc;
L_566654:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_566adc;
  goto L_566640;
L_566664:;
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
  goto L_5667e4;
L_5667b8:;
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
  if (fz) goto L_566a14;
L_5667e4:;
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
  if ((fz || fn != fv)) goto L_5667b8;
  v[8] = (u128)(uint64_t)((uint32_t)x[12]);
  { double a = lift_f32(v[21]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5667b8;
  v[8] = (u128)(uint64_t)((uint32_t)x[12]);
  { double a = lift_f32(v[23]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5667b8;
  { double a = lift_f32(v[22]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_5667b8;
  { double a = lift_f32(v[20]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_5667b8;
  v[8] = (u128)(uint64_t)((uint32_t)x[13]);
  { double a = lift_f32(v[19]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5667b8;
  v[8] = (u128)(uint64_t)((uint32_t)x[13]);
  { double a = lift_f32(v[24]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5667b8;
  { double a = lift_f32(v[19]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_5667b8;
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
  goto L_5667b8;
L_566a14:;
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
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_566aa4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
L_566aa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_566b10;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_566b1c;
L_566ab8:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_566b24;
L_566abc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 2); }
  if ((!fz && fn == fv)) goto L_566adc;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_566adc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_566b2c;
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
L_566b10:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (26))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_566ab8;
L_566b1c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (28))), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_566abc;
L_566b24:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (30))), &t, 2); }
  goto L_566abc;
L_566b2c:;
  abort();
  sp = sp + (-240);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  x[29] = sp + (224);
  x[28] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[5]);
  x[21] = (uint32_t)((uint32_t)x[4]);
  x[22] = (uint32_t)((uint32_t)x[3]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[23] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[2]);
  x[19] = x[0];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (108))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_567160;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)(0xa0ULL);
  x[24] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x567194ULL); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1b0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (76))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (92))), &t, 4); }
  x[21] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = 0x567194ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x400ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[24] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[24] + (56))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (84))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (99))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (72))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[24] + (92))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (90))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (94))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[1] = x[29] + (-92);
  x[2] = x[29] + (-96);
  x[0] = x[19];
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-96))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-96))) + 4), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[0] = x[24];
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[0] + (24)), &t, 8); }
  x[0] = x[0] + (24);
  x[1] = (uint32_t)(0x64ULL);
  x[28] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[27]);
  x[21] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)((uint32_t)x[27] << 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb10034UL)), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb10036UL)), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (112))), &t, 4); }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xb10034UL);
  if ((uint32_t)x[25] == 0) goto L_566c90;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[26] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[26]);
  x[10] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[21]);
  x[21] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[28]);
  x[0] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[21] * (uint32_t)x[21]);
  x[25] = (uint32_t)((uint32_t)x[27]);
  x[27] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  x[22] = (uint32_t)((uint32_t)x[28]);
  if ((uint32_t)x[0] == 0) goto L_566da4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  goto L_566da8;
L_566c90:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[28]);
  x[25] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[21]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26] * (uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  x[9] = (uint32_t)(0xec4fULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[8]);
  x[12] = (uint32_t)((uint32_t)x[11] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[24] + (74))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[8] >> 6);
  x[10] = (uint32_t)(0x13b1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[24] + (76))), &t, 2); }
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 42)) >> 48));
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 42)) >> 52));
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 42)) >> 48));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x4ec40000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xb13b0000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (80))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[27]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[10] >> 63;
  x[10] = x[10] >> 38;
  x[11] = x[8] >> 63;
  x[8] = x[8] >> 38;
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (78))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[21] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-108);
  x[0] = (uint32_t)((uint32_t)x[28]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = x[29] + (-100);
  x[4] = x[29] + (-104);
  x[5] = x[29] + (-108);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[20] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[28]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[28] = (uint64_t)t; }
  x[9] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)(0ULL);
  x[11] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x91569eUL);
  goto L_566e94;
L_566da4:;
  x[8] = (uint32_t)(0ULL);
L_566da8:;
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[21] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[24] + (74))), &t, 2); }
  x[11] = (uint32_t)(0xec4fULL);
  x[10] = (uint32_t)((0 - (uint32_t)x[21] * (uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[12] = (uint32_t)((uint32_t)x[10] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[24] + (76))), &t, 2); }
  x[12] = (uint32_t)(0x13b1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 42)) >> 48));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x4ec40000ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xb13b0000ULL);
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 42)) >> 48));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (78))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 38;
  x[11] = x[8] >> 63;
  x[8] = x[8] >> 38;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (80))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb10034UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb10036UL)), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[28] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-108);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[27] = (uint32_t)((uint32_t)x[25]);
  x[13] = (uint64_t)&LIFT_DATA_AT(0xb10034UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = x[29] + (-100);
  x[4] = x[29] + (-104);
  x[5] = x[29] + (-108);
  x[0] = (uint32_t)((uint32_t)x[26]);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  x[8] = (uint32_t)(0x800ULL);
  x[11] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[11]);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9156a2UL);
L_566e94:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (88))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[20] << 1))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xb10022UL) + (x[20] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (2))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[9] = 0ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (86))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (98))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[22] << 8);
  x[11] = (uint32_t)((uint32_t)x[21] << 8);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xb10022UL);
L_566ed0:;
  x[12] = x[8] + (x[9] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (16))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (1);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (86))), 2); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_566ed0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (68))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (92))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (116))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (140))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (164))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (188))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (212))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (236))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (260))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (284))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (308))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (332))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (356))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (380))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (404))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (428))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x65ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-96);
  x[0] = x[8];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[24] + (64))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_567160;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_566fb0;
  x[10] = 0x3000000000ULL;
  x[8] = (uint32_t)(0x20ULL);
  x[10] = (x[10] & ~0xffff000000000000ULL) | 0xb0000000000000ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x567914ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[0] + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 2); }
  x[9] = 0x567914ULL;
L_566fb0:;
  x[11] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[10] = x[10] << 2;
  x[21] = (uint64_t)&LIFT_DATA_AT(0x915678UL) + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c7190UL) + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8] * (uint32_t)x[27]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[8] = (uint64_t)t; }
  x[24] = x[25] + (x[20] << 3);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[28] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xb1003cUL);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  x[20] = (uint32_t)((uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9156deUL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0xb10034UL)); memcpy((void *)((sp) + 8), &t, 8); }
  x[25] = (uint64_t)&LIFT_DATA_AT(0xb1003cUL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9156deUL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb10034UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[6] = x[25] + (34);
  x[1] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[8] * (uint32_t)x[27]);
  x[8] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9156deUL)); memcpy((void *)(sp), &t, 8); }
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  x[5] = (uint32_t)(0x5ULL);
  x[0] = x[19];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)(0ULL);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0xb10034UL)); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb10034UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  if ((uint32_t)x[22] != 0) goto L_5670f4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x60ULL);
  x[10] = (uint32_t)(0x50ULL);
  x[3] = (uint32_t)(0x18ULL);
  x[0] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[27] << 5));
  x[8] = (uint32_t)(0x358ULL);
  x[4] = (uint32_t)(0x50ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x16ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
L_5670f4:;
  x[8] = (uint32_t)(0x58ULL);
  x[9] = (uint32_t)(0x48ULL);
  x[3] = (uint32_t)(0x28ULL);
  x[4] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)((uint32_t)x[20]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[2] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((uint32_t)x[20]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9156e6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[28] = (uint64_t)t; }
L_567160:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_567190;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (240);
  return lift_x01{x[0], x[1]};
L_567190:;
  abort();
  sp = sp + (-256);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 8); x[20] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (72))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[25] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[9] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[24]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[24] + (18))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[29] + (-112))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[14]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (88))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (4))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (86))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_567330;
  x[8] = x[10] + (x[11] << 3);
  x[23] = (uint32_t)(0x101ULL);
  x[26] = 0ULL;
  x[21] = (uint32_t)((uint32_t)x[9] + (1540));
  x[22] = x[8] + (160);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | 0x10000ULL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x915714UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x91572eUL);
L_567260:;
  x[8] = x[25] + (x[26] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[8] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[8] >> 8);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (x[26] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (90))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (-2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (94))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[8] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 10);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (14))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] >> 10);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[7] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[5] = x[9] + (20);
  x[0] = x[22];
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (86))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[26] = x[26] + (1);
  x[27] = x[27] + (4);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_567260;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_567330:;
  x[9] = (uint32_t)(0x1a13ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_5678e0;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 1); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (76))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (92))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (72))), &t, 4); }
  if ((((uint32_t)x[12] >> 0) & 1) != 0) goto L_5674c4;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (120))), &t, 4); }
  x[0] = (uint32_t)(0x4ULL);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 48) << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (112))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 48) << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (108))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 48) << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (104))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[21]);
  x[9] = (uint32_t)((0 - (uint32_t)x[0] * (uint32_t)x[21]));
  x[23] = (uint32_t)(0x7fULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(-(uint32_t)x[8]));
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x18ULL);
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[24]);
  x[9] = (uint32_t)((0 - (uint32_t)x[0] * (uint32_t)x[24]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[24] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(-(uint32_t)x[8]));
  x[21] = 0ULL;
  x[22] = (uint32_t)(0ULL);
  x[27] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  goto L_56740c;
L_567400:;
  x[21] = x[21] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x180ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5674b8;
L_56740c:;
  x[28] = x[24] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (68))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_567400;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (120))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5674b8;
  x[0] = (uint32_t)(0xfffffffffffffc00ULL);
  x[1] = (uint32_t)(0x400ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[8] = (uint64_t)t; }
  x[23] = x[24] + x[21];
  x[1] = (uint32_t)(0x400ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = (uint32_t)(0xfffffffffffffc00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (48))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (56))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[0]);
  x[0] = (uint32_t)(0x10ULL);
  x[1] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (60))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[0]);
  x[0] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (62))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (144));
  x[0] = (uint32_t)(0x68ULL);
  x[1] = (uint32_t)(0x90ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (64))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)(0x1ULL);
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (66))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (68))), &t, 1); }
  goto L_567400;
L_5674b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_5674c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (56))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (56))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (120))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (160);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (421))), 1); x[8] = (uint64_t)t; }
  x[26] = x[0];
  x[24] = 0ULL;
  x[27] = x[0] + (640);
  x[28] = x[0] + (642);
  x[21] = x[0] + (644);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (108))), &t, 4); }
  goto L_56751c;
L_56750c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (68))), &t, 1); }
L_567510:;
  x[24] = x[24] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x180ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_567600;
L_56751c:;
  x[23] = x[22] + x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (68))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_567510;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (64))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-5));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (64))), &t, 2); }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_56750c;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (64))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = x[22] + x[24];
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[10] & 31)));
  x[10] = (uint32_t)(0x101ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (652))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (648))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (62))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 8); v[0] = (u128)t; }
  x[3] = x[27];
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (56))), 4); x[8] = (uint64_t)t; }
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[9] + (48))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[0] = (uint32_t)((uint32_t)x[10] >> 8);
  x[1] = (uint32_t)((uint32_t)x[9] >> 8);
  x[2] = (uint32_t)((uint32_t)x[8] >> 8);
  x[4] = x[28];
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (640))), 2); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_567510;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_567510;
  x[9] = x[22] + x[24];
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (644))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (66))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (648))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[4] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[26] + (644))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[5] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  goto L_567510;
L_567600:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[21] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[8] << 16);
  x[23] = (uint32_t)((uint32_t)x[21] << 16);
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  if ((((uint32_t)x[22] >> 31) & 1) != 0) goto L_567620;
  x[21] = (uint32_t)(0ULL);
  goto L_567704;
L_567620:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[26] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[8] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x14ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x915744UL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x915744UL)); memcpy((void *)((sp) + 8), &t, 8); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x915744UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xb10080UL);
  x[7] = (uint64_t)&LIFT_DATA_AT(0x91573cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[8] = (uint32_t)(0x358ULL);
  x[9] = (uint32_t)(0x90ULL);
  x[10] = (uint32_t)(0x70ULL);
  x[11] = (uint32_t)(0x68ULL);
  x[3] = (uint32_t)(0x38ULL);
  x[4] = (uint32_t)(0x60ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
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
  x[0] = (uint32_t)(0x8dULL);
  x[3] = (uint32_t)(0x68ULL);
  x[4] = (uint32_t)(0xfff2ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0x12ULL);
  x[1] = (uint32_t)(0xcULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xe8ULL);
  x[0] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
L_567704:;
  x[8] = (uint32_t)((uint32_t)x[23] + (3145728));
  x[9] = (uint32_t)(0x4600000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (99))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[22] + (3145728));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1c00000ULL);
  x[22] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  if ((uint32_t)x[11] != 0) goto L_5677a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[2] = (uint32_t)((uint32_t)x[24] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[3] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5677a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] << 1;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91570eUL) + (x[8] << 0))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9156a6UL) + (x[8] << 0))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x18ULL);
  x[10] = x[20] + x[10] * x[11];
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (460))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (462))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (792))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (99))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (99))), &t, 1); }
L_5677a8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5677e8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (44))), &t, 4); }
L_5677e8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[23]);
  if (!fz) goto L_56782c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (40))), &t, 4); }
L_56782c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (36))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (16))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (32))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (90))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (94))), 2); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (48));
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (76))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (90))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (94))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (96))), &t, 2); }
  if ((uint32_t)x[12] == 0) goto L_5678c4;
  if ((uint32_t)x[8] != 0) goto L_5678d8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5678e0;
  goto L_5678d8;
L_5678c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5678d8;
  if ((uint32_t)x[8] != 0) goto L_5678d8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (99))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5678e0;
L_5678d8:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5678e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_567910;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_567910:;
  abort();
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-40))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (30))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-3));
  x[9] = (uint32_t)((uint32_t)x[9] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 2); }
  if ((fz || fn != fv)) goto L_567a5c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-44);
  x[4] = sp + (48);
  x[5] = sp + (44);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[19] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
  x[10] = (uint32_t)(0xc8ULL);
  x[11] = (uint32_t)(0xe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[10] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[10]);
  x[12] = (uint32_t)(0xf0ULL);
  x[11] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[11]);
  x[3] = (uint32_t)((uint32_t)x[8] >> 10);
  x[8] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0x38ULL);
  x[12] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[12]);
  x[15] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0x68ULL);
  x[13] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[12] + (127));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-44))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[14]);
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
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[9] = (uint32_t)((uint32_t)x[13] >> 7);
  x[0] = x[8] + (1120);
  x[8] = (uint32_t)((uint32_t)x[10] >> 7);
  x[10] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  goto L_567a64;
L_567a5c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_567a64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_567a88;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_567a88:;
  abort();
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
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (2211))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_567fdc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[26] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[20] = x[8] + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  x[9] = x[0] + (512);
  x[28] = x[0] + (514);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[0] + (516);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  if ((fc && !fz)) goto L_567c18;
  x[10] = 0x567b18ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915685UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915685UL);
  switch (x[10]) { case 0x567b18ULL: goto L_567b18; case 0x567b48ULL: goto L_567b48; case 0x567b84ULL: goto L_567b84; case 0x567c3cULL: goto L_567c3c; default: abort(); }  // jump table
L_567b18:;
  x[1] = (uint32_t)(0x2dULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xb0ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[1] = (uint32_t)(0x28ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[8] = (uint64_t)t; }
  goto L_567c10;
L_567b48:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 4), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (6));
  x[9] = (uint32_t)((uint32_t)x[9] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (52))) + 4), &t, 4); }
  if ((fn != fv)) goto L_567b68;
  x[8] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (52))), &t, 4); }
L_567b68:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x13ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_567c64;
  x[9] = (uint32_t)(0x14ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 4); }
  if (fz) goto L_567c74;
  goto L_567c7c;
L_567b84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[11] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 34;
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (65))), &t, 1); }
  if (!fz) goto L_567bfc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); x[1] = (uint64_t)t; }
  x[4] = x[26];
  x[5] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[0] - ((uint32_t)x[8] << 10));
  x[3] = (uint32_t)((uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_567bf8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (254))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[24];
  x[1] = x[26];
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x91576cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (792))), &t, 1); }
L_567bf8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[8] = (uint64_t)t; }
L_567bfc:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_567c7c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (65))), &t, 1); }
L_567c10:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_567c78;
L_567c18:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 4); }
  if ((!fz && fn == fv)) goto L_567c7c;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (67))), &t, 1); }
  goto L_567c7c;
L_567c3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915670UL)), 8); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_vi(0, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (52))), &t, 8); }
  if ((fn != fv)) goto L_567c7c;
  x[8] = (uint32_t)(0x2ULL);
  goto L_567c78;
L_567c64:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_567c7c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_567c7c;
L_567c74:;
  x[8] = (uint32_t)(0x3ULL);
L_567c78:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (64))), &t, 1); }
L_567c7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (421))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x38ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (516));
  x[10] = (uint32_t)((uint32_t)x[8] | 0x100ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (104));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (524))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (520))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[22]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (18))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x700ULL);
  x[27] = (uint32_t)(0x6667ULL);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[27]);
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 35;
  x[0] = (uint32_t)(0x100ULL);
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[2] = (uint64_t)t; }
  x[4] = x[28];
  x[0] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 2));
  x[3] = x[23];
  x[5] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (512))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (514))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (520))), 4); x[7] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (516))), 2); x[3] = (uint64_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint64_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[8] << 10);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (516))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (512))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (514))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (520))), 4); x[7] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[3]);
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (512))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[2] = (uint64_t)t; }
  x[3] = x[23];
  x[4] = x[28];
  x[5] = x[25];
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (32))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[27]);
  x[9] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[22] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (516))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
  x[0] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (524))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (524))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[23]);
  x[25] = (uint32_t)(0x34ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[9] >> 10);
  if ((fn != fv)) goto L_567e14;
  x[8] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (524))), &t, 4); }
L_567e14:;
  x[9] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[11] = (uint32_t)(0xc8ULL);
  x[26] = (uint32_t)(0xe0ULL);
  x[4] = (uint32_t)(((uint32_t)x[9] >> 3) & 0x1ffffffULL);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[28] = (uint32_t)(0xf0ULL);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[26]);
  x[14] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x38ULL);
  x[12] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[9]));
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[22] = (uint32_t)(0x58ULL);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[14] = (uint32_t)((uint32_t)x[12] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (512))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (514))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] + (127));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint32_t)x[14] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)((uint32_t)x[10] >> 7);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[14]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 7));
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[23] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[27]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 36);
  x[27] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (516))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[27]);
  x[0] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (524))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (524))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[9] >> 9);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_567f14;
  x[8] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (524))), &t, 4); }
L_567f14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xc8ULL);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[26]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[13] = (uint32_t)(0x38ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[4] = (uint32_t)(((uint32_t)x[9] >> 3) & 0x1ffffffULL);
  x[9] = (uint32_t)((uint32_t)x[10] + (127));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[12] + (127));
  x[13] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[14] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[14]));
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[9] = (uint32_t)((uint32_t)x[12] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[0] = x[24];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (67))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_567fdc;
  x[0] = x[19];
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
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  return lift_x01{x[0], x[1]};
L_567fdc:;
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5665fc(0x5665fcUL, (void *)&asm_5665fc);
