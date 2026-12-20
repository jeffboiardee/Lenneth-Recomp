#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field11CrystalMainEP10ACTIONDATA @ 0x47911c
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

static lift_x01 asm_47911c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-272);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  x[29] = sp + (256);
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  x[24] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-112))), &t, 8); }
  x[23] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24] + (8)), 1); x[8] = (uint64_t)t; }
  x[24] = x[24] + (8);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_479258;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x8000000ULL);
  x[10] = (uint32_t)(0xffULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (56))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (226))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (142))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (146))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (72))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[0] & 0x7ULL) << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (88))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (104))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (76))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[0] & 0x7ULL) << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (92))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (108))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (80))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[0] & 0x7ULL) << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (96))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (84))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (124))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (126))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[0] & 0x7ULL) << 8);
  x[11] = (uint32_t)(0xffffffffffff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (138))), &t, 4); }
  x[11] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (100))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (156))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (134))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (32))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[23] + (116))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[23] + (116))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (152))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (128))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (154))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (130))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (197))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 4));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] | 0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (150))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (8))), &t, 1); }
L_479258:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[21] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21] + (24)), 8); x[8] = (uint64_t)t; }
  x[21] = x[21] + (24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x20ULL);
  x[11] = (uint32_t)(0x38ULL);
  x[8] = x[8] | 0x3ULL;
  x[9] = x[9] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (35))), &t, 1); }
  x[26] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (198))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[0] = (u128)t; }
  x[20] = x[0];
  x[25] = x[23] + (16);
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (136))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (138))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (150))), 2); x[28] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (64))), &t, 8); }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_479c2c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (140))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (138))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (132))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x80ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (152))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] + (12));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (138))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[25] = (uint32_t)((uint32_t)x[9] - ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[20] = (uint32_t)((uint32_t)x[25] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[25] >> 31));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (138))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (154))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8]);
  x[27] = (uint32_t)((uint32_t)x[19] + (uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (138))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[22] + (uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_479514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (128))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (130))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[0] = sp + (96);
  x[1] = x[23];
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (96))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((sp + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (104))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x442fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18CrystalAttribCheckEP11rectint_tagP10ACTIONDATA
  if ((uint32_t)x[0] == 0) goto L_4793ec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (8))), &t, 1); }
  if (x[19] == 0) goto L_479400;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (202))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47943c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47949c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (122))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (124))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (165))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4794f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (167))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4794f8;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (164))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (165))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47ac8c;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  goto L_4794fc;
L_4793ec:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_479500;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x30ULL);
  goto L_4794fc;
L_479400:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47a438;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  x[10] = (uint32_t)(0x1a8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_47a438;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x30ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (122))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (124))), &t, 2); }
  goto L_479500;
L_47943c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x17ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (122))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (124))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (82))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (82))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (122))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (76))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  goto L_479500;
L_47949c:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x38ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (245))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_479500;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (122))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (124))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x433078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field7SceCallEj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaf8bULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x8af80000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[19] - x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] >> 3;
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x100ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1016))), &t, 4); }
  goto L_479500;
L_4794f8:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x38ULL);
L_4794fc:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
L_479500:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (128))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (130))), &t, 2); }
L_479514:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_479550;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (142))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  x[19] = x[25];
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_479580;
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  x[10] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (142))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  goto L_479590;
L_479550:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (142))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[25];
  if ((!fz && fn == fv)) goto L_479574;
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (142))), &t, 2); }
L_479574:;
  x[8] = (uint32_t)(0xffULL);
  x[25] = x[9];
  goto L_4795bc;
L_479580:;
  x[9] = (uint32_t)((uint32_t)x[9] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (142))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-12));
L_479590:;
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  x[25] = x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4795b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[27] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  goto L_479c2c;
L_4795b4:;
  x[8] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] << 3));
L_4795bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (140))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  x[11] = x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[28] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (64));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (140))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (132))), &t, 2); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (140))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (134))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (11))), 1); x[9] = (uint64_t)t; }
  x[24] = x[19];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xfeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[11];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (24))), &t, 8); }
  if ((!fz && fn == fv)) goto L_479610;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (11))), &t, 1); }
L_479610:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (35))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] | (uint64_t)(uint32_t)((uint32_t)x[9] << 24));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[20] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (8))), &t, 4); }
  x[23] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[9] = (uint32_t)((uint32_t)x[10] << 24);
  x[8] = (uint32_t)((uint32_t)x[23] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2000000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (48))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = sp + (112);
  x[9] = (uint32_t)(((uint32_t)x[8] >> 29) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] >> 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 29) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] >> 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 29) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] >> 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 29) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] >> 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (158))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[23] | 0xff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (35))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (48))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 24);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (1024));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 11));
  x[0] = (uint32_t)((uint32_t)x[8] + (1024));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[11] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[27]);
  x[23] = (uint32_t)((uint32_t)x[27]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 11));
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[9]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[12] << 16) & 0xffff0000ULL));
  x[12] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[10]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | (((uint32_t)x[12] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[28] + (44))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (154))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (52))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (154))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (60))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[9] = (uint64_t)t; }
  x[22] = x[22] << 3;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[25] = (uint64_t)t; }
  x[11] = x[26];
  x[26] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[22] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (35))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (40))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 24));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (-1024));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 11));
  x[0] = (uint32_t)((uint32_t)x[8] + (-1024));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 11));
  x[11] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[23]);
  x[12] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[13] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | (((uint32_t)x[13] << 16) & 0xffff0000ULL));
  x[13] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[27]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[9]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[13] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (44))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (154))), 2); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (48))), &t, 4); }
  x[2] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[12] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (52))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (154))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (60))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)(0x20ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[27] = x[11];
  x[8] = x[25] + x[8] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[19] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[9] = (uint64_t)t; }
  x[10] = x[19];
  x[23] = x[19] + (40);
  x[0] = x[23];
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (x[22] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[24]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  x[23] = (x[23] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[8] + (x[22] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (320))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_479ab4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[27] = (uint64_t)t; }
  x[24] = (uint32_t)(0x500ULL);
  x[19] = 0ULL;
  x[22] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0xcULL);
  x[23] = (uint32_t)(0ULL | 0x3cULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x5000000ULL);
  goto L_479a44;
