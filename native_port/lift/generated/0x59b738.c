#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12FieldPolygonEPK8CHARDATA @ 0x49b738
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

static lift_x01 asm_49b738(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-448);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  x[29] = sp + (432);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (198))), 1); x[19] = (uint64_t)t; }
  x[24] = x[0];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2eb8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (56))), &t, 8); }
  if (!fz) goto L_49c6f8;
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (224))), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[2] = lift_vsplat(e, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-144))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (152))), 8); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[1] = (v[1] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-136))), 4); x[8] = (uint64_t)t; }
  x[21] = x[24];
  v[0] = lift_vf(1, v[0], v[2], 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); v[2] = (u128)t; }
  { u128 a_ = v[1], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (31 >= 64 ? 0 : e >> 31); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // usra
  v[1] = lift_vshift(v[1], 2, 32, 2, 1);  // sshr
  v[1] = lift_vf1(0, v[1], 2);
  v[0] = lift_vf(3, v[0], v[1], 2);
  v[1] = lift_vf1(0, v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1000));
  v[0] = lift_vf1(2, v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-144))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-136))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (240))), 16); v[0] = (u128)t; }
L_49b7f8:;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-160))), &t, 16); }
L_49b7fc:;
  x[8] = (uint32_t)(0x300ULL);
  x[0] = x[29] + (-128);
  x[1] = x[29] + (-144);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  x[20] = x[20] + x[19] * x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (198))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4220UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 1))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_49b840;
  x[1] = (uint32_t)(0x60ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10FClearOTagPmi
L_49b840:;
  x[19] = x[21] + (216);
  x[1] = x[29] + (-128);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5b18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9RotMatrixEPKNS_7SVECTOREPNS_6MATRIXE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5050UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[29] + (-128);
  x[2] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f589cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10MulMatrix0EPKNS_6MATRIXES2_PS0_
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f01b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetLightMatrixEPKNS_6MATRIXE
  x[1] = x[29] + (-128);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5b18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9RotMatrixEPKNS_7SVECTOREPNS_6MATRIXE
  x[0] = x[29] + (-128);
  x[1] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11ScaleMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (-200))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (-208))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (32))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[24] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-168))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-144))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (-164))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (208))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_49c6c8;
  x[26] = x[8] + (4);
  x[8] = x[0] + (12);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (216))), &t, 8); }
  x[8] = x[0] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (208))), &t, 8); }
  x[8] = x[0] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (200))), &t, 8); }
  x[8] = x[0] + (36);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (192))), &t, 8); }
  x[8] = x[0] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  x[8] = x[0] + (26);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = x[24] + (12);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = x[24] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  x[8] = x[24] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (176))), &t, 8); }
  x[8] = x[24] + (26);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  x[8] = x[24] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-208))), 8); x[8] = (uint64_t)t; }
  x[25] = x[0];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (100))), &t, 4); }
  x[10] = x[8] + (12);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (168))), &t, 8); }
  x[10] = x[8] + (20);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (160))), &t, 8); }
  x[10] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (152))), &t, 8); }
  x[10] = x[8] + (24);
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (104))), &t, 8); }
  x[10] = x[8] + (12);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (16))), &t, 8); }
  x[10] = x[8] + (20);
  x[8] = x[8] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (136))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (136))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-200))), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + (12);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (128))), &t, 8); }
  x[10] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
  x[10] = x[8] + (20);
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  goto L_49b9b8;
L_49b9a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + x[8];
  if ((fz || fn != fv)) goto L_49c6c8;
L_49b9b8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  x[27] = x[26];
  { int32_t t = 0; memcpy(&t, (const void *)(((x[26] + (4))) + 0), 4); x[9] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[26] + (4))) + 4), 4); x[10] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27] + (20)), 4); x[8] = (uint64_t)t; }
  x[27] = x[27] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_49b9a0;
  x[19] = x[26] + x[9];
  x[9] = x[26] + x[10];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((x[29] + (-192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[29] + (-192))) + 8), &t, 8); }
  x[9] = x[26] + x[11];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-176))), &t, 8); }
  goto L_49ba00;
L_49b9ec:;
  x[22] = x[22] + (-6);
L_49b9f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[27] = x[22];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_49b9a0;
L_49ba00:;
  x[21] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[8] = (uint64_t)t; }
  x[22] = x[27] + (4);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_49bab8;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x24ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_49bab8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[8] = 0ULL;
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x60ULL) | (((uint32_t)x[9] << 5) & 0x60ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (8))), &t, 4); }
  goto L_49ba54;
