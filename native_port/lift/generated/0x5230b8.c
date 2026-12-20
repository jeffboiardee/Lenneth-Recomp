#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp14CardLoadFinishEP12CARDINFODATAb @ 0x4230b8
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

static lift_x01 asm_4230b8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp + (-80)), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  x[19] = x[0];
  if ((((uint32_t)x[1] >> 0) & 1) == 0) goto L_42320c;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x4000ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_42310c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_42310c:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322028UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase18GetCurrentSaveSlotEv
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4231c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[22] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  if (x[22] != 0) goto L_42313c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[23]), &t, 8); }
L_42313c:;
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32381cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15GetSaveDataHeadEi
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[22] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c28UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c28UL)) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (64))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c68UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c68UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c48UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c48UL)) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (128))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (96))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48ca8UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48ca8UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c88UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48c88UL)) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (176))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (176))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (204))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (160))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48cf4UL)), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48cd8UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48cd8UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48cc8UL)), &t, 16); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc48c28UL);
  if (x[22] != 0) goto L_4231ac;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[23]), &t, 8); }
L_4231ac:;
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3239dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15GetSaveDataMainEi
  x[1] = x[0];
  x[2] = (uint32_t)(0x2364ULL);
  x[0] = x[20];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_4231c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_4231e4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_4231e4:;
  x[0] = x[21];
  x[22] = x[20] + (2214);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322074UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase20getOpeningSkipSwitchEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_42321c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dffb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29Lib_SceneManasger_GetGameTimev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (364))), &t, 4); }
  goto L_423234;
L_42320c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (8)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (8);
  free((void *)x[0]);
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_423838;
L_42321c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c2cUL)), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (364))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dff88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z35Lib_SceneManasger_SetTargetGameTimej
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
L_423234:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c32UL)), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[24] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1229ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4912))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c37UL)), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[12] = x[8] + x[12];
  x[13] = (uint32_t)(0xffffULL);
  x[1] = x[20] + (378);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (104))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c38UL)), 1); x[11] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4c8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (105))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c39UL)), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c3aUL)), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (1515))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c3bUL)), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (107))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c3eUL)), 4); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (1286))), &t, 2); }
  x[13] = (uint32_t)(0x122eULL);
  x[13] = x[8] + x[13];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (368))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c34UL)), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (1284))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c3cUL)), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48c62UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48c62UL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48c42UL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48c42UL)) + 16), 16); v[3] = (u128)t; }
  x[12] = (uint32_t)(0xdfffULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[13] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[13]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[13]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48ca2UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48ca2UL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48c82UL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48c82UL)) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[13] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[13] + (64))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48ce2UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48ce2UL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48cc2UL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc48cc2UL)) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[13] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[13] + (128))) + 16), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1476))), 2); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48c3dUL)), 1); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] & 0xfffffeffULL);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x100ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x4ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x2000ULL);
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1476))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (344))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (348))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (360))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] + (388);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (328))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1288))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (330))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1290))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (334))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1292))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (336))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1294))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (338))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1296))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (340))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1298))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (342))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1300))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2895))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1514))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2896))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1479))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (376))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1462))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (16))), 16); v[0] = (u128)t; }
  x[9] = x[8] + (372);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (40))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (48))), 16); v[0] = (u128)t; }
  x[9] = x[8] + (412);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1480))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)t; }
  x[9] = x[20] + (2222);
  x[0] = x[25] + (1522);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1484))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (9))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[1] = (u128)t; }
  x[8] = x[25] + (1488);
  x[9] = (uint32_t)(0x122aULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (9))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[25] + (1488))), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2897))), 1); x[8] = (uint64_t)t; }
  x[9] = x[25] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1516))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2898))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1513))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2899))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1517))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2900))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1518))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2901))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1519))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2902))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1520))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2903))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2904))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2905))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[25] + (2746);
  x[1] = x[20] + (1602);
  x[2] = (uint32_t)(0x264ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[20] + (344);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[8] = x[25] + (1302);
  x[1] = x[20] + (2247);
  x[2] = (uint32_t)(0x180ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (108);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  x[1] = x[20] + (2631);
  x[2] = (uint32_t)(0x108ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (1);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[21] = (uint64_t)t; }
  x[1] = x[20] + (2911);
  x[2] = (uint32_t)(0x500ULL);
  x[0] = x[21] + (3358);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[9] = x[22] + (1977);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x121eULL);
  x[13] = (uint32_t)(0x1063ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5a30UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (x[11] << 0))), &t, 4); }
  x[13] = x[20] + x[13];
  { u128 t = 0; memcpy(&t, (const void *)((x[13]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[13]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[13] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[13] + (32))) + 16), 16); v[3] = (u128)t; }
  x[16] = (uint32_t)(0x12eeULL);
  x[16] = x[21] + x[16];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[16]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[16]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[16] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[16] + (32))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (72))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (88))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (104))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (120))), 16); v[3] = (u128)t; }
  x[14] = x[21] + (1020);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[14]) + 16), &t, 16); }
  x[15] = x[20] + (72);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (32))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (168))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (184))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (136))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (152))), 16); v[3] = (u128)t; }
  x[8] = 0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (96))) + 16), &t, 16); }
  x[10] = (uint32_t)(0x10e7ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (64))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (232))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (248))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (200))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (216))), 16); v[3] = (u128)t; }
  x[11] = (uint32_t)(0x1116ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (160))) + 16), &t, 16); }
  x[12] = (uint32_t)(0x1145ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (128))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (224))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (192))) + 16), 16); v[3] = (u128)t; }
  x[13] = (uint32_t)(0x1149ULL);
  x[15] = (uint32_t)(0x1160ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (192))) + 16), &t, 16); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (4910))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[14] = (uint64_t)t; }
  x[16] = (uint32_t)(0x114fULL);
  x[17] = (uint32_t)(0x10a4ULL);
  x[0] = (uint32_t)(0x19ULL);