L_479a34:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
L_479a38:;
  x[19] = x[19] + (20);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_479ac4;
L_479a44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  x[25] = x[8] + x[19];
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (366))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_479a38;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (352))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (356))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (364))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[25] + (360))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffff8003ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (366))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[25] + (368))), &t, 1); }
  if ((((uint32_t)x[22] >> 31) & 1) != 0) goto L_479a34;
  goto L_479c0c;
L_479ab4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[27] = (uint64_t)t; }
  x[22] = (uint32_t)(0ULL);
L_479ac4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (640))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_479b68;
  x[24] = (uint32_t)(0x500ULL);
  x[19] = 0ULL;
  x[20] = (uint32_t)(0xcULL);
  x[23] = (uint32_t)(0ULL | 0x3cULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x5000000ULL);
  goto L_479af8;
L_479ae8:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
L_479aec:;
  x[19] = x[19] + (20);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_479b68;
L_479af8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  x[25] = x[8] + x[19];
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (686))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_479aec;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (672))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (676))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (684))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[25] + (680))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffff8003ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (686))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[25] + (688))), &t, 1); }
  if ((((uint32_t)x[22] >> 31) & 1) != 0) goto L_479ae8;
  goto L_479c0c;
L_479b68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (960))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_479c0c;
  x[24] = (uint32_t)(0x500ULL);
  x[19] = 0ULL;
  x[20] = (uint32_t)(0xcULL);
  x[23] = (uint32_t)(0ULL | 0x3cULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x5000000ULL);
  goto L_479b98;
L_479b8c:;
  x[19] = x[19] + (20);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_479c0c;
L_479b98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  x[25] = x[8] + x[19];
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (1006))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_479b8c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (992))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (996))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1004))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[25] + (1000))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffff8003ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1006))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[25] + (1008))), &t, 1); }
  if ((((uint32_t)x[22] >> 31) & 1) == 0) goto L_479c0c;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  goto L_479b8c;
L_479c0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  x[19] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
L_479c2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (56))), &t, 8); }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_479c7c;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47b12c;
L_479c40:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_47b794;
L_479c48:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (122))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (4));
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x18ULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] + (-24));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (122))), &t, 2); }
  if ((fn != fv)) goto L_479d10;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff9fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  goto L_47b794;
L_479c7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_479cb0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (197))), 1); x[9] = (uint64_t)t; }
  x[0] = x[22];
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 4));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[28] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[25] + (134))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (140))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a790cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CharacterQueueEP8CHARDATA
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49a570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10EventCheckEP8CHARDATA
L_479cb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (149))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47b120;
  x[10] = 0x479cd4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904398UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904398UL);
  switch (x[10]) { case 0x479cd4ULL: goto L_479cd4; case 0x479ee4ULL: goto L_479ee4; case 0x479f0cULL: goto L_479f0c; case 0x479f68ULL: goto L_479f68; case 0x479fbcULL: goto L_479fbc; default: abort(); }  // jump table
L_479cd4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (188))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x10000ULL);
  x[10] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-16384));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (188))), &t, 4); }
  if ((fn == fv)) goto L_47a014;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (248))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (188))), &t, 4); }
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffbULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (248))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (149))), &t, 1); }
  goto L_47a014;
L_479d10:;
  x[8] = (uint32_t)(0xffULL);
  x[27] = x[19];
  x[19] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] << 2));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x38ULL);
  x[21] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[22] = x[0];
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (122))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (118))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((uint32_t)x[9] >> 28) & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (48));
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (118))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 3));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (108))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (132))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (110))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (140))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (134))), &t, 2); }
  if ((fn != fv)) goto L_479da8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (11))), &t, 1); }
L_479da8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] | (uint64_t)(uint32_t)((uint32_t)x[19] << 8));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[19] << 16));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[19] + 1) : (uint64_t)(uint32_t)x[19]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] << 24));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[10] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 24);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (24))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (122))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47c89cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14SetLightCircleEPNS_18LightSwordData_tagE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x220ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[10] = (uint32_t)(0xa00ULL);
  x[11] = (uint64_t)(((int64_t)((uint64_t)x[28] << 32)) >> 32) << 3;
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  x[19] = x[27];
  x[13] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[9] = x[12] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[12] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[12] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[27]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[11] << 0))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (210))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_47bbd4;
  goto L_47b7a0;
