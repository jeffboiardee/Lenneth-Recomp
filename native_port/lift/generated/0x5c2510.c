#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7MiniMap14MiniMapPolygonEP8CHARDATAb @ 0x4c2510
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

static lift_x01 asm_4c2510(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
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
  sp = sp + (-608);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (180))), &t, 4); }
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = sp + (376);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[20] + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (168))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (152))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (136))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (88))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (72))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (40))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (24))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (336))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (336))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  x[0] = x[25] + (256);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f08a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtv0Ev
  x[0] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5204UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stlvnlEPNS_6VECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3890UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); v[0] = (u128)t; }
  x[0] = x[29] + (-120);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[0] = lift_vi(1, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[20] + (192))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-112))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f02a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransVectorEPKNS_6VECTORE
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[0] = x[25] + (216);
  x[1] = sp + (304);
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (304))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (304))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5b18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9RotMatrixEPKNS_7SVECTOREPNS_6MATRIXE
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (304))) + 16), 16); v[1] = (u128)t; }
  x[1] = x[25] + (240);
  x[0] = sp + (272);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (24))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (272))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (272))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11ScaleMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = sp + (272);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12MulRotMatrixEPNS_6MATRIXE
  x[0] = sp + (272);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (198))), 1); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2eb8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4220UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 1))), 2); x[10] = (uint64_t)t; }
  x[22] = x[8] + (x[9] << 12);
  if ((uint32_t)x[10] != 0) goto L_4c265c;
  x[1] = (uint32_t)(0x200ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10FClearOTagPmi
L_4c265c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (208))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (248))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (244))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c3698;
  x[15] = x[8] + (4);
  x[8] = x[29] + (-224);
  x[16] = x[8] + (36);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((sp + (48))), &t, 8); }
  x[16] = x[8] | 0xcULL;
  x[9] = sp + (336);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((sp + (16))), &t, 8); }
  x[16] = x[8] + (20);
  x[8] = x[8] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[8] = x[9] | 0xcULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (168))), &t, 8); }
  x[8] = x[9] + (16);
  x[10] = sp + (376);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  x[8] = x[9] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (152))), &t, 8); }
  x[8] = x[10] + (12);
  x[11] = sp + (400);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (144))), &t, 8); }
  x[8] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (136))), &t, 8); }
  x[8] = x[11] | 0xcULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  x[8] = x[11] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  x[8] = x[11] + (36);
  x[12] = x[29] + (-176);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  x[8] = x[11] + (48);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  x[8] = x[12] | 0x8ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  x[8] = x[12] | 0xcULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  x[8] = x[12] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (216))), &t, 8); }
  x[8] = x[12] + (16);
  x[13] = x[29] + (-144);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (208))), &t, 8); }
  x[8] = x[12] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (192))), &t, 8); }
  x[8] = x[13] + (12);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (128))), &t, 8); }
  x[8] = x[13] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  x[8] = x[13] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  x[8] = x[13] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  goto L_4c2764;
L_4c2748:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[14] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + x[8];
  if ((fz || fn != fv)) goto L_4c3698;
L_4c2764:;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (44))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[15] + (4))) + 0), 4); x[11] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[15] + (4))) + 4), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (200))), &t, 8); }
  x[8] = x[15];
  { int32_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (20)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c2748;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[13] = (uint64_t)t; }
  x[23] = x[13] + x[11];
  x[26] = x[13] + x[12];
  x[10] = x[13] + x[10];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (184))), &t, 8); }
  goto L_4c27b4;
L_4c279c:;
  x[27] = x[25] + (-8);
L_4c27a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[25] = (uint64_t)t; }
L_4c27a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[9] = (uint64_t)t; }
  x[8] = x[27];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c2748;