L_49ba48:;
  x[8] = x[8] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2f8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_49bab0;
L_49ba54:;
  x[9] = x[20] + x[8];
  x[10] = x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] + (8);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_49ba48;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[13] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[13]), &t, 8); }
  goto L_49ba48;
L_49bab0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (100))), &t, 4); }
L_49bab8:;
  x[8] = (uint32_t)((uint32_t)x[21] + (-32));
  x[8] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[8]; unsigned r_ = (2); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_49b9f0;
  x[9] = 0x49bae0ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x905180UL) + (x[8] << 1))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x905180UL);
  switch (x[9]) { case 0x49bae0ULL: goto L_49bae0; case 0x49bcb0ULL: goto L_49bcb0; case 0x49bef0ULL: goto L_49bef0; case 0x49c0d0ULL: goto L_49c0d0; case 0x49c3e0ULL: goto L_49c3e0; default: abort(); }  // jump table
L_49bae0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[23] = (uint64_t)t; }
  if ((uint32_t)x[23] != 0) goto L_49bafc;
  goto L_49b9f0;
L_49baec:;
  x[23] = (uint32_t)((uint32_t)x[23] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (8);
  if ((fz || fn != fv)) goto L_49b9f0;
L_49bafc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[10] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  x[1] = x[19] + (x[9] << 3);
  x[2] = x[19] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-184))), 8); x[9] = (uint64_t)t; }
  x[27] = x[9] + (x[8] << 2);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0618UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_rtpt_bEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-200))), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  x[8] = (uint32_t)(0x20000000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[26] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[26] + (8))) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = x[9] + (x[21] << 3);
  x[8] = (uint32_t)(0x22ULL);
  x[9] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (11))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_avsz3_bEv
  x[0] = x[29] + (-144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x140ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  if ((fn != fv)) goto L_49bbd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)(0x5eULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  goto L_49bbe4;
L_49bbd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 8); x[26] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49bbe4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-144))), &t, 4); }
L_49bbe4:;
  x[0] = x[29] + (-164);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-164))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49bc2c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_49baec;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[9] = (uint64_t)t; }
  x[28] = x[29] + (-128);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = x[9] + (x[21] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
L_49bc2c:;
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4998UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_nccsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-158))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_49baec;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f52e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_strgbEPNS_7CVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-200))), 8); x[10] = (uint64_t)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  goto L_49baec;
L_49bcb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[28] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_49b9f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[23] = (uint64_t)t; }
  x[22] = x[27] + (11);
  goto L_49bcd8;
L_49bcc8:;
  x[28] = (uint32_t)((uint32_t)x[28] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (8);
  if ((fz || fn != fv)) goto L_49c6b8;
L_49bcd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-5))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 1); x[10] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  x[1] = x[19] + (x[9] << 3);
  x[2] = x[19] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-3))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-184))), 8); x[9] = (uint64_t)t; }
  x[27] = x[9] + (x[8] << 2);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0618UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_rtpt_bEv
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x30ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-7))), 1); x[8] = (uint64_t)t; }
  x[0] = x[23];
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x32ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (136))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (136))) + 8), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-144);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4dc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_nclipEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x140ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  if ((fn != fv)) goto L_49bd9c;
  x[8] = (uint32_t)(0x5eULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  goto L_49bda4;
L_49bd9c:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49bda4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-144))), &t, 4); }
L_49bda4:;
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  x[0] = x[29] + (-164);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-164))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_49bde0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-1))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[11] = (uint64_t)t; }
  x[0] = x[11] + (x[8] << 3);
  x[1] = x[11] + (x[9] << 3);
  x[2] = x[11] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  goto L_49be88;
L_49bde0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_49bcc8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[27] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  x[8] = x[27] + (x[8] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-1))), 1); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  x[8] = x[27] + (x[8] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv1EPKNS_7SVECTORE
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  x[8] = x[27] + (x[8] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd78UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv2EPKNS_7SVECTORE
L_49be88:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4a0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ncctEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-158))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_49bcc8;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5314UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte14_gte_strgb3_g3EP7POLY_G3
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  goto L_49bcc8;
L_49bef0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[23] = (uint64_t)t; }
  if ((uint32_t)x[23] == 0) goto L_49b9f0;
  x[22] = x[27] + (10);
  goto L_49bf10;