L_479ee4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (188))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (8192));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (188))), &t, 4); }
  if ((fz || fn != fv)) goto L_47a014;
  x[8] = (uint32_t)(0x10000ULL);
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (188))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (149))), &t, 1); }
  goto L_47a014;
L_479f0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (148))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if ((fc && !fz)) goto L_47a028;
  x[0] = (uint32_t)(0x11ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (148))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (151))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (149))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (148))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (151))), &t, 1); }
  goto L_47b120;
L_479f68:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (210))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_47a2a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_47a28c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (153))), 1); x[10] = (uint64_t)t; }
  x[11] = x[11] + (47);
L_479f9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47a290;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (48);
  if (!fc) goto L_479f9c;
  goto L_47a290;
L_479fbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (188))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4096));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x80ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (188))), &t, 4); }
  if ((fn != fv)) goto L_47a014;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_479fe8;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (32))), &t, 8); }
L_479fe8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_479ff8;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (40))), &t, 8); }
L_479ff8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_479c40;
  goto L_47b12c;
L_47a014:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (136))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[0] = x[22];
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47c258UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SetCrystalCharSizeEP8CHARDATAP10ACTIONDATAi
  goto L_47b120;
L_47a028:;
  x[0] = (uint32_t)(0x12ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x18ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (136))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x168ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (160))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xc0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (222))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (128))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] >> 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (136))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (124))), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (223))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (170))), &t, 1); }
  x[9] = (uint32_t)(0xc00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (162))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (130))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[22] = (uint32_t)(0ULL);
  x[25] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 12));
  x[26] = (uint32_t)(0x6ULL);
  x[27] = x[23];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (148))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (126))), &t, 2); }
  goto L_47a100;
L_47a0ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[22] + (2040));
  if (fz) goto L_47a1c8;
L_47a100:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (320))), 8); x[8] = (uint64_t)t; }
  x[9] = x[27] + (320);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  if (x[8] == 0) goto L_47a0ec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (328))), 1); x[8] = (uint64_t)t; }
  x[19] = 0ULL;
  x[24] = (uint32_t)((uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (328))), &t, 1); }
  goto L_47a194;
L_47a128:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[23] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[20] = (uint32_t)(0x100ULL);
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffULL) | (((uint32_t)x[0] >> 0) & 0xffULL));
L_47a13c:;
  x[0] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (360))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (362))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7cULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80808080ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (366))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[19] = x[19] + (20);
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[24] + (204));
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[28] + (368))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (364))), &t, 2); }
  if (fz) goto L_47a0ec;
L_47a194:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[28] = x[27] + x[19];
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (108))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (352))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (110))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (356))), &t, 4); }
  if (fc) goto L_47a128;
  x[20] = (uint32_t)(0x400ULL);
  x[23] = (uint32_t)((uint32_t)x[24]);
  goto L_47a13c;
L_47a1c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x304ULL);
  x[8] = (uint32_t)(0x1000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[22] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (208))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (124))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3040000ULL);
  x[10] = (uint32_t)(0xffecULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (204))), &t, 4); }
  x[8] = (uint32_t)(0x428ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (138))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (210))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (198))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (218))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (222))), &t, 2); }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[22] + (152))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (126))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x10000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (244))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[22] + (156))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (277))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47a24c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (32))), &t, 8); }
L_47a24c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  x[19] = x[25];
  if (x[8] == 0) goto L_47a274;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (40))), &t, 8); }
L_47a274:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  x[0] = (uint32_t)(0xaaaULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (108))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (110))), 2); x[2] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47c370UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11SetHighJumpEiii
  goto L_47b120;
L_47a28c:;
  x[9] = (uint32_t)(0ULL);
L_47a290:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47a2a0;
  x[8] = (uint32_t)(0xff01ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (150))), &t, 2); }
L_47a2a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (151))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47a308;
  if ((uint32_t)x[8] != 0) goto L_47a8c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (150))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47a8c4;
  x[8] = (uint32_t)(0x50ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (188))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x16ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (150))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (150))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_47a8cc;
  goto L_47a94c;
L_47a308:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (150))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_47a324;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (150))), &t, 1); }
L_47a324:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_47a8c4;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x14ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[25] = (uint64_t)t; }
  x[19] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x17fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  x[22] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  goto L_47a390;
L_47a380:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47a4e0;
L_47a390:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 8); x[8] = (uint64_t)t; }
  x[9] = x[23] + (320);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  if (x[8] == 0) goto L_47a380;
  x[26] = 0ULL;
L_47a3a4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (128))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[27] = x[23] + x[26];
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (352))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (130))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (356))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[0] & 0xfULL) << 4);
  x[8] = (uint32_t)((uint32_t)x[8] + (80));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (364))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (136))), 2); x[24] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  x[24] = (uint32_t)((uint32_t)x[8] + (-1024));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[28] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (360))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (362))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x30ULL);
  x[26] = x[26] + (20);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (366))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[27] + (368))), &t, 1); }
  if (!fz) goto L_47a3a4;
  goto L_47a380;
