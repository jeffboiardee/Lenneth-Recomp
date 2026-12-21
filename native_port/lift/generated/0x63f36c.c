#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi @ 0x53f36c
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

static lift_x01 asm_53f36c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  if (x[0] == 0) goto L_53f720;
  x[21] = x[5];
  if (x[5] == 0) goto L_53f720;
  x[20] = (uint32_t)((uint32_t)x[6]);
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[25] = (uint32_t)((uint32_t)x[3]);
  x[23] = (uint32_t)((uint32_t)x[2]);
  x[24] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[8] + (512));
  x[8] = (uint32_t)((uint32_t)x[8] + (1535));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[9] + (512));
  x[9] = (uint32_t)((uint32_t)x[9] + (1535));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[13] + (512));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[13]));
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[14] + (512));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 10));
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[14]));
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[15] >> 10));
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_53f448;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_53f720;
L_53f448:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53f458;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53f720;
L_53f458:;
  x[11] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[11] >> 10));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 10));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_53f470;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_53f720;
L_53f470:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53f480;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53f720;
L_53f480:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0x30ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53f4d4;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53f508;
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f538;
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (12))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
  x[8] = (uint32_t)(0x1cULL);
  goto L_53f55c;
L_53f4d4:;
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 4); }
  x[8] = (uint32_t)(0xcULL);
  goto L_53f55c;
L_53f508:;
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[12] = (uint32_t)((uint32_t)x[9] + (-1));
  x[9] = (uint32_t)((uint32_t)x[11] << 16);
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 4); }
  goto L_53f558;
L_53f538:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_53f558:;
  x[8] = (uint32_t)(0x24ULL);
L_53f55c:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (x[8] << 0))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52760UL)), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52762UL)), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52764UL)), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52766UL)), 2); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (5))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[9] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[12]);
  x[16] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[13]);
  if ((uint32_t)x[16] == 0) goto L_53f5a8;
  x[11] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
L_53f5a8:;
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0xfcULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[12] = (uint64_t)r; }
  if (fz) goto L_53f5e8;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53f600;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f63c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[22] & 0x3ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[12] = (uint64_t)t; }
  x[14] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6528))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  goto L_53f61c;
L_53f5e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[12] = (uint64_t)t; }
  goto L_53f61c;
L_53f600:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[22] & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[12] = (uint64_t)t; }
  x[13] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6512))), 2); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13]);
L_53f61c:;
  x[13] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6448))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_53f650;
  x[14] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[15] = (uint64_t)t; }
  if ((((uint32_t)x[15] >> 0) & 1) == 0) goto L_53f66c;
  goto L_53f674;
L_53f63c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6448))), 2); x[13] = (uint64_t)t; }
L_53f650:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[15] = (uint64_t)t; }
  x[14] = x[12] + (x[14] << 5);
  x[14] = x[14] + (x[15] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (5424))), 2); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[15] = (uint64_t)t; }
  if ((((uint32_t)x[15] >> 0) & 1) != 0) goto L_53f674;
L_53f66c:;
  x[15] = (uint32_t)(0x2c000000ULL);
  goto L_53f694;
L_53f674:;
  x[15] = (x[15] >> 1) & 0x3ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x912a40UL) + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0x9fULL);
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[16]);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[15]);
  x[15] = (uint32_t)(0x2e000000ULL);
L_53f694:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[20]);
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 48) << 8);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[9] = (uint32_t)((uint32_t)x[16] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[13] << 16));
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  x[9] = (uint32_t)((uint32_t)x[10] + (-1));
  x[10] = (uint32_t)((uint32_t)x[11] + (-256));
  x[8] = (uint32_t)((uint32_t)x[8] + (-257));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1384))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[12] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
L_53f720:;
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


static lift_fn_register lift_reg_asm_53f36c(0x53f36cUL, (void *)&asm_53f36c);
