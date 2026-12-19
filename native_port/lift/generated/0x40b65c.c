#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN2ss11EffectCache4initEPKNS_11ProjectDataERKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEPNS_9CellCacheE @ 0x30b65c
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

static lift_x01 asm_30b65c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 8), &t, 8); }
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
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
  sp = sp + (-672);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((sp + (88))), &t, 8); }
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-160))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_30c5d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9430UL)), 8); v[0] = (u128)t; }
  x[28] = x[1];
  x[10] = x[10] + (48);
  { int32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3058UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13a0UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f38UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fe8UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac26c0UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff58UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5130UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2d98UL)), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5cc0UL)), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d60UL)), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c20UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac41e0UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4008UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1810UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0e00UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (272))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9428UL)), 8); v[0] = (u128)t; }
  x[9] = sp + (464);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (264))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9420UL)), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9418UL)), 8); v[14] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9410UL)), 8); v[15] = (u128)t; }
  x[20] = x[9] + (8);
  x[10] = sp + (408);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2448UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10a0UL)), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d48UL)), 8); x[7] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (400))), &t, 8); }
  x[20] = x[9] + (40);
  x[11] = sp + (440);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (104))), &t, 8); }
  x[20] = x[9] + (56);
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (288))), &t, 8); }
  x[20] = x[9] + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93f0UL)), 8); v[12] = (u128)t; }
  x[0] = x[9] + (104);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (72))), &t, 8); }
  x[10] = x[11] | 0x1ULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[9] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  x[9] = x[13] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (256))), &t, 8); }
  x[9] = x[14] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (248))), &t, 8); }
  x[9] = x[15] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (240))), &t, 8); }
  x[9] = x[16] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (232))), &t, 8); }
  x[9] = x[17] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (224))), &t, 8); }
  x[9] = x[1] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (216))), &t, 8); }
  x[9] = x[3] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (208))), &t, 8); }
  x[9] = x[4] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (200))), &t, 8); }
  x[9] = x[6] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (192))), &t, 8); }
  x[9] = x[19] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  x[9] = x[21] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  x[9] = x[23] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (168))), &t, 8); }
  x[9] = x[25] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  x[9] = x[27] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (152))), &t, 8); }
  x[9] = x[2] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (144))), &t, 8); }
  x[9] = x[5] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (136))), &t, 8); }
  x[9] = x[7] + (16);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (304))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (280))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (128))), &t, 8); }
  x[20] = x[28] + x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1fc8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9408UL)), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9400UL)), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93f8UL)), 8); v[11] = (u128)t; }
  v[10] = (u128)0xff000000ffULL;
  x[19] = 0ULL;
  x[21] = (uint32_t)(0x14ULL);
  x[8] = x[8] + (16);
  x[30] = 0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (376))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (56))), &t, 8); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30b8c4;
L_30b8b4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_30c5d0;
L_30b8c4:;
  x[0] = (uint32_t)(0x70ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (64))), &t, 8); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (24))), &t, 16); }
  x[20] = x[20] + x[19] * x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8] + (8)), &t, 16); }
  x[8] = x[8] + (8);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (88))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[19] = x[0];
  x[0] = sp + (440);
  x[1] = x[28] + x[8];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[20] + (14)), 2); x[8] = (uint32_t)(int32_t)t; }
  x[20] = x[20] + (14);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (296))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (120))), &t, 8); }
  if ((fn != fv)) goto L_30c420;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  x[20] = 0ULL;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[21] = x[28] + x[8];
  x[8] = x[19] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (112))), &t, 8); }
  goto L_30b96c;
L_30b948:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (472))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_30b958;
L_30b950:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (480))), &t, 8); }
  lift_delete((void *)x[0]);
