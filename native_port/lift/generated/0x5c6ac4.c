#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN12CSoundDriverC2Ev @ 0x4c6ac4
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

static lift_x01 asm_4c6ac4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4338UL)), 8); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  v[1] = (u128)0xffffffffULL;
  x[8] = x[0];
  x[10] = x[10] + (16);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[0] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[0] + (24))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (116))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (44))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (66))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (76))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (92))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (98))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (128))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (136))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (144))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (152))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (120))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (108))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (140))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8] + (184)), &t, 8); }
  x[8] = x[8] + (184);
  x[10] = x[8] + (392);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910980UL)), 8); v[2] = (u128)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (-24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (-24))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (-8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (48))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (80))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (64))) + 8), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (120))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (128))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (152))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (136))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (136))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (160))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (200))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (208))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (224))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (264))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (248))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (232))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (272))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (280))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (280))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (296))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (336))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (304))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (304))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (344))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (352))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (368))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  x[10] = x[8] + (376);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  x[10] = x[8] + (536);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (408))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (416))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (424))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (424))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (440))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (480))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (448))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (448))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (488))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (496))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (496))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (512))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  x[10] = x[8] + (520);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (576))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (552))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (560))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (568))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (592))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (584))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (600))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (132))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (276))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (348))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (420))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (492))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (564))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (-8))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-24))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-136))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (16))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (120))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc506e0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc506e0UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc506c0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc506c0UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc506a0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc506a0UL)) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910990UL)), 16); v[0] = (u128)t; }
  v[1] = ((u128)0x7f0000007fULL << 64) | 0x7f0000007fULL;
  v[2] = ((u128)0x4000000040ULL << 64) | 0x4000000040ULL;
  x[9] = (uint32_t)(0x8000ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50700UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50700UL)) + 16), &t, 16); }
  v[0] = ((u128)0x800000008000ULL << 64) | 0x800000008000ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50730UL)), &t, 4); }
  x[9] = 0x800000008000ULL;
  { u128 t = (u128)(v[2]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50720UL)), &t, 16); }
  x[11] = (uint32_t)(0x6500ULL);
  x[12] = (uint32_t)(0x7000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (136))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50740UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50740UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50760UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50760UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50780UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50780UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc507a0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc507a0UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc507c0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc507c0UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc507e0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc507e0UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50800UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50800UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50820UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50820UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50840UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50840UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50860UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50860UL)) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50880UL)), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50804UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50840UL)), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0xc50740UL)); memcpy((void *)((x[8] + (584))), &t, 8); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CSoundDriver_CSoundDriver(CSoundDriver *self)
{
  asm_4c6ac4((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_4c6ac4(0x4c6ac4UL, (void *)&asm_4c6ac4);
