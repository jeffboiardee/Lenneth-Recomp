#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x59d9d8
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

static lift_x01 asm_59d9d8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9182c0UL)), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-72))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (75))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (72))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (73))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (74))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (77))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (80))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (81))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (82))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (84))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (85))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (86))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9182d0UL)), 16); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[2]);
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (32))) + 16), &t, 16); }
  x[20] = (uint32_t)((uint32_t)x[1]);
  x[9] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[4] * (int64_t)(int32_t)(uint32_t)x[9]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[21] = x[0];
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  x[23] = x[0];
  x[1] = sp + (28);
  x[2] = sp + (24);
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (4))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (12);
  x[3] = sp + (8);
  x[4] = sp + (4);
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (4))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[10] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6464))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x7ULL) | (((uint32_t)x[10] >> 0) & 0x7ULL));
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb112f4UL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (12));
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = x[8] + (x[10] << 5);
  x[8] = x[8] + (x[9] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (12))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb112f8UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb112f6UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb112f9UL)), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (6))), 1); x[8] = (uint64_t)t; }
  x[3] = sp + (32);
  x[4] = sp + (72);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb112faUL)), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (7))), 1); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[19]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb112fbUL)), &t, 1); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0xb112ecUL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x91835cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59ebb4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59ebb4
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59db88;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[25] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_59db88:;
  abort();
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[5]);
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[19] = (uint32_t)((uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-72))), &t, 8); }
  x[8] = (uint32_t)(0xc96ULL);
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  x[8] = (uint32_t)(0x1cULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (75))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (72))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (73))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (74))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (77))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (80))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (81))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (82))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (84))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (85))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((sp + (86))), &t, 1); }
  if (!fz) goto L_59dc24;
  x[8] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
L_59dc24:;
  x[9] = (uint32_t)(0x8c0000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (58))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (66))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (64))), &t, 2); }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (52))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (68))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (42))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_59dc90;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[4] + 1) : (uint64_t)(uint32_t)x[4]);
  x[9] = (uint32_t)(0xc96ULL);
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[4] << 3);
  goto L_59dcc0;
L_59dc90:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b26ULL);
  x[11] = (uint32_t)(0x1000ULL);
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  x[25] = (uint32_t)(0x50ULL);
  x[12] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3fULL);
  x[11] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[12] << 5));
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (2))), &t, 2); }
L_59dcc0:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 2); }
  x[9] = (uint32_t)(0x18ULL);
  x[9] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[22] * (int64_t)(int32_t)(uint32_t)x[9]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0ULL);
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  x[23] = x[0];
  x[1] = sp + (36);
  x[2] = sp + (32);
  x[3] = sp + (28);
  x[4] = sp + (24);
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (20))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (20);
  x[3] = sp + (16);
  x[4] = sp + (12);
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[10] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6464))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x7ULL) | (((uint32_t)x[10] >> 0) & 0x7ULL));
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11310UL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (12));
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = x[8] + (x[10] << 5);
  x[8] = x[8] + (x[9] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (20))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[8] = (uint64_t)t; }
  x[0] = x[21] + (32);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11314UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11315UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11312UL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (6))), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[25]);
  x[3] = sp + (40);
  x[4] = sp + (72);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11316UL)), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (7))), 1); x[8] = (uint64_t)t; }
  x[6] = sp;
  x[1] = (uint32_t)((uint32_t)x[19]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11317UL)), &t, 1); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0xb11308UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59ebb4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59ebb4
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59dddc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_59dddc:;
  abort();
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((sp + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((sp + (24))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (16))), &t, 8); }
  x[9] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  x[12] = (uint32_t)(0x18ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (72))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[3] + (7));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[3]));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[12] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[5] * (int64_t)(int32_t)(uint32_t)x[12]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[12] + (2320))), 4); x[12] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[10] = (uint32_t)((uint32_t)x[3] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] << 5);
  x[8] = x[9] + (x[12] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[3]));
  x[9] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[1]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[2] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0ULL);
  x[23] = (uint32_t)((uint32_t)x[5]);
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[24] = (uint32_t)((uint32_t)x[3]);
  x[27] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  x[25] = x[0];
  x[1] = sp + (68);
  x[2] = sp + (64);
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (52))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (44))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (52);
  x[3] = sp + (48);
  x[4] = sp + (44);
  x[1] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[10] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6464))), 2); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x8ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x7ULL) | (((uint32_t)x[10] >> 0) & 0x7ULL));
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1132cUL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (3))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (12));
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[8] = x[8] + (x[10] << 5);
  x[8] = x[8] + (x[9] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (52))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1eULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11330UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11331UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1132eUL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[28]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[28] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11332UL)), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (7))), 1); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11329UL)), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[27] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[5] = (uint32_t)((uint32_t)x[22] << 3);
  x[4] = (uint32_t)(0x96ULL);
  x[0] = x[27];
  x[2] = (uint32_t)((uint32_t)x[28]);
  x[21] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11324UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11328UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1132aUL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11333UL)), &t, 1); }
  x[3] = (uint64_t)&LIFT_DATA_AT(0xb11324UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x59e6c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_RingTexPmiiPK8tagRibonii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0ULL);
  x[9] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[23] * (int64_t)(int32_t)(uint32_t)x[9]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  x[24] = x[0];
  x[1] = sp + (68);
  x[2] = sp + (64);
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (52))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (44))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (52);
  x[3] = sp + (48);
  x[4] = sp + (44);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[22] + (63));
  x[9] = x[8] + (x[9] << 1);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0x7ULL) | (((uint32_t)x[10] >> 0) & 0x7ULL));
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (12));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6464))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (x[10] << 5);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[22]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffc0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11348UL)), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[10]);
  x[14] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (-32));
  x[9] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (52))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[12] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  x[8] = x[8] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1134cUL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1134dUL)), &t, 1); }
  x[25] = (uint32_t)((uint32_t)x[25] & 0xffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1134aUL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[21]);
  x[26] = (uint32_t)((uint32_t)x[26] & 0xffULL);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[12] = (uint32_t)((uint32_t)x[10] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[11] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[9] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1134eUL)), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (7))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 5);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11344UL)), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 1));
  x[24] = (uint32_t)((uint32_t)x[10] << 1);
  x[2] = (uint32_t)((uint32_t)x[28] + (-50));
  x[11] = (uint32_t)((uint32_t)x[11] >> 5);
  x[9] = (uint32_t)((uint32_t)x[9] >> 5);
  x[4] = (uint32_t)(0x96ULL);
  x[0] = x[27];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint64_t)&LIFT_DATA_AT(0xb11340UL);
  x[5] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11340UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11345UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb11346UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1134fUL)), &t, 1); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xb11340UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x59e6c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_RingTexPmiiPK8tagRibonii
  x[8] = (uint32_t)((uint32_t)x[22] + (32));
  x[9] = (uint32_t)((uint32_t)x[22] + (95));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffc0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (-32));
  x[10] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[25]);
  x[11] = (uint32_t)((uint32_t)x[9] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[26]);
  x[12] = (uint32_t)((uint32_t)x[10] + (31));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[8] + (31));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 5);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)((uint32_t)x[28] + (-35));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (4))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] >> 5);
  x[8] = (uint32_t)((uint32_t)x[8] >> 5);
  x[5] = (uint32_t)((uint32_t)x[24] + (256));
  x[4] = (uint32_t)(0x96ULL);
  x[0] = x[27];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[3] = x[23];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (5))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (6))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x59e6c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_RingTexPmiiPK8tagRibonii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59e1cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_59e1cc:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_59d9d8(0x59d9d8UL, (void *)&asm_59d9d8);