L_4c27b4:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x44ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[8] + (4);
  if ((fc && !fz)) goto L_4c27a4;
  x[10] = 0x4c27a4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91080cUL) + (x[9] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x91080cUL);
  switch (x[10]) { case 0x4c27a4ULL: goto L_4c27a4; case 0x4c27e0ULL: goto L_4c27e0; case 0x4c2a08ULL: goto L_4c2a08; case 0x4c2afcULL: goto L_4c2afc; case 0x4c2cccULL: goto L_4c2ccc; case 0x4c2db4ULL: goto L_4c2db4; case 0x4c2de4ULL: goto L_4c2de4; case 0x4c2f88ULL: goto L_4c2f88; case 0x4c2facULL: goto L_4c2fac; default: abort(); }  // jump table
L_4c27e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[28] = (uint64_t)t; }
  if ((uint32_t)x[28] != 0) goto L_4c2800;
  goto L_4c27a4;
L_4c27ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[25] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[27] + (8);
  if ((fz || fn != fv)) goto L_4c27a4;
L_4c2800:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (3))), 1); x[10] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  x[1] = x[23] + (x[9] << 3);
  x[2] = x[23] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (168))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 1); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (5))), 1); x[25] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (168))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-133))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x22ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-133))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-132))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-124))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[13]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4c27ec;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-130))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-126))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-122))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4c27ec;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c28a4;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c28a4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x189ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c27ec;
L_4c28a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c28bc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c28bc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c27ec;
L_4c28bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[8] = (uint64_t)t; }
  x[24] = x[8] + (x[25] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_avsz3_bEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-133))), 1); x[8] = (uint64_t)t; }
  x[9] = x[26] + (x[19] << 2);
  x[0] = sp + (248);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (264))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c2910;
  x[8] = (uint32_t)(0x1feULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  goto L_4c2918;
L_4c2910:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c2918;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (248))), &t, 4); }
L_4c2918:;
  x[0] = sp + (244);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c2964;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4c27ec;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[9] = (uint64_t)t; }
  x[24] = sp + (256);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = x[9] + (x[25] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (256))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (258))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (260))), &t, 2); }
L_4c2964:;
  x[0] = x[24];
  x[25] = x[26] + (x[19] << 2);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  x[0] = sp + (252);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  x[0] = sp + (304);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f08a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtv0Ev
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  x[0] = sp + (264);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5258UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_stsvEPNS_7SVECTORE
  x[0] = sp + (264);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4998UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_nccsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (254))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4c27ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f52e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_strgbEPNS_7CVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (184))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (168))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  goto L_4c27ec;
L_4c2a08:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[19] = (uint64_t)t; }
  if ((uint32_t)x[19] == 0) goto L_4c27a4;
L_4c2a10:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (3))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (384))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (387))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  x[27] = x[27] + (4);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x42ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (387))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  x[0] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_stszEPi
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (244))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (244))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (264))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1feULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x1feULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 31));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[11]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  if ((!fz && fn == fv)) goto L_4c2a10;
  goto L_4c27a4;
L_4c2afc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[28] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_4c27a4;
  x[27] = x[8] + (10);
  goto L_4c2b1c;
L_4c2b0c:;
  x[28] = (uint32_t)((uint32_t)x[28] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[27] + (8);
  if ((fz || fn != fv)) goto L_4c3690;
L_4c2b1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-5))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-4))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-3))), 1); x[10] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  x[1] = x[23] + (x[9] << 3);
  x[2] = x[23] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-1))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (136))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 8), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[19] = (uint64_t)t; }
  x[25] = x[26] + (x[8] << 2);
  x[8] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (136))), &t, 8); }
  x[8] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-165))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-2))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-6))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-165))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_4c2b8c;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-165))), &t, 1); }
L_4c2b8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (184))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (184))) + 8), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3))), &t, 1); }
  x[24] = x[9] + (x[19] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  x[0] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (264))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c2bdc;
  x[8] = (uint32_t)(0x1feULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  goto L_4c2be4;
L_4c2bdc:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c2be4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (248))), &t, 4); }
L_4c2be4:;
  x[0] = sp + (244);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4c2c30;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4c2b0c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[9] = (uint64_t)t; }
  x[24] = sp + (256);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = x[9] + (x[19] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (256))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (258))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (260))), &t, 2); }
