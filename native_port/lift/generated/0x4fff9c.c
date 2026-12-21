#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z10InitRandomj @ 0x3fff9c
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

static lift_x01 asm_3fff9c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5678UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x129fULL);
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x15ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x29e40000ULL);
  x[12] = (uint32_t)(0x37ULL);
  x[13] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (220))), &t, 4); }
L_3fffc0:;
  x[14] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
  x[16] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[16] = x[16] >> 32;
  x[17] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[16] + ((uint32_t)x[17] >> 1));
  x[16] = (uint32_t)((uint32_t)x[16] >> 5);
  x[15] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[16] * (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x37ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 2))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[15]);
  if (!fz) goto L_3fffc0;
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 16), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (20))), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 16), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (36))), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (52))), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (4))), 16); v[1] = (u128)t; }
  v[2] = lift_vi(1, v[3], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (192))) + 0), 16); v[16] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (192))) + 16), 16); v[3] = (u128)t; }
  v[4] = lift_vi(1, v[5], v[4], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (84))), 16); v[5] = (u128)t; }
  v[6] = lift_vi(1, v[7], v[6], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (100))), 16); v[7] = (u128)t; }
  v[0] = lift_vi(1, v[1], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (68))), 16); v[1] = (u128)t; }
  v[3] = lift_vi(1, v[5], v[3], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (116))), 16); v[5] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (4))), &t, 16); }
  v[0] = lift_vi(1, v[7], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (196))), 16); v[7] = (u128)t; }
  v[1] = lift_vi(1, v[1], v[16], 32, 4);
  { u128 t = (u128)(v[4]); memcpy((void *)((x[8] + (36))), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)((x[8] + (52))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (20))), &t, 16); }
  v[2] = lift_vi(1, v[5], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (132))), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (148))), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (68))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[8] + (84))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (100))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (116))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (36))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (52))), 16); v[5] = (u128)t; }
  v[0] = lift_vi(1, v[7], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (164))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (180))), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (68))), 16); v[7] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (196))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (84))), 16); v[0] = (u128)t; }
  v[2] = lift_vi(1, v[4], v[2], 32, 4);
  v[5] = lift_vi(1, v[6], v[5], 32, 4);
  v[1] = lift_vi(1, v[1], v[7], 32, 4);
  v[0] = lift_vi(1, v[3], v[0], 32, 4);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (132))), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (4))), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (20))), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (164))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (180))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 16), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (212))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (212))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (220))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (116))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (116))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (124))), 4); x[14] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (36))), 16); v[7] = (u128)t; }
  v[1] = lift_vi(1, v[4], v[1], 32, 4);
  v[0] = lift_vi(1, v[6], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 16), 16); v[6] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[14]);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (68))), 16); v[2] = (u128)t; }
  v[4] = lift_vi(1, v[7], v[4], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (192))), 16); v[7] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (212))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (212))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (220))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (52))), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (84))), 16); v[5] = (u128)t; }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[8] + (36))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (208))), 16); v[4] = (u128)t; }
  v[2] = lift_vi(1, v[2], v[7], 32, 4);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (4))), &t, 16); }
  v[3] = lift_vi(1, v[3], v[6], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (100))), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (68))), &t, 16); }
  v[2] = lift_vi(1, v[5], v[4], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (4))), 16); v[4] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (20))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (132))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[8] + (52))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (36))), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (116))), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (148))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (84))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (20))), 16); v[2] = (u128)t; }
  v[4] = lift_vi(1, v[6], v[4], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (52))), 16); v[6] = (u128)t; }
  v[0] = lift_vi(1, v[0], v[5], 32, 4);
  v[2] = lift_vi(1, v[7], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (164))), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (180))), 16); v[5] = (u128)t; }
  v[3] = lift_vi(1, v[3], v[6], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (68))), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (132))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (84))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (116))), &t, 16); }
  v[6] = lift_vi(1, v[7], v[6], 32, 4);
  { u128 t = (u128)(v[3]); memcpy((void *)((x[8] + (148))), &t, 16); }
  v[0] = lift_vi(1, v[5], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (4))), 16); v[7] = (u128)t; }
  { u128 t = (u128)(v[6]); memcpy((void *)((x[8] + (164))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (180))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 16), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[8] + (100))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (20))), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (196))), 16); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (212))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (212))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (220))), 4); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (100))), 16); v[5] = (u128)t; }
  v[0] = lift_vi(1, v[7], v[0], 32, 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (116))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (116))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (124))), 4); x[14] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (36))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (52))), 16); v[3] = (u128)t; }
  v[4] = lift_vi(1, v[4], v[6], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (160))), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (4))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (176))), 16); v[0] = (u128)t; }
  v[1] = lift_vi(1, v[1], v[5], 32, 4);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[14]);
  v[2] = lift_vi(1, v[2], v[6], 32, 4);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (196))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (212))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (212))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (220))), &t, 4); }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[8] + (20))), &t, 16); }
  v[0] = lift_vi(1, v[3], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (68))), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (84))), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (116))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (52))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (192))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (192))) + 16), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (20))), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (100))), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (4))), 16); v[3] = (u128)t; }
  v[0] = lift_vi(1, v[5], v[0], 32, 4);
  v[2] = lift_vi(1, v[7], v[2], 32, 4);
  v[1] = lift_vi(1, v[1], v[4], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (132))), 16); v[4] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (116))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (36))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (68))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (148))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (84))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (52))), 16); v[2] = (u128)t; }
  v[3] = lift_vi(1, v[6], v[3], 32, 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (116))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (116))) + 4), 4); x[13] = (uint64_t)t; }
  v[1] = lift_vi(1, v[4], v[1], 32, 4);
  v[0] = lift_vi(1, v[0], v[2], 32, 4);
  { u128 t = (u128)(v[3]); memcpy((void *)((x[8] + (100))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (164))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (132))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (180))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (68))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (84))), 16); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (124))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (212))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (212))) + 4), &t, 4); }
  v[2] = lift_vi(1, v[3], v[2], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (196))), 16); v[3] = (u128)t; }
  v[0] = lift_vi(1, v[1], v[0], 32, 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (100))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e68UL)), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[14]);
  x[10] = (uint32_t)(0x37ULL);
  v[1] = lift_vi(1, v[3], v[1], 32, 4);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (220))), &t, 4); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (164))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (180))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (196))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
extern "C" void InitRandom(uint param_1)
{
  asm_3fff9c((uint64_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3fff9c(0x3fff9cUL, (void *)&asm_3fff9c);
