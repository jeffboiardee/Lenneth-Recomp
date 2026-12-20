#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN17XpTexClutMgr_ImplC1Ev @ 0x3e6844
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

static lift_x01 asm_3e6844(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (80))), &t, 8); }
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
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1800UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4818ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[9] = (uint32_t)(0xc808ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc0000ULL);
  x[27] = x[0] + x[8];
  x[8] = x[10] + (16);
  x[2] = (uint32_t)(0xa800ULL);
  x[19] = x[0];
  x[25] = x[0] + x[9];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[0] = x[0] + (8);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0xc0000ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[20] = 0ULL;
  x[21] = (uint32_t)(0x300ULL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xb25000UL);
L_3e68b8:;
  x[8] = x[19] + x[20];
  x[9] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  x[9] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[8] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[8] + (24))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (3816))), 8); x[9] = (uint64_t)t; }
  x[0] = x[8] + (60);
  x[2] = (uint32_t)(0x400ULL);
  x[1] = (uint32_t)(0ULL);
  x[9] = x[9] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (3816))), &t, 8); }
  x[9] = x[9] << 10;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[8] + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (40))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (56))), &t, 4); }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  x[20] = x[20] + (1080);
  if (!fz) goto L_3e68b8;
  x[8] = (uint32_t)(0xa808ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xc0000ULL);
  x[0] = x[19] + x[8];
  x[2] = (uint32_t)(0x2000ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[9] = (uint32_t)(0xa828ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc0000ULL);
  x[8] = 0ULL;
  x[9] = x[19] + x[9];
L_3e6928:;
  x[10] = x[9] + x[8];
  x[11] = x[10] + (-32);
  x[12] = x[10] + (-16);
  x[13] = x[10] + (16);
  v[0] = (u128)(uint64_t)(x[10]);
  v[2] = (u128)(uint64_t)(x[11]);
  x[8] = x[8] + (64);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[13] << 64);
  v[2] = (v[2] & (u128)0xffffffffffffffffULL) | ((u128)x[12] << 64);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)((0x2ULL << 12)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = v[0];
  v[3] = v[2];
  { uint64_t t = (uint64_t)(v[2] >> 0); memcpy((void *)((x[11]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(v[3] >> 0); memcpy((void *)((x[11]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(v[2] >> 64); memcpy((void *)((x[11]) + 16), &t, 8); }
  { uint64_t t = (uint64_t)(v[3] >> 64); memcpy((void *)((x[11]) + 24), &t, 8); }
  { uint64_t t = (uint64_t)(v[0] >> 0); memcpy((void *)((x[10]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(v[1] >> 0); memcpy((void *)((x[10]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(v[0] >> 64); memcpy((void *)((x[10]) + 16), &t, 8); }
  { uint64_t t = (uint64_t)(v[1] >> 64); memcpy((void *)((x[10]) + 24), &t, 8); }
  if (!fz) goto L_3e6928;
  x[8] = 0ULL;
  x[9] = x[19] + (40);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[25]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[25]) + 8), &t, 8); }
L_3e6970:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] & 0xfffffffffffffc00ULL;
  x[10] = x[10] | x[8];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x300ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9] + (-32)), &t, 8); }
  x[9] = x[9] + (-32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[9] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[25]), &t, 8); }
  x[9] = x[9] + (1112);
  if (!fz) goto L_3e6970;
  x[9] = (uint32_t)(0xc838ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc0000ULL);
  x[8] = 0ULL;
  v[0] = ((u128)0x0ULL << 64) | 0x10000000100ULL;
  x[9] = x[19] + x[9];
  x[10] = (uint32_t)(0x3ULL);
L_3e69bc:;
  x[11] = x[9] + x[8];
  x[8] = x[8] + (80);
  x[12] = x[11] + (-32);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((x[11] + (-32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((x[11] + (-32))) + 8), &t, 8); }
  x[12] = x[11] + (-16);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)((0x28ULL << 12)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[11]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[11]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (25))), &t, 1); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((x[11] + (-16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((x[11] + (-16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[11] + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[11] + (32))) + 8), &t, 8); }
  if (!fz) goto L_3e69bc;
  x[8] = x[27] + (16);
  x[9] = x[27] + (32);
  x[10] = x[27] + (48);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (16))) + 8), &t, 8); }
  x[8] = x[27] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (32))) + 8), &t, 8); }
  x[9] = x[27] + (80);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (48))) + 8), &t, 8); }
  x[10] = x[27] + (96);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (64))) + 8), &t, 8); }
  x[8] = x[27] + (112);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (80))) + 8), &t, 8); }
  x[9] = x[27] + (128);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (96))) + 8), &t, 8); }
  x[10] = x[27] + (144);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (112))) + 8), &t, 8); }
  x[8] = x[27] + (160);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (128))) + 8), &t, 8); }
  x[9] = x[27] + (176);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (144))) + 8), &t, 8); }
  x[10] = x[27] + (192);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (160))) + 8), &t, 8); }
  x[8] = x[27] + (208);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (176))) + 8), &t, 8); }
  x[9] = x[27] + (224);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (192))) + 8), &t, 8); }
  x[10] = x[27] + (240);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (208))) + 8), &t, 8); }
  x[8] = x[27] + (256);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (224))) + 8), &t, 8); }
  x[9] = x[27] + (272);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (240))) + 8), &t, 8); }
  x[10] = x[27] + (288);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (256))) + 8), &t, 8); }
  x[8] = x[27] + (304);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (272))) + 8), &t, 8); }
  x[9] = x[27] + (320);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (288))) + 8), &t, 8); }
  x[10] = x[27] + (336);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (304))) + 8), &t, 8); }
  x[8] = x[27] + (352);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (320))) + 8), &t, 8); }
  x[9] = x[27] + (368);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (336))) + 8), &t, 8); }
  x[10] = x[27] + (384);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (352))) + 8), &t, 8); }
  x[8] = x[27] + (400);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (368))) + 8), &t, 8); }
  x[9] = x[27] + (416);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (384))) + 8), &t, 8); }
  x[10] = x[27] + (432);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (400))) + 8), &t, 8); }
  x[8] = x[27] + (448);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (416))) + 8), &t, 8); }
  x[9] = x[27] + (464);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (432))) + 8), &t, 8); }
  x[10] = x[27] + (480);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (448))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (448))) + 8), &t, 8); }
  x[8] = x[27] + (496);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (464))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[27] + (464))) + 8), &t, 8); }
  x[9] = x[27] + (512);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (480))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[27] + (480))) + 8), &t, 8); }
  x[10] = x[27] + (528);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (496))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[27] + (496))) + 8), &t, 8); }
  x[8] = x[27] + (544);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (512))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (520))), &t, 8); }
  x[9] = x[27] + (560);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (528))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (536))), &t, 8); }
  x[10] = x[27] + (576);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (544))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (552))), &t, 8); }
  x[8] = x[27] + (592);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (560))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (568))), &t, 8); }
  x[9] = x[27] + (608);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (576))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (584))), &t, 8); }
  x[10] = x[27] + (624);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (592))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (600))), &t, 8); }
  x[8] = x[27] + (640);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (608))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (616))), &t, 8); }
  x[9] = x[27] + (656);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (624))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (632))), &t, 8); }
  x[10] = x[27] + (672);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (640))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (648))), &t, 8); }
  x[8] = x[27] + (688);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (656))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (664))), &t, 8); }
  x[9] = x[27] + (704);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (672))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (680))), &t, 8); }
  x[10] = x[27] + (720);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (688))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (696))), &t, 8); }
  x[8] = x[27] + (736);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (704))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (712))), &t, 8); }
  x[9] = x[27] + (752);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (720))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (728))), &t, 8); }
  x[10] = x[27] + (768);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (736))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (744))), &t, 8); }
  x[8] = x[27] + (784);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (752))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (760))), &t, 8); }
  x[9] = x[27] + (800);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (768))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (776))), &t, 8); }
  x[10] = x[27] + (816);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (784))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (792))), &t, 8); }
  x[8] = x[27] + (832);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (800))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (808))), &t, 8); }
  x[9] = x[27] + (848);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (816))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (824))), &t, 8); }
  x[10] = x[27] + (864);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (832))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (840))), &t, 8); }
  x[8] = x[27] + (880);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (848))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (856))), &t, 8); }
  x[9] = x[27] + (896);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (864))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (872))), &t, 8); }
  x[10] = x[27] + (912);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (880))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (888))), &t, 8); }
  x[8] = x[27] + (928);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (896))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (904))), &t, 8); }
  x[9] = x[27] + (944);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (912))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (920))), &t, 8); }
  x[10] = x[27] + (960);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (928))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (936))), &t, 8); }
  x[8] = x[27] + (976);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (944))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (952))), &t, 8); }
  x[9] = x[27] + (992);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[27]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[27]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (960))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (968))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (976))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (984))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (992))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (1000))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = x[27] + (1008);
  x[22] = x[27] + (1024);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (1008))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (1016))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[27] + (1024))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[27] + (1032))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[0] = x[8] << 2;
  x[1] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9348UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12malloc_alignmm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1024))), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)(0xc818ULL);
  x[9] = (uint32_t)(0xc818ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xc0000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc0000ULL);
  x[8] = 0ULL;
  x[20] = x[19] + x[10];
  x[10] = x[19] + x[9];
  x[11] = (uint32_t)(0x800ULL);
  x[12] = (uint32_t)(0x50ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (1040))), &t, 8); }
