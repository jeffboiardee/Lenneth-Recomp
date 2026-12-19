#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field9InitFieldEP5CBiosPK12ITEMINITDATA @ 0x432380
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

static lift_x01 asm_432380(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(sp + (-96)), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-1040);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5480UL)), 8); x[9] = (uint64_t)t; }
  x[10] = x[0] + (160);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  x[23] = sp + (8);
  x[19] = x[1];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1710UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1c60UL)), 8); x[22] = (uint64_t)t; }
  x[8] = x[0] + (9);
  x[0] = x[0] + (40);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  x[25] = x[23] + (514);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[22]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc51cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory10comMemDataEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[21] = (uint64_t)t; }
  x[1] = 0ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc534UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory8charDataEm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  x[1] = 0ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[9]), &t, 8); }
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc524UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory10actionDataEm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d20UL)), 8); x[24] = (uint64_t)t; }
  x[1] = 0ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[24]), &t, 8); }
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory13activeMapDataEm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[9]), &t, 8); }
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc56cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory16getPaletteBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c70UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[1] = 0ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ff8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = x[0] + (8192);
  x[0] = x[8];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc554UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CCommonMemory9partyDataEm
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2d78UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[22]), &t, 8); }
  x[0] = x[8];
  free((void *)x[0]);
  x[1] = (uint32_t)(0x400ULL);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x100000ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = x[0] + (524288);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26]) + 8), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xfc00ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2668UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x9750ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d78UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6600ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2eb8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4220UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3300ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[9] = x[0] + x[9];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8]) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (32))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f573cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte15InitMatrixStackEv
  x[0] = (uint32_t)(0x3e8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomScreenEi
  x[0] = (uint32_t)(0x60ULL);
  x[1] = (uint32_t)(0x60ULL);
  x[2] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12SetBackColorEiii
  x[0] = (uint32_t)(0x18aULL);
  x[1] = (uint32_t)(0xe0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431e9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field20vppspFieldInitScreenEii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1048UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x40800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (356))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5088UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3388UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0000UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5658UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1df0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39a0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ee0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (56))), &t, 8); }
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 1); }
  x[8] = (uint32_t)(0x8080ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d90UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1480UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[10]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac09d0UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4de0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfca8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[10]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466a5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10InitSELoopEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5cd8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ab0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x10000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45426cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager11MessageInitEv
  x[8] = x[23] + (258);
  v[0] = ((u128)0xffffffffffffffffULL << 64) | (u128)0xffffffffffffffffULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  x[9] = x[23] + (274);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[23] + (290);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[23] + (306);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[23] + (322);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[23] + (338);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[23] + (354);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[23] + (370);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[23] + (386);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[23] + (402);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[23] + (418);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[23] + (434);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[23] + (450);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[23] + (466);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[10] = x[23] + (482);
  x[8] = (uint32_t)(0x8001ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (10))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (26))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (42))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (58))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (74))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (90))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (106))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (122))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (130))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (146))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (162))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (178))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (194))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (210))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (226))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (242))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (496))), &t, 16); }
  { uint64_t q = (uint64_t)((uint32_t)x[8] & 0xffffULL) * 0x1000100010001ULL; v[0] = ((u128)q << 64) | q; }
  x[9] = x[23] + (994);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (520))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (192))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (256))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (256))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (320))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (352))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (352))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (384))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (384))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (416))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (416))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (448))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (448))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902aa8UL)), 8); v[0] = (u128)t; }
  x[10] = 0x8001800180018001ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  x[9] = x[23] + (1002);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  x[9] = x[23] + (1010);
  x[11] = x[23] + (1018);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  x[9] = (uint32_t)(0xffffffff80018001ULL);
  x[0] = sp;
  x[1] = sp + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (1030))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1478))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_432834;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b7f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16ActionBufferInitEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1478))), 1); x[9] = (uint64_t)t; }
L_432834:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00e8UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[10]), &t, 1); }
  if ((fc && !fz)) goto L_4329b0;
  x[11] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[9] & 31));
  x[12] = (uint32_t)(0x4cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4329b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1708UL)), 8); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0x90ULL);
  x[13] = x[13] + (48);
  goto L_432884;
L_432878:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[13] = x[13] + (320);
  if (fz) goto L_43290c;
L_432884:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (-48))), 8); x[15] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_432878;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (-32))), 8); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_4328a8;
  { int8_t t = 0; memcpy(&t, (const void *)((x[13] + (-20))), 1); x[15] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_4328a8;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
L_4328a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (-16))), 8); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_4328c0;
  { int8_t t = 0; memcpy(&t, (const void *)((x[13] + (-4))), 1); x[15] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_4328c0;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
L_4328c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_4328d8;
  { int8_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 1); x[15] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_4328d8;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
L_4328d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (16))), 8); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_4328f0;
  { int8_t t = 0; memcpy(&t, (const void *)((x[13] + (28))), 1); x[15] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_4328f0;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
L_4328f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (32))), 8); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_432878;
  { int8_t t = 0; memcpy(&t, (const void *)((x[13] + (44))), 1); x[15] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_432878;
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
  goto L_432878;
L_43290c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4329b0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1476))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffefffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1476))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (101))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (98))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (101))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1466))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_432980;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1468))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4329b0;
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (100))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1468))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43299c;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (80))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (1468))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (101))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffeULL);
  goto L_4329a8;
L_432980:;
  x[8] = (uint32_t)(0xffULL);
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfeULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (100))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (101))), &t, 1); }
  goto L_4329b0;
L_43299c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1466))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (80))), &t, 2); }
L_4329a8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (101))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (8))), &t, 1); }
L_4329b0:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x72cULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4458UL)), 8); x[9] = (uint64_t)t; }
  x[8] = 0ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[9]), &t, 8); }
  x[9] = x[19] + (22);
L_4329d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (9))), 1); x[10] = (uint64_t)t; }
  x[11] = x[0] + x[8];
  x[8] = x[8] + (3);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x72cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 2);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[13] >> 1);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x70ULL);
  x[10] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (32);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2))), &t, 1); }
  if (!fz) goto L_4329d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3bf0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0840UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[23] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5138UL)), 8); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)(0x5c8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff03ULL);
  x[25] = (uint32_t)(0xecULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  goto L_432a70;
L_432a64:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x5ccULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_432b34;
L_432a70:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 1); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_432a64;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x23aULL);
  x[8] = x[9] + x[8] * x[25];
  x[19] = x[8] + (-236);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432aa4;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432aa4:;
  x[1] = (uint32_t)(0x23bULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432ac0;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432ac0:;
  x[1] = (uint32_t)(0x23cULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432adc;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432adc:;
  x[1] = (uint32_t)(0x23dULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432af8;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432af8:;
  x[1] = (uint32_t)(0x23eULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432b14;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432b14:;
  x[1] = (uint32_t)(0x23fULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432a64;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  goto L_432a64;
L_432b34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0x23aULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432b54;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432b54:;
  x[1] = (uint32_t)(0x23bULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432b70;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432b70:;
  x[1] = (uint32_t)(0x23cULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432b8c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432b8c:;
  x[1] = (uint32_t)(0x23dULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432ba8;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432ba8:;
  x[1] = (uint32_t)(0x23eULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432bc4;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432bc4:;
  x[1] = (uint32_t)(0x23fULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48b504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CheckEquipmentEP9PARTYDATAs
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_432be0;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
L_432be0:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_432c18;
  sp = sp + (1040);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[28] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_432c18:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_432380(0x432380UL, (void *)&asm_432380);
