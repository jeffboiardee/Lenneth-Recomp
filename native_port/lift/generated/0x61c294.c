#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Draw_MildBoxPmiiiiiihhhhs @ 0x51c294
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

static lift_x01 asm_51c294(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[6] + (3072));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  x[15] = (uint32_t)((uint32_t)x[6] & 0xfffULL);
  x[13] = (uint32_t)((uint32_t)x[13] & 0xfffULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((sp + (72))), &t, 8); }
  x[19] = x[0];
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[3] + 1) : (uint64_t)(uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[15] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[7] & 0xffULL);
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[4] + 1) : (uint64_t)(uint32_t)x[4]);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 1));
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[7] >> 1));
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 1));
  x[17] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[5]);
  x[7] = (uint32_t)((0 - (uint32_t)x[0] * (uint32_t)x[15]));
  x[20] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[22] = (uint32_t)((0 - (uint32_t)x[0] * (uint32_t)x[13]));
  x[5] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[5]);
  x[23] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[15]);
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[13]);
  x[24] = (uint32_t)((0 - (uint32_t)x[14] * (uint32_t)x[15]));
  x[25] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[13]);
  x[26] = (uint32_t)((0 - (uint32_t)x[14] * (uint32_t)x[13]));
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[15]);
  x[27] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[13]);
  x[13] = (uint32_t)((0 - (uint32_t)x[16] * (uint32_t)x[13]));
  x[15] = (uint32_t)((0 - (uint32_t)x[16] * (uint32_t)x[15]));
  x[16] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[20]);
  x[28] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[5]);
  x[30] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[25]);
  x[25] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[25]);
  x[24] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[13]);
  x[27] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[15]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[16] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[20]);
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[15] = (uint32_t)((uint32_t)x[28] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[5]);
  x[28] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[28]));
  x[15] = (uint32_t)((uint32_t)x[20] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[20]));
  x[15] = (uint32_t)((uint32_t)x[5] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[5]));
  x[15] = (uint32_t)((uint32_t)x[7] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[7]));
  x[15] = (uint32_t)((uint32_t)x[22] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[22]));
  x[15] = (uint32_t)((uint32_t)x[23] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[23]));
  x[15] = (uint32_t)((uint32_t)x[0] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[0]));
  x[7] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[7] >> 12));
  x[23] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[23] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((sp + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((sp + (48))) + 4), &t, 4); }
  x[7] = (uint32_t)((uint32_t)x[30] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[22] >> 12));
  x[0] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[0] >> 12));
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[30]));
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[27] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[27]));
  x[22] = (uint32_t)((uint32_t)x[25] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[22] : (uint64_t)((uint32_t)x[25]));
  x[25] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[17]));
  x[25] = (uint32_t)((uint32_t)x[24] + (4095));
  x[7] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[7] >> 12));
  x[22] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[22] >> 12));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((sp + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((sp + (56))) + 4), &t, 4); }
  x[7] = (uint32_t)((uint32_t)x[26] + (4095));
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[24]));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[13] + (4095));
  x[0] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[0] >> 12));
  x[17] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[26]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((sp + (24))) + 4), &t, 4); }
  x[17] = (uint32_t)((uint32_t)x[14] + (4095));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[22] >> 12));
  x[13] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[14]));
  x[16] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[16] >> 12));
  x[0] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[28] >> 12));
  x[20] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[20] >> 12));
  x[5] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[5] >> 12));
  x[7] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[7] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  x[13] = (uint32_t)((uint32_t)x[2] - (uint64_t)((int32_t)(uint32_t)x[14] >> 12));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (16))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (24))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1384))), 8); x[1] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[12]);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[13] = (uint32_t)((uint32_t)x[16] + ((uint32_t)x[0] << 16));
  x[14] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[5] << 16));
  x[16] = x[1] + (32);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[23] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[1] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[1] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 4), 4); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (32))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  x[6] = (uint32_t)(0x28ULL);
  x[17] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[14] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[1] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)(0x2aULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = x[2] | 0x3ULL;
  x[16] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[6]));
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[1]), &t, 8); }
  x[2] = (uint32_t)((uint32_t)x[17] + ((uint32_t)x[0] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (24))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[16] = (uint64_t)t; }
  x[16] = x[16] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[1]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (40))), 2); x[16] = (uint64_t)t; }
  x[1] = (x[1] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[19]), &t, 8); }
  if ((uint32_t)x[3] == 0) goto L_51c71c;
  if ((uint32_t)x[4] == 0) goto L_51c71c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[0] = (uint32_t)(0x38ULL);
  x[1] = (uint32_t)(0x3aULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[1] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[0]));
  x[17] = x[14] + (40);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[0] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[17] = (uint64_t)t; }
  x[0] = x[0] | 0x3ULL;
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[17] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (11))), &t, 1); }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[13] = (uint64_t)t; }
  x[13] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[13] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[17] = x[14] + (40);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[0] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (8))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[17] = (uint64_t)t; }
  x[0] = x[0] | 0x3ULL;
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[17] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (11))), &t, 1); }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[14] + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[13] = (uint64_t)t; }
  x[13] = x[13] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[13] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[2] = (uint64_t)t; }
  x[14] = x[2] + (40);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[2] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[6] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[14] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[2] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[2] + (12))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[0] = (uint64_t)t; }
  x[6] = x[6] | 0x3ULL;
  x[4] = (uint32_t)((uint32_t)x[17] + ((uint32_t)x[0] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[2] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[2] + (20))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[5] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[5] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[2] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[2] + (28))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[7] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[2]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (11))), &t, 1); }
  x[5] = (uint32_t)((uint32_t)x[5] + ((uint32_t)x[7] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[2] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[5] = (uint64_t)t; }
  x[5] = x[5] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)(x[2]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[5] = (uint64_t)t; }
  x[2] = (x[2] & ~0x3ULL) | ((x[5] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (1384))), 8); x[5] = (uint64_t)t; }
  x[6] = x[5] + (40);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[2] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[5] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[5] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[5] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[5] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[5] + (32))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[3] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[2] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[5] + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[2] = (uint64_t)t; }
  x[3] = x[3] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[5]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[5] + (11))), &t, 1); }
  x[15] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[2] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[5] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[5] + (24))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  x[15] = x[15] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[5]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  x[5] = (x[5] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)(x[19]), &t, 8); }
