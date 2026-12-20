#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7GodCamp8CD_GraphEPNS_8CHARWORKE @ 0x4b7634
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

static lift_x01 asm_4b7634(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-336);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  x[29] = sp + (320);
  x[9] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4b7b08;
  x[28] = sp + (80);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[28] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[28] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28] + (80))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 16), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (70))), 2); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  x[9] = x[28] + (96);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (72))), 2); x[8] = (uint64_t)t; }
  x[1] = sp + (48);
  x[27] = x[28] + (112);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (42))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (74))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (40);
  x[22] = x[28] + (80);
  x[23] = x[28] + (64);
  x[24] = x[28] + (48);
  x[25] = x[28] + (32);
  x[26] = x[28] + (16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5b18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9RotMatrixEPKNS_7SVECTOREPNS_6MATRIXE
  x[0] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  x[0] = sp + (48);
  x[1] = sp + (24);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  x[20] = (uint32_t)(0xffeeULL);
  x[21] = (uint32_t)(0x12ULL);
  x[0] = sp + (48);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (52))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (48))), &t, 2); }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (52))), &t, 2); }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (96))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 2); }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (128))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (52))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (50))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (48))), &t, 2); }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (52))), &t, 2); }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (160))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); v[1] = (u128)t; }
  x[0] = sp + (48);
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (48))), &t, 2); }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (176))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte7_gte_rtEv
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac40e0UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac18d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[14] = (uint64_t)t; }
  x[8] = 0ULL;
  x[10] = (uint32_t)(0x3ffULL);
  x[11] = (uint32_t)(0x407ULL);
  x[12] = x[12] + x[14];
  x[14] = (uint32_t)(0x80ULL);
  x[13] = (uint32_t)(0x40000000ULL);
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x30000ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (192))), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (48))), &t, 8); }
L_4b78a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[1] = (uint64_t)t; }
  x[16] = x[28] + (x[16] << 6);
  x[0] = x[28] + (x[0] << 6);
  x[15] = x[12] + x[8];
  x[16] = x[16] + (x[17] << 4);
  x[17] = x[0] + (x[1] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[15] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[16]), 4); x[3] = (uint64_t)t; }
  x[8] = x[8] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[0]));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[15] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 4); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[0] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (4);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[16] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 4); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[10]));
  x[17] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[17]);
  x[17] = x[2] + ((uint64_t)(uint32_t)(uint32_t)x[17] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[14] << 0))), 8); x[16] = (uint64_t)t; }
  x[0] = x[15] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x120ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[16] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[15]), &t, 8); }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[17] + (x[14] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (48))), &t, 8); }
  if (!fz) goto L_4b78a8;
  x[21] = x[12] + x[8];
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0f20UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x28000000ULL);
  x[23] = 0ULL;
  x[24] = sp + (80);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
L_4b796c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac58b0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[25] = (uint64_t)t; }
  x[9] = x[24] + (x[9] << 6);
  x[27] = x[9] + (x[10] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 4), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[28] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 1); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[26] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[10] << 16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3effa8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_ldsxy0Ei
  x[8] = x[24] + (x[19] << 6);
  x[25] = x[8] + (x[25] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 4), 4); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3effb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_ldsxy1Ei
  x[8] = x[24] + (x[22] << 6);
  x[19] = x[8] + (x[28] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19]) + 4), 4); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3effc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_ldsxy2Ei
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4dc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_nclipEv
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5704UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13GteGetDataRegEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4b7ad0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[14] = (uint64_t)t; }
  x[11] = x[24] + (x[20] << 6);
  x[11] = x[11] + (x[26] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[14] = (uint64_t)t; }
  x[15] = x[27] | 0x4ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[14] = (uint64_t)t; }
  x[15] = x[25] | 0x4ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 31));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[14] = (uint64_t)t; }
  x[15] = x[19] | 0x4ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x3ffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (18))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)(0x407ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x80ULL);
  x[8] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 3);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x30000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  x[0] = x[8] + x[10];
  x[1] = sp + (48);
  x[3] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (24))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 4); x[9] = (uint64_t)t; }
  x[4] = (uint32_t)(0x20ULL);
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = x[21] + (32);
  x[10] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[21]), &t, 8); }
  x[21] = (x[21] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
L_4b7ad0:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b7ae4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[21] = (uint64_t)t; }
  x[23] = x[23] + (8);
  goto L_4b796c;
L_4b7ae4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac40e0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
L_4b7b08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b7b38;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (336);
  return lift_x01{x[0], x[1]};
L_4b7b38:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4b7634(0x4b7634UL, (void *)&asm_4b7634);