L_30b958:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_30c420;
L_30b96c:;
  x[0] = (uint32_t)(0xf0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30c7ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss12SsEffectNodeC2Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (432))), &t, 8); }
  x[19] = x[21] + (x[20] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[22] + (40))), &t, 8); }
  x[9] = (uint32_t)(0x1ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (52))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (464))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8]) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73232cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (304))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (560))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (64))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (640))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (496))), &t, 4); }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_30bb18;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  x[19] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (48))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (48))) + 8), 8); x[10] = (uint64_t)t; }
  x[9] = x[10] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_30ba5c;
  x[0] = (uint32_t)(0x6ULL);
  x[5] = (uint32_t)(0xb0ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c9555UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8c9566UL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x8c957dUL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8c95aaUL);
  x[0] = (uint64_t)(0 /* logcat output dropped */);  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (48))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (48))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
L_30ba5c:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_30c614;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 3))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_30bb18;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (304))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (504))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (508))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[9] = (uint64_t)t; }
  x[8] = x[19] + (32);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (512))), &t, 8); }
  if (fz) goto L_30babc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 8), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = x[9] >> 1;
  x[1] = (!fz) ? (uint64_t)x[10] : (uint64_t)(x[8] + 1);
  x[2] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (304))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_30babc:;
  x[1] = x[19] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732370UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectaSERKS0_
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (496))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (560))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[1] = x[28] + x[8];
  x[0] = sp + (408);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = x[8] >> 1;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  x[1] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (408))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_30bb18;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (424))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_30bb18:;
  x[27] = x[21] + (x[20] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (312))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (640))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27] + (10)), 2); x[8] = (uint32_t)(int32_t)t; }
  x[27] = x[27] + (10);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_30c374;
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[21] = 0ULL;
  x[24] = x[28] + x[8];
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  goto L_30bb64;
L_30bb48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (392))), 8); x[24] = (uint64_t)t; }
L_30bb4c:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (480))), &t, 8); }
L_30bb54:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_30c374;
L_30bb64:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[21] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[28] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (4);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_30bb54;
  x[10] = 0x30bb8cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  switch (x[10]) { case 0x30bb8cULL: goto L_30bb8c; case 0x30bcd8ULL: goto L_30bcd8; case 0x30bd10ULL: goto L_30bd10; case 0x30bd74ULL: goto L_30bd74; case 0x30bdc4ULL: goto L_30bdc4; case 0x30be48ULL: goto L_30be48; case 0x30bf00ULL: goto L_30bf00; case 0x30bf80ULL: goto L_30bf80; case 0x30bfc4ULL: goto L_30bfc4; case 0x30c008ULL: goto L_30c008; case 0x30c05cULL: goto L_30c05c; case 0x30c0acULL: goto L_30c0ac; case 0x30c0f0ULL: goto L_30c0f0; case 0x30c160ULL: goto L_30c160; case 0x30c214ULL: goto L_30c214; case 0x30c268ULL: goto L_30c268; case 0x30c2e8ULL: goto L_30c2e8; default: abort(); }  // jump table
L_30bb8c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[19] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (372))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (34))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 2); x[26] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (348))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (38))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 2); x[28] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (42))), 2); x[25] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (368))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (344))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (360))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (340))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (364))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (336))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (356))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (332))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (352))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (328))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (324))), &t, 4); }
  x[0] = (uint32_t)(0x40ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (324))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (352))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (356))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (364))), 4); x[12] = (uint64_t)t; }
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (328))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (360))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (368))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (372))), 4); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (332))), 4); x[8] = (uint64_t)t; }
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | (((uint32_t)x[25] << 16) & 0xffff0000ULL));
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xffff0000ULL) | (((uint32_t)x[20] << 16) & 0xffff0000ULL));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (336))), 4); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffff0000ULL) | (((uint32_t)x[19] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[0] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (340))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (344))), 4); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (348))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30c1f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (376))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (376))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (392))), 8); x[24] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30bb54;
L_30bcd8:;
  x[0] = (uint32_t)(0x10ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x11ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (8))), &t, 4); }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30bd10:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[25] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | (((uint32_t)x[25] << 16) & 0xffff0000ULL));
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[24] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  if (!fc) goto L_30bb48;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (392))), 8); x[24] = (uint64_t)t; }
  goto L_30bb54;