L_4c2c30:;
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  x[0] = sp + (252);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  x[0] = sp + (304);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f08a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtv0Ev
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  x[0] = sp + (264);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5258UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_stsvEPNS_7SVECTORE
  x[0] = sp + (264);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4998UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_nccsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (254))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4c2b0c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f52e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_strgbEPNS_7CVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (136))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (152))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  goto L_4c2b0c;
L_4c2ccc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[19] = (uint64_t)t; }
  if ((uint32_t)x[19] == 0) goto L_4c27a4;
L_4c2cd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (3))), 1); x[10] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  x[1] = x[23] + (x[9] << 3);
  x[2] = x[23] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (336))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (336))), &t, 8); }
  x[9] = (uint32_t)(0x48ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (344))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (347))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  x[27] = x[27] + (8);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x4aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (347))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  x[0] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_stszEPi
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (244))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (244))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (264))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (336))) + 16), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1feULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x1feULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 31));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  if ((!fz && fn == fv)) goto L_4c2cd4;
  goto L_4c27a4;
L_4c2db4:;
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-216))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[24] = (uint64_t)t; }
  if ((uint32_t)x[24] == 0) goto L_4c27a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  x[25] = x[8] + (12);
  x[28] = (uint32_t)(0x20fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c305c;
  goto L_4c3074;
L_4c2de4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[24] = (uint64_t)t; }
  if ((uint32_t)x[24] != 0) goto L_4c2e00;
  goto L_4c27a4;
L_4c2df0:;
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[27] + (8);
  if ((fz || fn != fv)) goto L_4c27a4;
L_4c2e00:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (3))), 1); x[10] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  x[1] = x[23] + (x[9] << 3);
  x[2] = x[23] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (5))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 8), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[2] = (uint64_t)t; }
  x[19] = x[26] + (x[8] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-168))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (136))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (136))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-165))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x2aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-165))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-165))), 1); x[8] = (uint64_t)t; }
  x[0] = sp + (248);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (264))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c2ea8;
  x[8] = (uint32_t)(0x1feULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  goto L_4c2eb0;
L_4c2ea8:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c2eb0;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (248))), &t, 4); }
L_4c2eb0:;
  x[0] = sp + (244);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4c2edc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4c2df0;
L_4c2edc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (136))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (152))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  x[9] = x[10] + (32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_4c2df0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x200ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x60ULL) | (((uint32_t)x[11] << 5) & 0x60ULL));
  x[11] = x[12] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  goto L_4c2df0;
L_4c2f88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[24] = (uint64_t)t; }
  if ((uint32_t)x[24] == 0) goto L_4c27a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[28] = (uint64_t)t; }
  x[25] = x[8] + (12);
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4c3288;
  goto L_4c3290;
L_4c2fac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[24] = (uint64_t)t; }
  if ((uint32_t)x[24] == 0) goto L_4c27a4;
  x[25] = x[8] + (12);
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4c34d8;
  goto L_4c34e0;
L_4c2fc4:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-188))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-4))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-2))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-3))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-7))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[11] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-200))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-1))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-208))), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] << 3;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffffff00ULL) | (((uint32_t)x[10] << 8) & 0xffffff00ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffff00ULL) | (((uint32_t)x[10] << 8) & 0xffffff00ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[29] + (-192))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-184))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (120))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (88))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (104))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[11]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[11] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
L_4c305c:;
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (12);
  if ((fz || fn != fv)) goto L_4c279c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c305c;
