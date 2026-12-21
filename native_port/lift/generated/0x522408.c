#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp13SetupCardSaveEiP10ACTIONDATAP12CARDINFODATAi @ 0x422408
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

static lift_x01 asm_422408(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (16))), &t, 8); }
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x8000ULL);
  x[23] = (uint32_t)((uint32_t)x[3]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[20] = x[0];
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x2364ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902903UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902903UL)) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0698UL)), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5243ULL);
  x[22] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (4))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902923UL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902923UL)) + 16), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[1] + (20))), &t, 16); }
  x[8] = (uint32_t)(0x4353ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2130000ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[1] + (36))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x30440000ULL);
  x[21] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x700ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[19] = (uint64_t)t; }
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[1]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[1] + (82))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (86))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (52))), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[1] + (80))), &t, 2); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[25] = x[20] + (4);
  x[1] = (uint32_t)(0x7ffcULL);
  x[0] = x[25];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[8] = x[0] << 32;
  x[11] = 0x100000000ULL;
  x[11] = x[8] + x[11];
  x[9] = (uint32_t)(0x82ULL);
  x[10] = (uint32_t)((uint32_t)x[24] + (80));
  x[11] = (uint64_t)((int64_t)x[11] >> 32);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (x[11] << 0))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902943UL)), 16); v[0] = (u128)t; }
  x[12] = 0x200000000ULL;
  x[11] = 0xc00000000ULL;
  x[12] = x[8] + x[12];
  x[11] = x[8] + x[11];
  x[12] = (uint64_t)((int64_t)x[12] >> 32);
  x[11] = (uint64_t)((int64_t)x[11] >> 32);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25] + (x[12] << 0))), &t, 16); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (x[11] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcccdULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[12] = 0xd00000000ULL;
  x[11] = x[11] * x[10];
  x[12] = x[8] + x[12];
  x[11] = x[11] >> 35;
  x[12] = (uint64_t)((int64_t)x[12] >> 32);
  x[11] = (uint32_t)((uint32_t)x[11] + (79));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (x[12] << 0))), &t, 1); }
  x[11] = 0xe00000000ULL;
  x[11] = x[8] + x[11];
  x[11] = (uint64_t)((int64_t)x[11] >> 32);
  x[12] = 0xf00000000ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (x[11] << 0))), &t, 1); }
  x[11] = x[8] + x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[12] = (uint64_t)t; }
  x[9] = 0x1000000000ULL;
  x[8] = x[8] + x[9];
  x[9] = (uint64_t)((int64_t)x[11] >> 32);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[12] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[10] = x[10] >> 35;
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10] * (uint32_t)x[21]);
  x[8] = (uint64_t)((int64_t)x[8] >> 32);
  x[10] = (uint32_t)((uint32_t)x[10] + (79));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[8] << 0))), &t, 1); }
  if ((uint32_t)x[23] != 0) goto L_4225ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e78UL)), 8); x[8] = (uint64_t)t; }
  x[1] = x[20] + (512);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 3))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
L_4225ac:;
  x[8] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1800))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dffb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29Lib_SceneManasger_GetGameTimev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (1796))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4912))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1802))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)(0x121eULL);
  x[21] = x[26] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1806))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 1); x[8] = (uint64_t)t; }
  x[9] = x[20] + (1814);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1807))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (105))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1808))), &t, 1); }
  x[8] = (uint32_t)(0x1229ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1809))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1515))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1810))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (107))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1811))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (368))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  if ((uint32_t)x[23] == 0) goto L_42264c;
  x[8] = (uint32_t)(0x3e9ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1284))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1804))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1476))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x19ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1476))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (155))), &t, 1); }
  goto L_422654;
L_42264c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1804))), &t, 2); }
L_422654:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (15))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (1813))), &t, 1); }
  x[9] = x[20] + (1818);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1812))), &t, 1); }
  x[8] = (uint32_t)(0x122eULL);
  x[8] = x[26] + x[8];
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[9]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (96))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (96))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (64))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[9] + (64))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[8] + (128))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[9] + (128))) + 16), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x171ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4226bc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3e9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_422f18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (155))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_422f24;
L_4226bc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1813))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1476))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 8) & 1) == 0) goto L_4226d8;
L_4226cc:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1813))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1476))), 2); x[9] = (uint64_t)t; }
L_4226d8:;
  if ((((uint32_t)x[9] >> 13) & 1) == 0) goto L_4226e4;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1813))), &t, 1); }