L_47a438:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1474))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (120))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1474))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47aa18;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d20UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[8] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2f40UL)), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)(0x7fffffffULL);
  x[12] = (uint32_t)(0x90ULL);
  goto L_47a4a0;
L_47a480:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (120))), 4); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = ((!fz && fn == fv)) ? (uint64_t)x[10] : (uint64_t)(x[8]);
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
L_47a494:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[10] = x[10] + (320);
  if (fz) goto L_47a9f4;
L_47a4a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[14] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47a494;
  { int8_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 1); x[14] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[14] >> 2) & 1) != 0) goto L_47a4c8;
L_47a4b4:;
  if ((((uint32_t)x[14] >> 31) & 1) == 0) goto L_47a494;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (160))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_47a480;
  goto L_47a494;
L_47a4c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (165))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47a4b4;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47a480;
  goto L_47a4b4;
L_47a4e0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  if (x[0] == 0) goto L_47a888;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1708UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904390UL)), 8); v[8] = (u128)t; }
  x[10] = x[0];
  x[22] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0x1cULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(sp), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x9043a0UL);
  goto L_47a594;
L_47a530:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (x[14] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  x[8] = (uint32_t)(0x15ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[25] + (236))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (276))), &t, 1); }
L_47a564:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[13] = (uint64_t)t; }
  x[8] = x[10] + (x[22] << 3);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[8] + (16))), &t, 8); }
L_47a57c:;
  x[22] = x[22] + (2);
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[14] = x[14] + (16);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[13] + (4);
  if (fz) goto L_47a868;
L_47a594:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5728ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a630;
  x[9] = (uint32_t)(0x47d8ULL);
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3640))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a638;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3360))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a640;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3080))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a648;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2800))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a650;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a658;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2240))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a660;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1960))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a668;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1680))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a670;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1400))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a678;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1120))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a680;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a688;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (560))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a690;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (280))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47a698;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_47a6a0;
  x[8] = x[10] + (x[22] << 3);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 8); }
  goto L_47a57c;
L_47a630:;
  x[0] = (uint32_t)(0x4fULL);
  goto L_47a6a4;
L_47a638:;
  x[0] = (uint32_t)(0x4eULL);
  goto L_47a6a4;
L_47a640:;
  x[0] = (uint32_t)(0x4dULL);
  goto L_47a6a4;
L_47a648:;
  x[0] = (uint32_t)(0x4cULL);
  goto L_47a6a4;
L_47a650:;
  x[0] = (uint32_t)(0x4bULL);
  goto L_47a6a4;
L_47a658:;
  x[0] = (uint32_t)(0x4aULL);
  goto L_47a6a4;
L_47a660:;
  x[0] = (uint32_t)(0x49ULL);
  goto L_47a6a4;
L_47a668:;
  x[0] = (uint32_t)(0x48ULL);
  goto L_47a6a4;
L_47a670:;
  x[0] = (uint32_t)(0x47ULL);
  goto L_47a6a4;
L_47a678:;
  x[0] = (uint32_t)(0x46ULL);
  goto L_47a6a4;
L_47a680:;
  x[0] = (uint32_t)(0x45ULL);
  goto L_47a6a4;
L_47a688:;
  x[0] = (uint32_t)(0x44ULL);
  goto L_47a6a4;
L_47a690:;
  x[0] = (uint32_t)(0x43ULL);
  goto L_47a6a4;
L_47a698:;
  x[0] = (uint32_t)(0x42ULL);
  goto L_47a6a4;
L_47a6a0:;
  x[0] = (uint32_t)(0x41ULL);
L_47a6a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (188))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_47a57c;
  x[1] = (uint32_t)(0x7ffeULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (8))), &t, 8); }
  x[24] = (uint32_t)((uint32_t)x[11]);
  x[20] = (uint32_t)((uint32_t)x[12]);
  x[26] = x[13];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  x[1] = (uint32_t)((uint32_t)x[24] + (2));
  x[2] = (uint32_t)(0x1ULL);
  x[25] = x[0];
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (48))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (-2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (16))), &t, 8); }
  x[26] = (uint32_t)((uint32_t)x[8] << 8);
  x[27] = (uint32_t)((uint32_t)x[9] << 8);
  x[0] = (uint32_t)((uint32_t)x[26]);
  x[1] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[26]);
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27] * (uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[9] = (u128)t; }
  x[26] = (uint32_t)((uint32_t)x[0]);
  x[27] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (188))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[26]);
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[9]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[25] + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[9] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (188))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[26]);
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9043b2UL) + (x[22] << 0))), 2); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffff0000ULL);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[9]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[25] + (176))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[25] + (156))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (197))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (244))), 8); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x47ULL);
  x[9] = x[25];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (197))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (198))), 1); x[8] = (uint64_t)t; }
  v[0] = (v[0] | v[8]) & (u128)0xffffffffffffffffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (202))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[25] + (244))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (198))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (208)), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (208);
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9043bcUL) + (x[22] << 0))), 2); x[19] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[10]);
  x[10] = (uint32_t)(0x4bULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (69))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (152))), 4); v[2] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[19]));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[0])));
  x[8] = x[8] + x[9];
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[2]) * lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[3] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x442cbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15SearchAttribMapEiiiib
  x[12] = (uint32_t)((uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47a834;
  if (x[0] == 0) goto L_47a530;
L_47a834:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffULL);
  x[9] = (uint32_t)(0xc010ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (x[14] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (248))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (248))), &t, 4); }
  if (x[0] == 0) goto L_47a564;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (244))), &t, 4); }
  goto L_47a564;