L_423578:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[1] = (u128)t; }
  x[1] = x[20] + x[17];
  x[5] = x[20] + x[11];
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[14]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (80))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (80))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (48))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (48))) + 16), 16); v[3] = (u128)t; }
  x[10] = x[10] + (192);
  x[11] = x[11] + (192);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (48))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (156))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (128))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (128))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (112))), 16); v[2] = (u128)t; }
  x[12] = x[12] + (192);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14] + (156))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[14] + (112))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[2] = (uint64_t)t; }
  x[13] = x[13] + (192);
  x[16] = x[16] + (192);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[14] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 4); x[2] = (uint64_t)t; }
  x[9] = x[9] + (172);
  x[17] = x[17] + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[14] + (172))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[14] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (12))), 4); x[3] = (uint64_t)t; }
  x[2] = x[20] + x[8];
  x[8] = x[8] + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (204))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4276))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4278))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4280))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4282))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4284))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4286))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4288))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4290))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (26))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4292))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4294))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4296))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (32))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4298))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4300))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4302))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4304))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (208))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4306))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (210))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4310))), 2); x[4] = (uint64_t)t; }
  x[3] = x[20] + x[15];
  x[15] = x[15] + (192);
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (212))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-136))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[14]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-135))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (160))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-134))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (161))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-133))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (162))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-132))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (163))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-131))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (164))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-130))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (165))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-129))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (166))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-128))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (167))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-127))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (168))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-126))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (169))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (156))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-125))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (48))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-125))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (49))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-124))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (50))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-124))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (51))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-123))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (52))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-123))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (53))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-122))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (54))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-122))), 1); x[4] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (55))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[5] + (-16))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[5] + (-31))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[5] + (-47))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14] + (87))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[14] + (72))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[14] + (56))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[5] + (31))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[5]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[5]) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14] + (134))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[14] + (119))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[14] + (103))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (161))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (150))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (53))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (51))), 2); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (159))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[14] + (157))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-20))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (155))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4308))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (214))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-19))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (216))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-18))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (217))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (218))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[5] + (57))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14] + (219))), &t, 16); }
  x[14] = x[14] + (236);
  if (!fz) goto L_423578;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_4237e8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_4237e8:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322074UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase20getOpeningSkipSwitchEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4237f8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dff94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z33Lib_SceneManasger_RestartGameTimev
L_4237f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_423814;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_423814:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322068UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20setOpeningSkipSwitchEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (8)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (8);
  free((void *)x[0]);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  free((void *)x[0]);
  x[0] = (uint32_t)(0ULL);
L_423838:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4230b8(0x4230b8UL, (void *)&asm_4230b8);