L_3e6cc8:;
  x[14] = x[19] + x[8] * x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[13] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[10] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[22]), &t, 8); }
  x[8] = x[8] + (1);
  x[13] = x[14] + x[9];
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (80);
  if (!fz) goto L_3e6cc8;
  x[8] = (uint32_t)(0x4c30ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[19] + x[8];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (28))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  x[0] = (uint32_t)(0x8b31ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4c40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCreateShader
  x[21] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x8b30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4c40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCreateShader
  x[22] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[1] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[3] = 0ULL;
  x[2] = (uint64_t)&LIFT_DATA_AT(0xaf6010UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glShaderSource
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[1] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[3] = 0ULL;
  x[2] = (uint64_t)&LIFT_DATA_AT(0xaf6018UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glShaderSource
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c2e50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCompileShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[2] = sp + (16);
  x[1] = (uint32_t)(0x8b81ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetShaderiv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c2e50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCompileShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[2] = sp + (16);
  x[1] = (uint32_t)(0x8b81ULL);
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetShaderiv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d3780UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCreateProgram
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1056))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d3460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glAttachShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d3460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glAttachShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c6d10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glDeleteShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c6d10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glDeleteShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7290UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glLinkProgram
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (12);
  x[1] = (uint32_t)(0x8b82ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bef10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetProgramiv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a1fUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetAttribLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1060))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a28UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetAttribLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1064))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a31UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetAttribLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1068))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a39UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetUniformLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1084))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x8b31ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4c40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCreateShader
  x[21] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x8b30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4c40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCreateShader
  x[22] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[1] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[3] = 0ULL;
  x[2] = (uint64_t)&LIFT_DATA_AT(0xaf6020UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glShaderSource
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[1] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[3] = 0ULL;
  x[2] = (uint64_t)&LIFT_DATA_AT(0xaf6028UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glShaderSource
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c2e50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCompileShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[2] = sp + (16);
  x[1] = (uint32_t)(0x8b81ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetShaderiv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c2e50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCompileShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[2] = sp + (16);
  x[1] = (uint32_t)(0x8b81ULL);
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetShaderiv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3e6f5c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (12))), &t, 4); }
  x[2] = sp + (12);
  x[1] = (uint32_t)(0x8b84ULL);
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetShaderiv
  { int32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[24] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = x[24] + (1);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[23] = x[0];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  x[2] = sp + (8);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[3] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b95c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetShaderInfoLog
  x[0] = x[23];
  free((void *)x[0]);
L_3e6f5c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d3780UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glCreateProgram
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1052))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d3460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glAttachShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d3460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glAttachShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c6d10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glDeleteShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c6d10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glDeleteShader
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d7290UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glLinkProgram
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[2] = sp + (12);
  x[1] = (uint32_t)(0x8b82ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bef10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetProgramiv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a1fUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetAttribLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1060))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a28UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetAttribLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1064))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9a31UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetAttribLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1068))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9bb9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetUniformLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1076))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e9bc7UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetUniformLocation
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1080))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = (uint32_t)(0x4c68ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  v[0] = (u128)0x0ULL;
  x[0] = x[19] + x[8];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[27] + (1096))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x760094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1Ev
  x[8] = (uint32_t)(0x4c7cULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[9] = (uint32_t)(0x4c74ULL);
  x[10] = (uint32_t)(0x4c6cULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xf0000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf0000ULL);
  x[0] = x[19] + x[8];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (x[9] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (x[10] << 0))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x760094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1Ev
  x[8] = (uint32_t)(0x4c90ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[9] = (uint32_t)(0x4c88ULL);
  x[10] = (uint32_t)(0x4c80ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xf0000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf0000ULL);
  x[0] = x[19] + x[8];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (x[9] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (x[10] << 0))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x760094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1Ev
  x[8] = (uint32_t)(0x4ca4ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[9] = (uint32_t)(0x4c9cULL);
  x[10] = (uint32_t)(0x4c94ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xf0000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf0000ULL);
  x[0] = x[19] + x[8];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (x[9] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (x[10] << 0))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x760094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1Ev
  v[0] = (u128)0x0ULL;
  x[21] = x[27] + (1092);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[27] + (1168))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (1092))), &t, 4); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bc1f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGenBuffers
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8892ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b5980UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindBuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = (uint32_t)(0x4c60ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[2] = x[19] + x[8];
  x[0] = (uint32_t)(0x8892ULL);
  x[1] = (uint32_t)(0x50ULL);
  x[3] = (uint32_t)(0x88e0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ca750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBufferData
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x8892ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b5980UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindBuffer
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = (uint32_t)(0x4cb0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[19] + x[8];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (22))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam15createClutTableEv
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x1ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (20))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (48))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (16);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e71b0;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[27] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_3e71b0:;
  abort();
  goto L_3e72d0;
L_3e72d0:;
  x[21] = x[0];
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e73e4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e73e4
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25]) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25]) + 8), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0xc7f8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xc0000ULL);
  x[8] = x[19] + x[8];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  x[9] = 0xffffffffffffe000ULL;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[25]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[25]) + 8), &t, 8); }
L_3e72fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8]) + 8), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[8]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[8]) + 8), &t, 8); }
  x[8] = x[8] + (-16);
  if (!fz) goto L_3e72fc;
  x[8] = (uint32_t)(0xa800ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xc0000ULL);
L_3e7320:;
  x[9] = x[19] + x[8];
  x[10] = x[9] + (-1056);
  x[11] = x[9] + (-1048);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x438ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[12] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[13]), &t, 8); }
  x[12] = x[9] + (-1072);
  x[9] = x[9] + (-1064);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  if (!fz) goto L_3e7320;
  x[0] = x[21];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall XpTexClutMgr_Impl_XpTexClutMgr_Impl(XpTexClutMgr_Impl *self)
{
  asm_3e6844((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3e6844(0x3e6844UL, (void *)&asm_3e6844);