L_47a868:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00e8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_47a888;
  x[0] = (uint32_t)((uint32_t)x[8] + (-6));
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47c794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21AdjustCrystalPieceNumEii
L_47a888:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  x[19] = x[25];
  if (x[8] == 0) goto L_47a8ac;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (32))), &t, 8); }
L_47a8ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[22] = (uint64_t)t; }
  if (x[8] == 0) goto L_47a8c4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (40))), &t, 8); }
L_47a8c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47a94c;
L_47a8cc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (366))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[23] + (352);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47a9e8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (34))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47aca8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47acd4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (74))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47acf8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (94))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47ad1c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (114))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47ad58;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (134))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47af80;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (154))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = x[28];
  x[28] = x[27];
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47afb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (174))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47b05c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (194))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[20] = (uint64_t)t; }
  x[27] = x[28];
  x[28] = x[10];
  x[19] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47bd58;
L_47a94c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (640))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47a9d4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (686))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[23] + (672);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47a9e8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (34))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47aca8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47acd4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (74))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47acf8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (94))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47ad1c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (114))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47ad58;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (134))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = x[28];
  x[28] = x[27];
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47af70;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (154))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47afb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (174))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47b05c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (194))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[20] = (uint64_t)t; }
  x[27] = x[28];
  x[28] = x[10];
  x[19] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47bd58;
L_47a9d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (960))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47b120;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (1006))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[23] + (992);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47aca0;
L_47a9e8:;
  x[9] = 0ULL;
  x[22] = x[8] + (14);
  goto L_47b074;
L_47a9f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47aa18;
  { int8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_47aa0c;
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (165))), &t, 1); }
L_47aa0c:;
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_47aa18;
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (160))), &t, 2); }
L_47aa18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (152))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (154))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[26] = x[28];
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[23] + (136))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x11e0000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (140))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (164))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1474))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1474))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47ab2c;
  x[19] = 0ULL;
  x[20] = (uint32_t)(0xcULL);
  x[22] = (uint32_t)(0x500ULL);
L_47aa8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); v[0] = (u128)t; }
  x[28] = x[23] + x[19];
  v[0] = lift_vshift(v[0], 0, 32, 2, 8);  // shl
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[28] + (352))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[9] = (uint32_t)(0ULL | 0x3cULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (364))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[8] + (-512));
  x[0] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[24] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[22] & (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (360))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[23] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[22] & (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (362))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x4ULL);
  x[19] = x[19] + (20);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (366))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[28] + (368))), &t, 1); }
  if (!fz) goto L_47aa8c;
L_47ab2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (640))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47abe0;
  x[19] = 0ULL;
  x[20] = (uint32_t)(0xcULL);
  x[22] = (uint32_t)(0x500ULL);
L_47ab40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); v[0] = (u128)t; }
  x[28] = x[23] + x[19];
  v[0] = lift_vshift(v[0], 0, 32, 2, 8);  // shl
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[28] + (672))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[9] = (uint32_t)(0ULL | 0x3cULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (684))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[8] + (-512));
  x[0] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[24] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[22] & (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (680))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[23] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[22] & (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (682))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x4ULL);
  x[19] = x[19] + (20);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xc8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (686))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[28] + (688))), &t, 1); }
  if (!fz) goto L_47ab40;
L_47abe0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5840ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ac94;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (280))), 2); x[9] = (uint64_t)t; }
  x[28] = x[26];
  if ((uint32_t)x[9] == 0) goto L_47acb4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (560))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47acbc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47acc4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1120))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ace0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1400))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ace8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1680))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ad04;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1960))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ad0c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2240))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ad28;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ad30;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2800))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47ad64;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3080))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af58;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3360))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af8c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3640))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3920))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47afc0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4200))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  x[28] = x[26];
  if ((uint32_t)x[8] != 0) goto L_479500;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x5fULL);
  goto L_47ad68;
L_47ac8c:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x18ULL);
  goto L_4794fc;
L_47ac94:;
  x[0] = (uint32_t)(0x50ULL);
L_47ac98:;
  x[28] = x[26];
  goto L_47ad68;
L_47aca0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (34))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47accc;
L_47aca8:;
  x[22] = x[8] + (34);
  x[9] = (uint32_t)(0x1ULL);
  goto L_47b074;
L_47acb4:;
  x[0] = (uint32_t)(0x51ULL);
  goto L_47ad68;
L_47acbc:;
  x[0] = (uint32_t)(0x52ULL);
  goto L_47ad68;
L_47acc4:;
  x[0] = (uint32_t)(0x53ULL);
  goto L_47ad68;
L_47accc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47acf0;
L_47acd4:;
  x[22] = x[8] + (54);
  x[9] = (uint32_t)(0x2ULL);
  goto L_47b074;
L_47ace0:;
  x[0] = (uint32_t)(0x54ULL);
  goto L_47ad68;