L_49bf00:;
  x[23] = (uint32_t)((uint32_t)x[23] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (8);
  if ((fz || fn != fv)) goto L_49b9ec;
L_49bf10:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-5))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-3))), 1); x[10] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  x[1] = x[19] + (x[9] << 3);
  x[2] = x[19] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-208))), 8); x[26] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[21] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[26]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[26]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-184))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0x28ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[26]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 1); x[9] = (uint64_t)t; }
  x[27] = x[11] + (x[8] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = x[8] + (x[21] << 3);
  x[8] = (uint32_t)(0x2aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (11))), 1); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-144);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4dc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_nclipEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x140ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  if ((fn != fv)) goto L_49bfe8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)(0x5fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  goto L_49bff4;
L_49bfe8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 8); x[26] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49bff4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-144))), &t, 4); }
L_49bff4:;
  x[0] = x[29] + (-164);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 1); x[8] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-164))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49c04c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_49bf00;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[9] = (uint64_t)t; }
  x[28] = x[29] + (-128);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = x[9] + (x[21] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
L_49c04c:;
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4998UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_nccsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-158))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_49bf00;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f52e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_strgbEPNS_7CVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-208))), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  goto L_49bf00;
L_49c0d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[28] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_49b9f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[21] = (uint64_t)t; }
  x[22] = x[27] + (22);
  goto L_49c21c;
L_49c0e4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (26))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-14))), 2); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[3] = (uint64_t)t; }
  x[2] = x[29] + (-168);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49c884UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field19RealTimeMoveTexPolyEPK8CHARDATAiR13pointchar_tagRt
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-18))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (26))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x18ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & 0x3ULL) << 5);
  x[8] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[8] << 4));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (26))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-12))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-168))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-11))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-167))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (24))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-7))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (32))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-5))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (40))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (268))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-16))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  x[8] = x[11] + x[8] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x3fULL) | (((uint32_t)x[8] >> 4) & 0x3fULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (18))), &t, 2); }
L_49c1b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[25] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[25] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[25]), 16); v[1] = (u128)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
L_49c20c:;
  x[28] = (uint32_t)((uint32_t)x[28] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (20);
  if ((fz || fn != fv)) goto L_49c6c0;
L_49c21c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 1); x[10] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  x[1] = x[19] + (x[9] << 3);
  x[2] = x[19] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[23] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[25]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-18))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x2eULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[0] = (uint64_t)t; }
  x[27] = x[10] + (x[23] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-1))), 1); x[8] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtpsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (11))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ee0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4edcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stsxyEPi
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  x[0] = x[29] + (-144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x140ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 32;
  x[9] = x[9] >> 63;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  if ((fn != fv)) goto L_49c30c;
  x[8] = (uint32_t)(0x5eULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  goto L_49c314;
L_49c30c:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49c314;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-144))), &t, 4); }
L_49c314:;
  x[0] = x[29] + (-164);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-164))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_49c360;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_49c20c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[23] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
  goto L_49c364;
L_49c360:;
  x[0] = x[27];
L_49c364:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ee0UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4998UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_nccsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-158))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_49c20c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f52e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_strgbEPNS_7CVECTORE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-17))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1fULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_49c0e4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-16))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (16))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-10))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-17))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-18))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)((uint32_t)x[10] & 0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 20));
  x[9] = (uint32_t)((uint32_t)x[11] & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 21));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (24))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-8))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (32))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (40))), &t, 2); }
  goto L_49c1b4;
L_49c3e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[28] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_49b9f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[23] = (uint64_t)t; }
  x[22] = x[27] + (10);
  goto L_49c51c;
L_49c3f4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[1] = (uint64_t)t; }
  x[2] = x[29] + (-168);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49c884UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field19RealTimeMoveTexPolyEPK8CHARDATAiR13pointchar_tagRt
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (26))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x18ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & 0x3ULL) << 5);
  x[8] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[8] << 4));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (26))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-168))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-167))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (24))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (32))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (268))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  x[8] = x[11] + x[8] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x3fULL) | (((uint32_t)x[8] >> 4) & 0x3fULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (18))), &t, 2); }