L_51c71c:;
  x[15] = (uint32_t)((uint32_t)x[16] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51c888;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] >> 1);
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x7f00ULL) | (((uint32_t)x[10] << 8) & 0x7f00ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1384))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x7f0000ULL) | (((uint32_t)x[9] << 16) & 0x7f0000ULL));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = x[2] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[15] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[2] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); v[1] = (u128)t; }
  x[16] = (uint32_t)(0x40ULL);
  x[1] = (uint32_t)(0x42ULL);
  v[0] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  x[10] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[16]));
  x[9] = x[9] | 0x3ULL;
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[2] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[2]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[2] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[14] << 16));
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[2]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[2] = (x[2] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[15] = (uint64_t)t; }
  x[16] = x[15] + (24);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  x[9] = x[15] + (12);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(v[0] >> 32); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[17] + ((uint32_t)x[0] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (16))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[15] + (11))), &t, 1); }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[15]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[15]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[15] = (uint64_t)t; }
  x[14] = x[15] + (24);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[15] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[15] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[15] + (16))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[15] + (11))), &t, 1); }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[15]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[15]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[13] = (uint64_t)t; }
  x[14] = x[13] + (24);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[12] = (uint64_t)t; }
  x[14] = x[14] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[13]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (11))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[19]), &t, 8); }
L_51c888:;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_51c8dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9133a4UL) + ((uint64_t)(uint32_t)(uint32_t)x[8] << 2))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  x[8] = x[20] + (16);
  x[0] = x[20];
  x[4] = 0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9133a4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_51c8dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51c90c;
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
L_51c90c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_51c294(0x51c294UL, (void *)&asm_51c294);