L_47ace8:;
  x[0] = (uint32_t)(0x55ULL);
  goto L_47ad68;
L_47acf0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (74))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47ad14;
L_47acf8:;
  x[22] = x[8] + (74);
  x[9] = (uint32_t)(0x3ULL);
  goto L_47b074;
L_47ad04:;
  x[0] = (uint32_t)(0x56ULL);
  goto L_47ad68;
L_47ad0c:;
  x[0] = (uint32_t)(0x57ULL);
  goto L_47ad68;
L_47ad14:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (94))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47ad38;
L_47ad1c:;
  x[22] = x[8] + (94);
  x[9] = (uint32_t)(0x4ULL);
  goto L_47b074;
L_47ad28:;
  x[0] = (uint32_t)(0x58ULL);
  goto L_47ad68;
L_47ad30:;
  x[0] = (uint32_t)(0x59ULL);
  goto L_47ad68;
L_47ad38:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (114))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = x[28];
  x[28] = x[27];
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47af68;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  x[27] = x[28];
  x[28] = x[10];
L_47ad58:;
  x[22] = x[8] + (114);
  x[9] = (uint32_t)(0x5ULL);
  goto L_47b074;
L_47ad64:;
  x[0] = (uint32_t)(0x5aULL);
L_47ad68:;
  x[1] = (uint32_t)(0x7fffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (168))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (216))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[13] = (uint64_t)t; }
  x[11] = x[0];
  x[20] = (uint32_t)(0x2ULL);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (32))), 16); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[8] = (uint64_t)t; }
  x[9] = x[13] + (156);
  x[10] = x[13] + (172);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[13] + (156))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[13] + (172))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[13] + (188))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (204))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (216))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11] + (208)), &t, 8); }
  x[11] = x[11] + (208);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 4), 4); x[2] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | 0x10000000ULL);
  x[22] = (uint32_t)(0x4ULL);
  x[12] = x[23];
  x[8] = (uint32_t)((uint32_t)x[1] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[2] << 8);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (152))), &t, 4); }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[10] = (uint64_t)t; }
  x[23] = x[0];
  x[3] = (uint32_t)(0x7fULL);
  x[19] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (197))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (197))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (198))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] | 0x800ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (244))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (244))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (202))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (198))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (136))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x804ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (254))), &t, 2); }
  x[8] = (uint32_t)(0x4bULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (69))), &t, 1); }
  x[8] = (uint32_t)(0x30000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (248))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (222))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[12] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (224))), &t, 2); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[0] + (144))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x11ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (8))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5840ULL);
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af00;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (280))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af08;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (560))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af10;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (840))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af18;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1120))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1400))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af28;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1680))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af30;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1960))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af38;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2240))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af40;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af48;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2800))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af50;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3080))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af60;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3360))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47af94;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3640))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47afa4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (3920))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_47afcc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4200))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  x[28] = x[26];
  if ((uint32_t)x[8] != 0) goto L_479500;
  x[0] = (uint32_t)(0x5fULL);
  goto L_47afd4;
L_47af00:;
  x[0] = (uint32_t)(0x50ULL);
  goto L_47afd4;
L_47af08:;
  x[0] = (uint32_t)(0x51ULL);
  goto L_47afd4;
L_47af10:;
  x[0] = (uint32_t)(0x52ULL);
  goto L_47afd4;
L_47af18:;
  x[0] = (uint32_t)(0x53ULL);
  goto L_47afd4;
L_47af20:;
  x[0] = (uint32_t)(0x54ULL);
  goto L_47afd4;
L_47af28:;
  x[0] = (uint32_t)(0x55ULL);
  goto L_47afd4;
L_47af30:;
  x[0] = (uint32_t)(0x56ULL);
  goto L_47afd4;
L_47af38:;
  x[0] = (uint32_t)(0x57ULL);
  goto L_47afd4;
L_47af40:;
  x[0] = (uint32_t)(0x58ULL);
  goto L_47afd4;
L_47af48:;
  x[0] = (uint32_t)(0x59ULL);
  goto L_47afd4;
L_47af50:;
  x[0] = (uint32_t)(0x5aULL);
  goto L_47afd4;
L_47af58:;
  x[0] = (uint32_t)(0x5bULL);
  goto L_47afc4;
L_47af60:;
  x[0] = (uint32_t)(0x5bULL);
  goto L_47afd0;
L_47af68:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (134))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47afac;
L_47af70:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  x[27] = x[28];
  x[28] = x[10];
L_47af80:;
  x[22] = x[8] + (134);
  x[9] = (uint32_t)(0x6ULL);
  goto L_47b074;
L_47af8c:;
  x[0] = (uint32_t)(0x5cULL);
  goto L_47afc4;
L_47af94:;
  x[0] = (uint32_t)(0x5cULL);
  goto L_47afd0;
L_47af9c:;
  x[0] = (uint32_t)(0x5dULL);
  goto L_47afc4;
L_47afa4:;
  x[0] = (uint32_t)(0x5dULL);
  goto L_47afd0;
L_47afac:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (154))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47b054;
L_47afb4:;
  x[22] = x[8] + (154);
  x[9] = (uint32_t)(0x7ULL);
  goto L_47b064;
L_47afc0:;
  x[0] = (uint32_t)(0x5eULL);
