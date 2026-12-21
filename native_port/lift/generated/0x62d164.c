#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Set_BackAuraPK16BackAuraSetParamP11CHAR_ACTIONiiiiii @ 0x52d164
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

static lift_x01 asm_52d164(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[7]);
  x[22] = (uint32_t)((uint32_t)x[6]);
  x[21] = (uint32_t)((uint32_t)x[5]);
  x[24] = (uint32_t)((uint32_t)x[4]);
  x[25] = (uint32_t)((uint32_t)x[3]);
  x[26] = (uint32_t)((uint32_t)x[2]);
  x[27] = x[1];
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_52d4a0;
  x[8] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x46ULL);
  x[28] = x[0];
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x52d4d8ULL); memcpy((void *)(x[0]), &t, 8); }
  x[1] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp), &t, 8); }
  x[9] = 0x52d4d8ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[28] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[28] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[28] + (46))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[28] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[28] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[28] + (54))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (52))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = x[29] + (-96);
  x[3] = x[29] + (-92);
  x[4] = x[29] + (-92);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (40))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (56))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[29] + (-92))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[29] + (-96))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5137f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Get_AnimeControlDataPviPhS0_S0_
  x[8] = x[0] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[28] + (32))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (58))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (59))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (60))), &t, 1); }
  if ((fn != fv)) goto L_52d494;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0x100ULL);
  x[26] = (uint32_t)(0x1eULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[22] = (uint64_t)t; }
  x[8] = x[20] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (104))), &t, 8); }
  x[8] = x[20] + (26);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  x[8] = x[20] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  x[8] = x[20] + (30);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  x[8] = x[20] + (36);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  x[8] = x[20] + (34);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  x[8] = x[20] + (40);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  x[8] = x[20] + (38);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  x[8] = x[22] + (46);
  x[27] = (uint32_t)(0xf240ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (20))), &t, 4); }
  goto L_52d2e8;
L_52d2c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[22] = x[22] + (70);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (70);
  if (fz) goto L_52d494;
L_52d2e8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (4))), &t, 1); }
  x[21] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (19))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 1); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (21))), 1); x[8] = (uint64_t)t; }
  x[28] = 0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (3))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2))), &t, 1); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1))), &t, 1); }
  goto L_52d3a4;
L_52d350:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 2);
L_52d35c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[19] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[28] = x[28] + (1);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 2); }
  x[21] = x[21] + (2);
  if (fz) goto L_52d2c8;
L_52d3a4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[9] = (uint32_t)(0x38ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[19] = (uint32_t)((uint32_t)x[8] >> 2);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[9] = (uint32_t)(0x6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 1); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[26]);
  x[9] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (23))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  if ((((uint32_t)x[28] >> 0) & 1) != 0) goto L_52d414;
  x[9] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] >> 2));
  goto L_52d420;
L_52d414:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 2);
L_52d420:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-32))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[25] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint32_t)x[27] - (uint64_t)((int32_t)(uint32_t)x[22] >> 2));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (-24))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[25]);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 1); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (25))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  if ((((uint32_t)x[28] >> 1) & 1) != 0) goto L_52d350;
  x[9] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(-((uint32_t)x[8] >> 2));
  goto L_52d35c;
L_52d494:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[0] = (uint64_t)t; }
  goto L_52d4a4;
L_52d4a0:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
L_52d4a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52d4d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_52d4d4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_52d164(0x52d164UL, (void *)&asm_52d164);