L_4c3074:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (88))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  x[0] = x[27];
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (88))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-213))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x2eULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-213))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-6))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-208))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  x[0] = sp + (252);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_stszEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (252))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4c305c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac15d8UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] - (uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1feULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0x1feULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[14]));
  x[17] = (uint32_t)(0x182ULL);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[17]);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 31));
  x[14] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-2))), 1); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-1))), 1); x[16] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[13]);
  x[14] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-188))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-186))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[16]);
  x[12] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[13] >> 1));
  x[9] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[9]) : 0);
  x[15] = (uint32_t)((uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[16] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[11]);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[16] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[29] + (-212))), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[12]);
  x[15] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[13]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[10] << 16) & 0xffff0000ULL));
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[29] + (-196))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[29] + (-204))), &t, 4); }
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_4c305c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  if ((fn != fv)) goto L_4c31dc;
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c31dc;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x189ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c305c;
L_4c31dc:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c2fc4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xdfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c305c;
  goto L_4c2fc4;
L_4c31f4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-198))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-208))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-200))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-192))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-198))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-184))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (120))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (88))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (104))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
L_4c3270:;
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (20);
  if ((fz || fn != fv)) goto L_4c279c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c3290;
L_4c3288:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c32a4;
  goto L_4c3270;
L_4c3290:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4c3270;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_4c3270;
L_4c32a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (7))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[10] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  x[1] = x[23] + (x[9] << 3);
  x[2] = x[23] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (10))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2cULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (180))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-216))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (88))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (88))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-213))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] >> 2));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x2eULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-213))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c3314;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-6))), 2); x[8] = (uint64_t)t; }
  goto L_4c3318;
L_4c3314:;
  x[8] = (uint32_t)(0x7fcaULL);
L_4c3318:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-206))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-7))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[1] = (uint64_t)t; }
  x[0] = x[28];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff9fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-198))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (9))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-212))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-204))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-196))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-188))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[15]);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[13]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4c3270;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-210))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-202))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-194))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-186))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4c3270;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c33b0;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c33b0;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c33b0;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x189ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c3270;
L_4c33b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c33d0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c33d0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c33d0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c3270;
L_4c33d0:;
  x[0] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (264))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c340c;
  x[8] = (uint32_t)(0x1feULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  goto L_4c3414;
L_4c340c:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c3414;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (248))), &t, 4); }
L_4c3414:;
  x[0] = sp + (244);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4c31f4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c31f4;
  goto L_4c3270;
L_4c3430:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[19] << 2))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (420))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[28] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (432))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[27] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (444))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (416))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (428))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (440))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (452))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (56))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (24))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (40))), 16); v[2] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (48))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[22] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (56);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
L_4c34c0:;
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (24);
  if ((fz || fn != fv)) goto L_4c279c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c34e0;
L_4c34d8:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c34f4;
  goto L_4c34c0;
L_4c34e0:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4c34c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_4c34c0;
L_4c34f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (7))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[10] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  x[1] = x[23] + (x[9] << 3);
  x[2] = x[23] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (11))), 1); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 1); x[28] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (13))), 1); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3cULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (180))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (408))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[2] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (411))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] >> 2));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x3eULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (411))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (9))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c3590;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-6))), 2); x[8] = (uint64_t)t; }
  goto L_4c3594;
L_4c3590:;
  x[8] = (uint32_t)(0x7fcaULL);
L_4c3594:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (418))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (-7))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff9fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (430))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (412))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (424))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (436))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (448))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[15]);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[13]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4c34c0;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (414))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (426))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (438))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (450))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if ((fn != fv)) goto L_4c34c0;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c360c;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c360c;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c360c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x189ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c34c0;
L_4c360c:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c362c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c362c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c362c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4c34c0;
L_4c362c:;
  x[0] = sp + (248);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (264))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (511));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c3668;
  x[8] = (uint32_t)(0x1feULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (248))), &t, 4); }
  goto L_4c3670;
L_4c3668:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4c3670;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (248))), &t, 4); }
L_4c3670:;
  x[0] = sp + (244);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4c3430;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4c3430;
  goto L_4c34c0;
L_4c3690:;
  x[27] = x[27] + (-6);
  goto L_4c27a0;
L_4c3698:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (198))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4220UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 1;
  x[10] = x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c36f4;
  x[0] = (uint32_t)(0ULL);
  sp = sp + (608);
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_4c36f4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4c2510(0x4c2510UL, (void *)&asm_4c2510);