L_47afc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  goto L_47ac98;
L_47afcc:;
  x[0] = (uint32_t)(0x5eULL);
L_47afd0:;
  x[28] = x[26];
L_47afd4:;
  x[1] = (uint32_t)(0x7ffeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (152))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  x[24] = x[0];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (156))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (156))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (202))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (244))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (198))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (254))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (188))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (188))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (164))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47b02c;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (197))), 1); x[8] = (uint64_t)t; }
  goto L_47b048;
L_47b02c:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[24];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[9] + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (197))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_47b048:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (197))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  goto L_479500;
L_47b054:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (174))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47bd2c;
L_47b05c:;
  x[22] = x[8] + (174);
  x[9] = (uint32_t)(0x8ULL);
L_47b064:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  x[27] = x[28];
  x[28] = x[10];
L_47b074:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (128))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x14ULL);
  x[19] = x[8] + x[9] * x[11];
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[19]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (130))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[20] = (uint32_t)(0xcULL);
  x[9] = (uint32_t)(0ULL | 0x3cULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[24] = (uint32_t)((uint32_t)x[8] + (-1024));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0x27fULL);
  x[23] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (16))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[19] = (uint64_t)t; }
L_47b120:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_479c40;
L_47b12c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (160))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (160))), &t, 2); }
  if (fz) goto L_47b2e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_47b164;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (156))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x42200000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[22] + (156))), &t, 4); }
L_47b164:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[27] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (246))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_47b20c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (258))), 1); x[9] = (uint64_t)t; }
  x[8] = x[22] - x[0];
  x[10] = (uint32_t)(0xaf8bULL);
  x[8] = x[8] >> 3;
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x8af80000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47b20c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (162))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (220))), 2); x[19] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (80));
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (162))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] >> 10);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (220))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[0] << 38)) >> 48));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (228))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (228))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (148))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47b1f0;
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (132))), &t, 2); }
L_47b1f0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (160))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[19] = x[27];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47b2a4;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (160))), &t, 2); }
  goto L_47b2a4;
L_47b20c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (152))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[1] = sp + (96);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = (u128)(uint64_t)(0xc1a00000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[19] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4435a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18GetCharDefenceRectEP8CHARDATAP11rectint_tag
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47b288;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (40));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47b288;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (156))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[1] = (u128)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_47b288;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0xffecULL);
  x[10] = (uint32_t)(0x428ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (162))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (198))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (218))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (222))), &t, 2); }
  goto L_47b28c;
L_47b288:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (182))), &t, 2); }
L_47b28c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[27];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47b2a4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (132))), &t, 2); }
L_47b2a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (154))), 1); x[0] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_47b4a0;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if (fz) goto L_47b4b8;
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_47b4cc;
L_47b2e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  if (x[9] == 0) goto L_47b374;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (366))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (386))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (406))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (366))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (426))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (386))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (446))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (406))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (466))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (426))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (486))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (446))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (506))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (466))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (526))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (486))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (546))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (506))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (526))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (546))), &t, 2); }
L_47b374:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (640))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47b3f4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (686))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (706))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (726))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (686))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (746))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (706))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (766))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (726))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (786))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (746))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (806))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (766))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (826))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (786))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (846))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (806))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (866))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (826))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (846))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (866))), &t, 2); }
L_47b3f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (960))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47b474;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1006))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1026))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1046))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1006))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1066))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1026))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1086))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (1046))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1106))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1066))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1126))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1086))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1146))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (1106))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1166))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1186))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1146))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffff7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1166))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1186))), &t, 2); }
L_47b474:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47b48c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (32))), &t, 8); }
L_47b48c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47b49c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (40))), &t, 8); }
L_47b49c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (154))), 1); x[0] = (uint64_t)t; }
L_47b4a0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (154))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_47b794;
  goto L_479c48;
L_47b4b8:;
  x[0] = (uint32_t)(0x19ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[25] + (154))), &t, 1); }
L_47b4cc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (148))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x60ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] + (-96));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (25))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (148))), 1); x[8] = (uint64_t)t; }
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[28];
  x[21] = x[0];
  x[11] = (uint32_t)(0x3aULL);
  x[25] = (uint32_t)(0xcULL);
  x[9] = x[10] | 0x3ULL;
  x[26] = (uint32_t)(0x3b800000ULL);
  x[22] = x[12] + (-2);
  x[27] = (uint32_t)(0xa00ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 1); }
  goto L_47b680;
L_47b538:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(-((uint32_t)x[9] >> 1));
L_47b544:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (220))), 2); v[1] = (u128)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[26]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (156))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (22))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (30))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] | 0xffffffe0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  x[15] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint64_t)(((int64_t)((uint64_t)x[19] << 32)) >> 32) << 3;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[25] = (uint64_t)r; }
  x[25] = (uint32_t)x[25];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
  x[13] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[27];
  x[12] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[8] = (uint64_t)t; }
  x[11] = x[12] + x[9] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[8];
  x[14] = x[8] + (40);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[15]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (x[10] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[8] + (72))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (40))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (56))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[8] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[8] + (80);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[15]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[11] + (x[10] << 0))), &t, 8); }
  if (fz) goto L_47b6ec;