L_4226e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  x[24] = x[22] + (2214);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[25] = (uint64_t)t; }
  if (x[25] == 0) goto L_422784;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (29))), 1); x[8] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (203))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (196))), 1); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[27] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  if (x[25] == 0) goto L_42276c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1284))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1007));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x68ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_42276c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (29))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_42276c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (203))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (196))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffbfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (29))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] & 0x3fULL);
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (203))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (196))), &t, 1); }
L_42276c:;
  x[8] = x[26] + (388);
  if ((uint32_t)x[23] == 0) goto L_4227a4;
L_422774:;
  x[9] = (uint32_t)(0x15dULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 4); }
  x[9] = (uint32_t)(0x336ULL);
  goto L_4227b8;
L_422784:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)(0x1ULL);
  x[27] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = x[26] + (388);
  if ((uint32_t)x[23] != 0) goto L_422774;
L_4227a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (344))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (348))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
L_4227b8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (360))), 4); x[9] = (uint64_t)t; }
  x[10] = x[26] + (372);
  x[0] = x[22] + (378);
  x[1] = x[26] + (1522);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4c8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (32))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (328))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1290))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (330))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1292))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (334))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1294))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (336))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1296))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (338))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1298))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (340))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1300))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (342))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1514))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (2895))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1479))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (2896))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1462))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (376))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[0] = (u128)t; }
  x[10] = x[26] + (1488);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (16))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = x[26] + (412);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (64))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  x[9] = x[22] + (2222);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (48))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (1480))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (1484))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (9))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[26] + (1488))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (9))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1516))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0x7fULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0xffffff80ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1516))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2897))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1513))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2898))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1517))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2899))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1518))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2900))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1519))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2901))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1520))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2902))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2903))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2904))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2905))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[22] + (1602);
  x[1] = x[26] + (2746);
  x[2] = (uint32_t)(0x264ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[26] + (1302);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[8] = x[22] + (344);
  x[0] = x[22] + (2247);
  x[1] = x[19] + (108);
  x[2] = (uint32_t)(0x180ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[22] + (2631);
  x[1] = x[25] + (1);
  x[2] = (uint32_t)(0x108ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[22] + (2911);
  x[1] = x[26] + (3358);
  x[2] = (uint32_t)(0x500ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[12] = (uint64_t)t; }
  x[11] = x[24] + (1977);
  x[13] = (uint32_t)(0x12eeULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 4); }
  x[15] = x[26] + x[13];
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[15]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[15]) + 16), 16); v[3] = (u128)t; }
  x[14] = (uint32_t)(0x1063ULL);
  x[14] = x[22] + x[14];
  x[16] = x[26] + (1020);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[14]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[14]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[16]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[16]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (32))) + 16), 16); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[17] = x[22] + (72);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (72))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[22] + (88))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[22] + (104))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[22] + (120))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (64))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (96))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (96))) + 16), 16); v[2] = (u128)t; }
  x[8] = 0ULL;
  x[10] = (uint32_t)(0x10e7ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (136))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[22] + (184))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[22] + (168))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[22] + (152))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (128))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (160))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (160))) + 16), 16); v[2] = (u128)t; }
  x[11] = (uint32_t)(0x1116ULL);
  x[12] = (uint32_t)(0x1145ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22] + (200))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[22] + (248))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[22] + (232))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[22] + (216))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (224))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (192))) + 16), 16); v[3] = (u128)t; }
  x[13] = (uint32_t)(0x1149ULL);
  x[14] = (uint32_t)(0x1160ULL);
  x[15] = (uint32_t)(0x114fULL);
  x[16] = (uint32_t)(0x10a4ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[17] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[17] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[17] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[17] + (192))) + 16), &t, 16); }
  x[17] = (uint32_t)(0x19ULL);