L_49c4ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f52e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_strgbEPNS_7CVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[24]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (32))), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (x[8] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (40);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
L_49c50c:;
  x[28] = (uint32_t)((uint32_t)x[28] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (16);
  if ((fz || fn != fv)) goto L_49b9ec;
L_49c51c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (7))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[10] = (uint64_t)t; }
  x[0] = x[19] + (x[8] << 3);
  x[1] = x[19] + (x[9] << 3);
  x[2] = x[19] + (x[10] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv3EPKNS_7SVECTORES2_S2_
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0650UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_rtptEv
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x24ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (9))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[24] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[10] = (uint64_t)t; }
  x[0] = x[23];
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x26ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[1] = (uint64_t)t; }
  x[27] = x[10] + (x[21] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11_gte_stsxy3EPiS0_S0_
  x[0] = x[29] + (-160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f50ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stflgEPi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_avsz3Ev
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (11))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ee0UL)), 8); x[9] = (uint64_t)t; }
  x[0] = x[29] + (-144);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (3))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stotzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x140ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12_gte_nclip_bEv
  { int32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 32;
  x[9] = x[9] >> 63;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  if ((fn != fv)) goto L_49c5f4;
  x[8] = (uint32_t)(0x5eULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-144))), &t, 4); }
  goto L_49c5fc;
L_49c5f4:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_49c5fc;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-144))), &t, 4); }
L_49c5fc:;
  x[0] = x[29] + (-164);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f51d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_stopzEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-164))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_49c614;
  x[0] = x[27];
  goto L_49c64c;
L_49c614:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_49c50c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[21] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-126))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-124))), &t, 2); }
L_49c64c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efd40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_ldv0EPKNS_7SVECTORE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ee0UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efe64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10_gte_ldrgbEPKNS_7CVECTORE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f4998UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9_gte_nccsEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-158))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_49c50c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-5))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_49c3f4;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (-4))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (16))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-5))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (-6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)((uint32_t)x[10] & 0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 20));
  x[9] = (uint32_t)((uint32_t)x[11] & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 21));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (24))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (32))), &t, 2); }
  goto L_49c4ac;
L_49c6b8:;
  x[22] = x[22] + (-7);
  goto L_49b9f0;
L_49c6c0:;
  x[22] = x[22] + (-18);
  goto L_49b9f0;
L_49c6c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (198))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4220UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  x[8] = x[8] << 1;
  x[10] = x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 2); }
  goto L_49c800;
L_49c6f8:;
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (152))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (168))), 8); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  x[9] = (uint32_t)(0xffffffffc3000000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[3] = lift_vsplat(e, 2); }
  v[4] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = lift_vf(2, v[1], v[2], 2);
  v[1] = lift_vf(1, v[1], v[3], 2);
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_49c7fc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x43000000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_49c7fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[2] = (u128)t; }
  x[9] = (uint32_t)(0xffffffffc3000000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  v[4] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = (u128)(uint32_t)(v[1] >> (32 * 1));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_49c7fc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x43000000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[10]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[4] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_49c7fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[21] = (uint64_t)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[2] >> (32 * 0)) << 32);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (224))), 16); v[3] = (u128)t; }
  { u128 a_ = v[2], d_ = v[2], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (31 >= 64 ? 0 : e >> 31); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[2] = r_; }  // usra
  v[0] = lift_vf(3, v[1], v[0], 2);
  v[1] = lift_vshift(v[2], 2, 32, 2, 1);  // sshr
  { u128 t = (u128)(v[3]); memcpy((void *)((x[29] + (-144))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-136))), 4); x[8] = (uint64_t)t; }
  v[1] = lift_vf1(0, v[1], 2);
  v[0] = lift_vf(3, v[0], v[1], 2);
  v[1] = lift_vf1(0, v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1000));
  v[1] = lift_vf1(2, v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-144))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-136))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x47800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_49c7f4;
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (240))), 16); v[0] = (u128)t; }
  goto L_49b7f8;
L_49c7f4:;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_49c830;
L_49c7fc:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
L_49c800:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_49c880;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (448);
  return lift_x01{x[0], x[1]};
L_49c830:;
  v[1] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  v[1] = lift_vf1(0, v[1], 2);
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 2; ++k) r |= (u128)e << (32 * k); v[2] = r; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[21] = (uint64_t)t; }
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf1(2, v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-144))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (240))), 8); v[1] = (u128)t; }
  v[1] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  v[1] = lift_vf1(0, v[1], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf1(2, v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-160))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (248))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-152))), &t, 4); }
  goto L_49b7fc;
L_49c880:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_49b738(0x49b738UL, (void *)&asm_49b738);
