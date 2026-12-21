#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15HitJudgementSuoiiiP16ANIME_DATAHEADERiiP11CHAR_ACTION @ 0x57d788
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

static lift_x01 asm_57d788(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 1); x[24] = (uint64_t)t; }
  if (x[24] == 0) goto L_57db98;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6922))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_57db98;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (200))), 8); x[26] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (16))), 2); x[28] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[5]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (18))), 2); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (9))), 1); x[25] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[21] = x[3];
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[5] = sp + (12);
  x[0] = (uint32_t)((uint32_t)x[8]);
  x[19] = x[6];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[22] + (1024));
  x[12] = (uint32_t)((uint32_t)x[22] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[21] + x[28];
  x[13] = 0ULL;
  if (!fc) goto L_57d94c;
  x[14] = x[24] << 2;
  x[17] = sp + (24);
  x[15] = sp + (88);
  x[0] = x[17] + x[14];
  x[16] = x[15] + x[14];
  x[14] = x[14] + x[28];
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[21] + x[14];
  x[14] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[2]);
  x[14] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[17]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  if ((((uint32_t)x[2] >> 0) & 1) != 0) goto L_57d94c;
  x[14] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[16]);
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_57d94c;
  x[14] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[17]);
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_57d94c;
  x[13] = x[24] & 0xfcULL;
  { uint64_t e = (uint32_t)((uint32_t)x[20]); v[0] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[2] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[3] = lift_vsplat(e, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[9]); v[4] = lift_vsplat(e, 4); }
  x[14] = x[21] + x[28];
  x[15] = sp + (88);
  x[12] = x[12] + (x[13] << 2);
  x[16] = sp + (24);
  x[17] = x[13];
L_57d8d4:;
  { uint64_t a_ = (uint64_t)(x[14]); u128 r_[2] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[1] |= (u128)t << 48; }
    v[5] = r_[0]; v[6] = r_[1]; }
  x[14] = x[14] + (16);
  v[7] = v[3];
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[6] = lift_vi(2, v[0], v[16], 32, 4);
  v[5] = lift_vi(2, v[0], v[5], 32, 4);
  v[16] = lift_vshift(v[6], 2, 32, 4, 31);  // sshr
  { u128 a_ = v[16], d_ = v[6], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (22 >= 64 ? 0 : e >> 22); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // usra
  v[16] = lift_vshift(v[5], 2, 32, 4, 31);  // sshr
  { u128 a_ = v[16], d_ = v[5], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (22 >= 64 ? 0 : e >> 22); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[5] = r_; }  // usra
  v[6] = lift_vshift(v[6], 2, 32, 4, 10);  // sshr
  v[5] = lift_vshift(v[5], 2, 32, 4, 10);  // sshr
  v[16] = lift_vi(2, v[6], v[1], 32, 4);
  { u128 a_ = v[5], b_ = v[2], d_ = v[16], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[16] = r_; }  // mla
  v[5] = lift_vi(1, 0, v[5], 32, 4);
  v[6] = lift_vi(2, v[6], v[2], 32, 4);
  { u128 a_ = v[5], b_ = v[1], d_ = v[6], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // mla
  v[5] = lift_vshift(v[16], 2, 32, 4, 31);  // sshr
  { u128 a_ = v[5], d_ = v[16], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (20 >= 64 ? 0 : e >> 20); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[16] = r_; }  // usra
  v[5] = lift_vshift(v[6], 2, 32, 4, 31);  // sshr
  { u128 a_ = v[5], d_ = v[6], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (20 >= 64 ? 0 : e >> 20); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // usra
  v[5] = lift_vshift(v[6], 2, 32, 4, 12);  // sshr
  { u128 a_ = v[16], d_ = v[7], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 12); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[7] = r_; }  // ssra
  v[5] = lift_vi(1, v[4], v[5], 32, 4);
  { u128 t = (u128)(v[7]); memcpy((void *)(x[15]), &t, 16); }
  x[15] = x[15] + (16);
  { u128 t = (u128)(v[5]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[16] + (16);
  if (!fz) goto L_57d8d4;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57d9d8;
L_57d94c:;
  x[15] = x[13] << 2;
  x[14] = sp + (24);
  x[16] = sp + (88);
  x[14] = x[14] + x[15];
  x[15] = x[16] + x[15];
  x[13] = x[24] - x[13];
L_57d964:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[12] = x[12] + (4);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[20]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[16] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[17] + (1023));
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 10));
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 10));
  x[0] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[11]);
  x[17] = (uint32_t)((0 - (uint32_t)x[17] * (uint32_t)x[10]));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[16] * (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[16] * (uint32_t)x[11]);
  x[17] = (uint32_t)((uint32_t)x[0] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[16] + (4095));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[0]));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[16]));
  x[17] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[16] = (uint32_t)((uint32_t)x[9] - (uint64_t)((int32_t)(uint32_t)x[16] >> 12));
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(x[15]), &t, 4); }
  x[15] = x[15] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(x[14]), &t, 4); }
  x[14] = x[14] + (4);
  if (!fz) goto L_57d964;
L_57d9d8:;
  if ((uint32_t)x[25] == 0) goto L_57db94;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[12] = x[26] + x[27];
  if ((uint32_t)x[10] != 0) goto L_57da10;
  goto L_57dac4;
L_57d9f8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (6);
  if (fc) goto L_57db98;
  if ((uint32_t)x[10] == 0) goto L_57dac4;
L_57da10:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 1); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (5))), 1); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (306))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[14] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[11]);
  x[1] = (uint32_t)((uint32_t)x[13] + (1023));
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[14]));
  x[2] = (uint32_t)((uint32_t)x[13] + (2047));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[20]);
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[13]));
  x[2] = (uint32_t)((uint32_t)x[16] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[15] + (1023));
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[15] + (2047));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 10));
  x[13] = (uint32_t)((uint32_t)x[17] + (uint64_t)((int32_t)(uint32_t)x[13] >> 11));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[16] = (uint32_t)(-(uint32_t)x[1]);
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 10));
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (308))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16]);
  x[16] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[16] + 1) : (uint64_t)(uint32_t)x[16]);
  x[15] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[15] >> 11));
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 1));
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 10));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[17]);
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[17]);
  x[14] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int32_t)(uint32_t)x[2] >> 10));
  x[15] = (uint32_t)((uint32_t)x[16]);
  goto L_57db3c;
L_57dac4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 1); x[15] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (306))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[14] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[14]));
  x[0] = (uint32_t)((uint32_t)x[15] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[15]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (5))), 1); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (308))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[11]);
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 10));
  x[14] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[17] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[20]);
  x[13] = (uint32_t)((uint32_t)x[16] + (uint64_t)((int32_t)(uint32_t)x[13] >> 10));
  x[0] = (uint32_t)((uint32_t)x[17] + (1023));
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)(-(uint32_t)x[16]);
  x[17] = (uint32_t)((uint32_t)x[17] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 10));
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
L_57db3c:;
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[13]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[14]);
  x[17] = sp + (24);
  x[0] = sp + (88);
  x[1] = x[24];
  goto L_57db64;
L_57db54:;
  x[17] = x[17] + (4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[0] = x[0] + (4);
  if (fz) goto L_57d9f8;
L_57db64:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_57db54;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_57db54;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_57db54;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_57db54;
  x[0] = (uint32_t)(0x1ULL);
  goto L_57db98;
L_57db94:;
  x[0] = (uint32_t)(0ULL);
L_57db98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57dbc8;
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
L_57dbc8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_57d788(0x57d788UL, (void *)&asm_57d788);