L_422a00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[0] = (uint64_t)t; }
  x[1] = x[22] + x[16];
  x[10] = x[10] + (192);
  x[12] = x[12] + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (172))), 4); x[0] = (uint64_t)t; }
  x[13] = x[13] + (192);
  x[15] = x[15] + (192);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 4); x[0] = (uint64_t)t; }
  x[16] = x[16] + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (204))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[2] = (uint64_t)t; }
  x[0] = x[22] + x[8];
  x[8] = x[8] + (192);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4276))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4278))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4280))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4282))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4284))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4286))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4288))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (26))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4290))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4292))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (30))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4294))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4296))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (34))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4298))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (36))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4300))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (38))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4302))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (208))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4304))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (210))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4306))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (212))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4310))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[3] = (uint64_t)t; }
  x[2] = x[22] + x[14];
  x[14] = x[14] + (192);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-136))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (160))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-135))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (161))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-134))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (162))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-133))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (163))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-132))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (164))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-131))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (165))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-130))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (166))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-129))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (167))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-128))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (168))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-127))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (169))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-126))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (156))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (49))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-125))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (50))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (51))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-124))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (52))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (53))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-123))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (54))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (55))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-122))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (87))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (72))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (56))), 16); v[2] = (u128)t; }
  x[3] = x[22] + x[11];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (-16))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[3] + (-31))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[3] + (-47))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (134))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (119))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (103))), 16); v[2] = (u128)t; }
  x[11] = x[11] + (192);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (31))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[3]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[3]) + 16), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (150))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[1] + (161))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (159))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (157))), 2); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (53))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[3] + (51))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (155))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (-20))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (214))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (4308))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (216))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (-19))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (217))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (-18))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (218))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[2]), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (219))), 16); v[0] = (u128)t; }
  x[9] = x[9] + (236);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (57))), &t, 16); }
  if (!fz) goto L_422a00;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[12] = (uint64_t)t; }
  x[19] = x[20] + (2012);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[21] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (29))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (196))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] & 0xffffffbfULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x40ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (203))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (29))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffffbfULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x40ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[9] & 0x7fULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] & 0xfeULL);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (203))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (196))), &t, 1); }
  x[8] = (uint32_t)(0x2364ULL);
  x[9] = x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_422c98;
L_422c7c:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[21]), &t, 1); }
  x[21] = x[21] + (1);
  x[9] = x[9] + (1);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_422ce4;
L_422c90:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_422c7c;
L_422c98:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[21]), &t, 1); }
  if ((uint32_t)x[11] != 0) goto L_422cd4;
  x[11] = 0ULL;
L_422ca8:;
  x[10] = x[11] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xfeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  if ((fc && !fz)) goto L_422cd0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_422cd0;
  x[11] = x[9] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[12] = (uint64_t)t; }
  x[11] = x[10];
  if ((uint32_t)x[12] == 0) goto L_422ca8;
L_422cd0:;
  x[9] = x[9] + x[10];
L_422cd4:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (1))), &t, 1); }
  x[21] = x[21] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_422c90;
L_422ce4:;
  x[0] = x[22];
  free((void *)x[0]);
  x[8] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[19]);
  x[8] = (uint32_t)((uint32_t)x[8] + (2140));
  x[19] = (uint32_t)((uint32_t)x[8] & 0xffffff80ULL);
  x[8] = (uint32_t)((uint32_t)x[19] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (1792))), &t, 4); }
  if ((fn != fv)) goto L_422e48;
  x[8] = (uint32_t)((uint32_t)x[19] + (-128));
  x[8] = (uint32_t)((uint32_t)x[8] | 0x7fULL);
  x[11] = x[8] + (-31);
  x[10] = x[20] + (16);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[9] = x[20] + x[11];
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
L_422d24:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (-16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (-16))) + 16), 16); v[3] = (u128)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (32);
  v[0] = lift_vi(0, v[2], v[0], 8, 16);
  v[1] = lift_vi(0, v[3], v[1], 8, 16);
  if (!fz) goto L_422d24;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  v[0] = lift_vi(0, v[1], v[0], 8, 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; for (int i = 0; i < 16; ++i) t += (uint64_t)((v[0] >> (8 * i)) & 0xffULL); v[0] = (u128)(t & 0xffULL); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (7))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (9))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (11))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (13))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (15))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (17))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (18))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (19))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (21))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (23))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (25))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (26))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (27))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (29))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (30))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = x[20] + x[8];
  goto L_422e50;
L_422e48:;
  x[9] = (uint32_t)(0ULL);
  x[8] = x[20];
L_422e50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  x[9] = (uint32_t)(0x4942ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (45))), &t, 2); }
  x[9] = (uint32_t)(0x3733ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x390000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (54))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (fz) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x902953UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x902959UL));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90295fUL)), 8); x[10] = (uint64_t)t; }
  x[0] = sp + (40);
  x[2] = (uint32_t)(0x20ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (58))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (47))), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x90296aUL);
  x[0] = (uint64_t)(strcat((char *)x[0], (const char *)x[1]));  // libc
  x[0] = sp + (40);
  x[1] = (uint32_t)(0x20ULL);
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_422f34;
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
  x[0] = (uint32_t)(0ULL);
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_422f18:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1007));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x68ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4226bc;
L_422f24:;
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (1476))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 8) & 1) != 0) goto L_4226cc;
  goto L_4226d8;
L_422f34:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_422408(0x422408UL, (void *)&asm_422408);
