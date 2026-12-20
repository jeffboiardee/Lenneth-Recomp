#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field14OrbPowerEffectEP10ACTIONDATA @ 0x4994b0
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

static lift_x01 asm_4994b0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[22] = x[0];
  x[0] = (uint32_t)(0x18aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_49952c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (24))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x88ULL);
  x[1] = (uint32_t)(0xbaULL);
  x[2] = (uint32_t)(0x155ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfff8ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0xeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (39))), &t, 1); }
L_49952c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[24] = (uint64_t)t; }
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4997b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_49956c;
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 4); }
L_49956c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (92))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (84))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (100))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (116))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 4); }
  x[9] = x[12] & 0xfffffffffffffffcULL;
  x[13] = (uint32_t)(0xff00ULL);
  x[14] = (uint32_t)(0x12ULL);
  x[10] = (uint32_t)(0x43000000ULL);
  x[9] = x[9] | 0x1ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[21] + (36))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[21]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904fd8UL)), 8); v[1] = (u128)t; }
  x[16] = (uint32_t)(0x120ULL);
  v[0] = (u128)0x0ULL;
  x[8] = (uint32_t)(0x1ULL);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (44))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[12] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[3] = (u128)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[12] + (64))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[16] = (u128)t; }
  x[14] = x[23] + x[9] * x[13];
  { u128 t = (u128)(v[5]); memcpy((void *)(((x[12] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[12] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[12] + (112))), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)((x[12]) + 0), &t, 16); }
  { u128 t = (u128)(v[16]); memcpy((void *)((x[12]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[12] + (32))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (2184))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0x430a0000ULL);
  x[9] = (x[9] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (2184))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025c8UL)), 8); v[2] = (u128)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[14] + (2184))), &t, 8); }
  x[12] = (uint32_t)(0x122ULL);
  x[14] = (uint32_t)(0x43800000ULL);
  x[15] = x[9] + (128);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (36))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[3] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (44))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (60))), &t, 4); }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (104))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[4] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[10] = (uint64_t)(int64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (144))), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[9] + (176))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[7] = (u128)t; }
  x[11] = x[23] + x[10] * x[13];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (128))), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)((x[9] + (160))), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[9] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((x[9] + (192))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[9] + (224))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (128))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[9] + (128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[12] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x905010UL)), 16); v[0] = (u128)t; }
  x[13] = (uint32_t)(0x43c50000ULL);
  x[15] = (x[15] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  x[12] = x[9] + (256);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[11] + (2184))), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (28))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (52))), &t, 4); }
  x[14] = (uint32_t)(0x124ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (20))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[21] + (44))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (320))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (336))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[9] + (336))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (368))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[9] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((x[9] + (256))) + 0), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[9] + (256))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (256))), 8); x[13] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (256))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[13] = (uint64_t)t; }
  x[8] = x[9] + (384);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (2184))), &t, 8); }
  goto L_499af4;
L_4997b0:;
  x[8] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x12800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 4); }
  x[8] = (uint32_t)(0xff00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (92))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (84))), &t, 8); }
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (100))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (116))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_49981c;
  x[25] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] != 0) goto L_499aac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 4); }
  if (fz) goto L_499a80;
  x[25] = (uint32_t)(0ULL);
  goto L_499aac;
L_49981c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 4); }
  if (!fz) goto L_49984c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (38))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[22] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[22] + (16))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (38))), &t, 1); }
L_49984c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904fe0UL)), 16); v[2] = (u128)t; }
  x[9] = (uint32_t)(0x43000000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[12] = (uint32_t)(0x140ULL);
  v[0] = (u128)0x0ULL;
  x[25] = (uint32_t)(0x1ULL);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[21] + (36))), &t, 16); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[4] = (u128)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[11] = (uint64_t)(int64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[3] = (u128)t; }
  x[10] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[13] + (64))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[7] = (u128)t; }
  x[11] = x[23] + x[11] * x[10];
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[13] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[13] + (112))), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[13] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((x[13] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[13]) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)((x[13]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x142ULL);
  x[2] = (uint32_t)(0xffffffULL);
  x[3] = (uint32_t)(0xffULL);
  x[12] = (x[12] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x43800000ULL);
  x[1] = x[20];
  x[13] = (x[13] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (2184))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x905000UL)), 16); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025c8UL)), 8); v[4] = (u128)t; }
  x[13] = x[11] + (128);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904ff0UL)), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (68))), &t, 4); }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[21] + (36))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[6] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[21] + (20))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[1] = (u128)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)(int64_t)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[11] + (192))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[16] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[17] = (u128)t; }
  x[8] = x[23] + x[8] * x[10];
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[11] + (208))) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((x[11] + (208))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (240))), &t, 16); }
  { u128 t = (u128)(v[16]); memcpy((void *)(((x[11] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[17]); memcpy((void *)(((x[11] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[11] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((x[11] + (160))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2184))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (128))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904fc8UL)), 8); v[1] = (u128)t; }
  x[14] = (uint32_t)(0x43c50000ULL);
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2184))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x904fd0UL)), 8); v[2] = (u128)t; }
  x[10] = (uint32_t)(0x430a0000ULL);
  x[13] = (x[13] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[8] + (2184))), &t, 8); }
  x[13] = x[11] + (256);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (36))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (104))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (64))) + 16), 16); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x144ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (20))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (44))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (96))) + 16), 16); v[4] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (320))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[7] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[11] + (352))) + 0), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[11] + (352))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (336))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((x[11] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((x[11] + (256))) + 0), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((x[11] + (256))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2184))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (256))), 8); x[10] = (uint64_t)t; }
  x[0] = x[8] + (2184);
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (256))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2184))), 8); x[9] = (uint64_t)t; }
  x[10] = x[11] + (384);
  v[2] = (u128)(uint64_t)((uint32_t)x[14]);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[20]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[8] + (2184))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb5ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimTileFPPmRPhjffffi
  goto L_499aac;
L_499a80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c9420UL)), 8); v[0] = (u128)t; }
  x[0] = (uint32_t)(0x2bULL);
  x[1] = (uint32_t)(0xbaULL);
  x[2] = (uint32_t)(0x155ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[22] + (16))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (38))), &t, 1); }
L_499aac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (24))), &t, 4); }
  if (!fz) goto L_499ad8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8ddf70UL)), 8); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (39))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[22] + (16))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (39))), &t, 1); }
L_499ad8:;
  if ((uint32_t)x[25] == 0) goto L_499ba8;
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = x[23] + x[10] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2184))), 8); x[12] = (uint64_t)t; }
L_499af4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[10] = x[23] + x[10] * x[11];
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[12] = (x[12] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (2184))), 8); x[12] = (uint64_t)t; }
  x[13] = x[9] + (32);
  x[9] = (x[9] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (2184))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3208UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xf4ULL);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (11))), &t, 1); }
  x[9] = x[10] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (16))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[23] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2248))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2248))), 8); x[11] = (uint64_t)t; }
  x[13] = x[10] + (32);
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (2248))), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1358UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (11))), &t, 1); }
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (16))), &t, 16); }
L_499ba8:;
  x[0] = (uint32_t)((uint32_t)x[19]);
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
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4994b0(0x4994b0UL, (void *)&asm_4994b0);