L_30bd74:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[22] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30bdc4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[26] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)(0x28ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (272))), 8); v[0] = (u128)t; }
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[27] << 16) & 0xffff0000ULL));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | (((uint32_t)x[26] << 16) & 0xffff0000ULL));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[25] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[24] << 16) & 0xffff0000ULL));
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  if (!fc) goto L_30c158;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[24] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30bb54;
L_30be48:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[22] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (372))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[26] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (368))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[28] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (364))), &t, 4); }
  x[0] = (uint32_t)(0x30ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (364))), 4); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | (((uint32_t)x[28] << 16) & 0xffff0000ULL));
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | (((uint32_t)x[27] << 16) & 0xffff0000ULL));
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[26] << 16) & 0xffff0000ULL));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (368))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (372))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[0] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (32))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30c1f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (376))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (376))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (392))), 8); x[24] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30bb54;
L_30bf00:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[19] << 32);
  v[2] = (u128)0xff000000ff00ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  v[1] = (u128)(uint64_t)((uint32_t)x[22]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  v[2] = (v[0] & v[2]) & (u128)0xffffffffffffffffULL;
  v[0] = (v[0] & v[10]) & (u128)0xffffffffffffffffULL;
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[20] << 32);
  v[0] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  v[3] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  v[1] = (v[1] & v[10]) & (u128)0xffffffffffffffffULL;
  v[4] = (u128)0xff000000ff000000ULL;
  v[0] = (v[0] | v[2]) & (u128)0xffffffffffffffffULL;
  v[3] = (v[3] & v[4]) & (u128)0xffffffffffffffffULL;
  v[0] = (v[0] | v[1]) & (u128)0xffffffffffffffffULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = (v[0] | v[3]) & (u128)0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(((x[0] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30bf80:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[20] << 16) & 0xffff0000ULL));
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30bfc4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[20] << 16) & 0xffff0000ULL));
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c008:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[22] << 16) & 0xffff0000ULL));
  x[10] = (uint32_t)(0x4ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c05c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[22] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c0ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[20] << 16) & 0xffff0000ULL));
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c0f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[26] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)(0x28ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); v[0] = (u128)t; }
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[27] << 16) & 0xffff0000ULL));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | (((uint32_t)x[26] << 16) & 0xffff0000ULL));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[25] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[24] << 16) & 0xffff0000ULL));
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  if (fc) goto L_30c338;
L_30c158:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  goto L_30c200;
L_30c160:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[22] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (372))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[26] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (368))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[28] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (364))), &t, 4); }
  x[0] = (uint32_t)(0x30ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (364))), 4); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | (((uint32_t)x[28] << 16) & 0xffff0000ULL));
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | (((uint32_t)x[27] << 16) & 0xffff0000ULL));
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[26] << 16) & 0xffff0000ULL));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (368))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (372))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[0] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (32))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_30c354;
L_30c1f8:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (376))), 8); x[28] = (uint64_t)t; }
L_30c200:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (480))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[24] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30bb54;
L_30c214:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[22] << 16) & 0xffff0000ULL));
  x[10] = (uint32_t)(0x7ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c268:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[19] << 32);
  v[2] = (u128)0xff000000ff00ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  v[1] = (u128)(uint64_t)((uint32_t)x[22]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  v[2] = (v[0] & v[2]) & (u128)0xffffffffffffffffULL;
  v[0] = (v[0] & v[10]) & (u128)0xffffffffffffffffULL;
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[20] << 32);
  v[0] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  v[3] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  v[1] = (v[1] & v[10]) & (u128)0xffffffffffffffffULL;
  v[4] = (u128)0xff000000ff000000ULL;
  v[0] = (v[0] | v[2]) & (u128)0xffffffffffffffffULL;
  v[3] = (v[3] & v[4]) & (u128)0xffffffffffffffffULL;
  v[0] = (v[0] | v[1]) & (u128)0xffffffffffffffffULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = (v[0] | v[3]) & (u128)0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(((x[0] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c2e8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | (((uint32_t)x[23] << 16) & 0xffff0000ULL));
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | (((uint32_t)x[22] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (408))), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_30bb4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_30bb54;
L_30c338:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[24] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30bb54;
L_30c354:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (400))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (408);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cd04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss19SsEffectElementBaseENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (376))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (376))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (392))), 8); x[24] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c9440UL);
  goto L_30bb54;