L_47b680:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[19] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[22] : (uint64_t)((uint32_t)x[28]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (152))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[2] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[26]);
  x[20] = (uint32_t)((uint32_t)x[8] + (-16));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[20]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (12))), &t, 2); }
  if ((((uint32_t)x[20] >> 31) & 1) == 0) goto L_47b538;
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  goto L_47b544;
L_47b6ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (80)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[9] = x[12] + x[9] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x220ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = x[10] | 0x1ULL;
  x[12] = x[12] << 3;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (x[12] << 0))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[0] = (u128)t; }
  x[10] = x[22] << 3;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (16))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[8] + (16);
  x[8] = x[8] + (32);
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[26] = (uint64_t)t; }
  x[19] = x[25];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[25]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_479c48;
L_47b794:;
  x[22] = x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (210))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_47bbd4;
L_47b7a0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (144))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (142))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (146))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (142))), &t, 2); }
  x[10] = (uint32_t)(((uint32_t)x[9] >> 28) & 0x7ULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 51));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[11] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (144))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (146))), &t, 2); }
  if ((!fz && fn == fv)) goto L_47b800;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (210))), &t, 1); }
  goto L_47b95c;
L_47b800:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47b95c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (116))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[20] = x[19];
  x[8] = (uint32_t)((uint32_t)x[0] + (896));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (108))), 2); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[0] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (132))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (116))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (110))), 2); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[0] >> 8));
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (140))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (134))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)(0x5556ULL);
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | 0x55550000ULL);
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (130))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[9] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[9] << 24));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (8))), &t, 4); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[9] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (24))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] << 24);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (126))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[19]);
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (126))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (126))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[19]);
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[19] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (112);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (126))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (130))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47bf34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetLightSwordEPNS_18LightSwordData_tagE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (130))), 2); x[9] = (uint64_t)t; }
L_47b95c:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_47bb38;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (64))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  x[11] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[8] = (uint32_t)((uint32_t)x[11] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[10] = (uint32_t)(0x52ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (72))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (80))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (75))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (64))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (132))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (124))), 2); x[19] = (uint64_t)t; }
  x[22] = x[23];
  x[23] = x[26] + (64);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (132))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (126))), 2); x[20] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[0] >> 8));
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[0] >> 8));
  x[12] = (uint32_t)((uint32_t)x[21] + (384));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[28];
  x[13] = (uint32_t)(0x4000000ULL);
  x[27] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[24] = 0ULL;
  x[26] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[9]);
  x[9] = x[22] + (56);
  x[19] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] << 16));
  x[25] = x[11] << 3;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (88))), &t, 8); }
  goto L_47baec;
L_47ba04:;
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[19] >> 16));
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[28] << 40)) >> 48));
  x[10] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[10] >> 12));
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] >> 12));
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[20] << 40)) >> 48));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[11] >> 12));
  x[9] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[9] >> 12));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (84))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[23]), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[14] = (uint32_t)(0xa00ULL);
  x[24] = x[24] + (4);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[13] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[14];
  x[11] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[25] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[10] = x[11] + x[8] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[25] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (x[25] << 0))), &t, 8); }
  x[9] = (uint32_t)(0x4000000ULL);
  x[19] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[9]);
  if (fz) goto L_47bb40;
L_47baec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x101ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(x[8]), &t, 4); }
  x[20] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (16))), &t, 4); }
  if ((fn != fv)) goto L_47bb24;
  x[10] = (uint32_t)((uint32_t)x[10] + (-128));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (32))), &t, 4); }
L_47bb24:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x101ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47ba04;
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (48))), &t, 4); }
  goto L_47ba04;
L_47bb38:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  goto L_47bb58;
L_47bb40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  x[19] = x[25];
L_47bb58:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x220ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa00ULL);
  x[11] = (uint64_t)(((int64_t)((uint64_t)x[28] << 32)) >> 32) << 3;
  x[14] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[9] = x[12] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 8); x[9] = (uint64_t)t; }
  x[13] = x[12];
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[12] = (uint64_t)t; }
  x[9] = x[13] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 8); x[10] = (uint64_t)t; }
  x[12] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[19]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[11] << 0))), &t, 8); }
L_47bbd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_47bcf8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (320))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47bc34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (366))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (386))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (406))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (426))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (446))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 15);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (466))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (486))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (506))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (526))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (546))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
L_47bc34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (640))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_47bc8c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (686))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (706))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (726))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (746))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (766))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (786))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (806))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (826))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (846))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (866))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
L_47bc8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (960))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_47bce4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1006))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1026))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1046))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1066))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1086))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1106))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1126))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1146))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1166))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1186))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 15));
L_47bce4:;
  if ((uint32_t)x[8] != 0) goto L_47bcf8;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (320))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (640))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (960))), &t, 8); }
L_47bcf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47bd64;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (272);
  return lift_x01{x[0], x[1]};
L_47bd2c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (194))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[20] = (uint64_t)t; }
  x[27] = x[28];
  x[28] = x[10];
  x[19] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47b120;
L_47bd58:;
  x[22] = x[8] + (194);
  x[9] = (uint32_t)(0x9ULL);
  goto L_47b074;
L_47bd64:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_47911c(0x47911cUL, (void *)&asm_47911c);