L_30c374:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (432))), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (56);
  x[1] = sp + (464);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30c8a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss16SsEffectBehavioraSERKS0_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (296))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30c3a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (432))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_30c3b0;
L_30c3a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (432);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30cf9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss12SsEffectNodeENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
L_30c3b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (616))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1fc8UL)), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (464))), &t, 8); }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_30c3d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (632))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_30c3d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (592))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_30c3e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (608))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_30c3e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (568))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (312))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_30c3fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (536))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_30c40c;
  goto L_30b948;
L_30c3fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (584))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (536))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_30b948;
L_30c40c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (552))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (472))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_30b950;
  goto L_30b958;
L_30c420:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  if (fz) goto L_30c490;
  x[10] = (uint64_t)((int64_t)x[10] >> 3);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  if (!fc) goto L_30c490;
  x[19] = (uint32_t)(0x1ULL);
  goto L_30c46c;
L_30c44c:;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[20] + (16))), &t, 8); }
L_30c450:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (296))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[21] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (16))) + 8), 8); x[9] = (uint64_t)t; }
L_30c45c:;
  x[19] = x[19] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_30c490;
L_30c46c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 3))), 8); x[21] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (44))), 4); x[10] = (uint64_t)(int64_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_30c45c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 3))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_30c44c;
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30d094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss10SimpleTree13addSiblingEndEPS0_
  goto L_30c450;
L_30c490:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[19] = (uint64_t)t; }
  x[21] = (uint32_t)(0x14ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (296))), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (440))), 1); x[10] = (uint64_t)t; }
  x[8] = x[20] + x[19] * x[21];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[12] = (uint64_t)t; }
  x[0] = x[22] + (80);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (40))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (44))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 8), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = x[10] >> 1;
  x[1] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (48))), &t, 4); }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
  x[8] = x[20] + x[19] * x[21];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (440))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (472))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (472))) + 8), &t, 8); }
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[22] + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (464))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_30c528;
  x[8] = sp + (185);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (255))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (456))), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (464))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (480))), &t, 8); }
  goto L_30c594;
L_30c528:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (448))), 8); x[28] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_30c61c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (456))), 8); x[19] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_30c554;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] << 1);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (464))), &t, 1); }
  if (x[28] != 0) goto L_30c574;
  goto L_30c584;
L_30c554:;
  x[8] = x[28] + (16);
  x[22] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[22];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[22] | 0x1ULL;
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (464))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (464))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (480))), &t, 8); }
L_30c574:;
  x[0] = x[21];
  x[1] = x[19];
  x[2] = x[28];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_30c584:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (x[28] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (376))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[19] = (uint64_t)t; }
  x[21] = (uint32_t)(0x14ULL);
L_30c594:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (296))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (488))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (464);
  x[2] = sp + (464);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30d0d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPN2ss13SsEffectModelEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE25__emplace_unique_key_argsIS7_JNS_4pairIKS7_SA_EEEEENSJ_INS_15__tree_iteratorISB_PNS_11__tree_nodeISB_PvEElEEbEERKT_DpOT0_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (464))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_30c5bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (480))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_30c5bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (440))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_30b8b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (456))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_30b8b4;
L_30c5d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_30c624;
  sp = sp + (672);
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[14] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_30c614:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_30c61c:;
  x[0] = sp + (464);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_30c624:;
  abort();
  goto L_30c6d8;
L_30c6d8:;
  x[19] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (440))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_30c7bc;
  goto L_30c7c4;
L_30c7bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (456))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_30c7c4:;
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall ss_EffectCache_init(EffectCache *self,ProjectData *param_1,void *param_2,CellCache *param_3)
{
  asm_30b65c((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)(uintptr_t)param_3, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_30b65c(0x30b65cUL, (void *)&asm_30b65c);
