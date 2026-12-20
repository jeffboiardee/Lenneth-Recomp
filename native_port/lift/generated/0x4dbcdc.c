#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x3dbcdc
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

static lift_x01 asm_3dbcdc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0128UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (34))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  if (x[0] == 0) goto L_3e33b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f28UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac48b8UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 0), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (8))) + 0), 4); v[9] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (8))) + 4), 4); v[2] = (u128)t; }
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[11] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) { double a = lift_f32(v[10]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  if (fz) { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  if (fz) { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  v[11] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[12] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[9] = 0x3dbdacULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e90e6UL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[19] = x[0];
  v[8] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[12] = (uint64_t)&LIFT_DATA_AT(0x8e90e6UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  switch (x[9]) { case 0x3dbdacULL: goto L_3dbdac; case 0x3dbdb0ULL: goto L_3dbdb0; case 0x3dbdb4ULL: goto L_3dbdb4; case 0x3dbdb8ULL: goto L_3dbdb8; case 0x3dbdbcULL: goto L_3dbdbc; case 0x3dbdc0ULL: goto L_3dbdc0; case 0x3dbdd0ULL: goto L_3dbdd0; case 0x3dbdd4ULL: goto L_3dbdd4; case 0x3dbddcULL: goto L_3dbddc; case 0x3dbde8ULL: goto L_3dbde8; case 0x3dbe18ULL: goto L_3dbe18; case 0x3dbe24ULL: goto L_3dbe24; case 0x3dbe6cULL: goto L_3dbe6c; case 0x3dbe94ULL: goto L_3dbe94; case 0x3dbea8ULL: goto L_3dbea8; case 0x3dbebcULL: goto L_3dbebc; case 0x3dbef8ULL: goto L_3dbef8; case 0x3dbf14ULL: goto L_3dbf14; case 0x3dbf38ULL: goto L_3dbf38; case 0x3dbf3cULL: goto L_3dbf3c; case 0x3dbf90ULL: goto L_3dbf90; case 0x3dbfbcULL: goto L_3dbfbc; case 0x3dc008ULL: goto L_3dc008; case 0x3dc044ULL: goto L_3dc044; case 0x3dc048ULL: goto L_3dc048; case 0x3dc054ULL: goto L_3dc054; case 0x3dc05cULL: goto L_3dc05c; case 0x3dc0fcULL: goto L_3dc0fc; case 0x3dc100ULL: goto L_3dc100; case 0x3dc110ULL: goto L_3dc110; case 0x3dc188ULL: goto L_3dc188; case 0x3dc194ULL: goto L_3dc194; default: abort(); }  // jump table
L_3dbdac:;
  x[24] = (uint32_t)(0x11cULL);
L_3dbdb0:;
  x[25] = (uint64_t)&LIFT_DATA_AT(0x8e9000UL);
L_3dbdb4:;
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x800000ULL);
L_3dbdb8:;
  x[25] = x[25] + (1626);
L_3dbdbc:;
  goto L_3dbe40;
L_3dbdc0:;
  x[24] = (uint32_t)(0x11cULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x800000ULL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8e92baUL);
L_3dbdd0:;
  goto L_3df628;
L_3dbdd4:;
  x[26] = (uint32_t)(0x11cULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x8e9000UL);
L_3dbddc:;
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xffff0000ULL) | 0x800000ULL);
  x[24] = x[24] + (234);
  goto L_3e1400;
L_3dbde8:;
  x[24] = (uint32_t)(0x11cULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x800000ULL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x8e948aUL);
  goto L_3dd8a8;
L_3dbdfc:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
L_3dbe00:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
L_3dbe18:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x4ULL);
L_3dbe20:;
  x[1] = (uint32_t)(0x11cULL);
L_3dbe24:;
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x4ULL);
L_3dbe2c:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
L_3dbe34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(0xfffffffffffffffcULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[19] = (uint64_t)r; }
  if (fz) goto L_3e33b0;
L_3dbe40:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3dbe34;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3dbe80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (33))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  if ((uint32_t)x[10] == 0) goto L_3dbe68;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
L_3dbe68:;
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x1ULL);
L_3dbe6c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9]);
L_3dbe80:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3dcca8;
  x[9] = 0x3dbe34ULL;
L_3dbe94:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[8] << 1))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x3dbe34ULL: goto L_3dbe34; case 0x3dbea0ULL: goto L_3dbea0; case 0x3dbeacULL: goto L_3dbeac; case 0x3dbec4ULL: goto L_3dbec4; case 0x3dbf70ULL: goto L_3dbf70; case 0x3dbfdcULL: goto L_3dbfdc; case 0x3dc0a4ULL: goto L_3dc0a4; case 0x3dc100ULL: goto L_3dc100; case 0x3dc124ULL: goto L_3dc124; case 0x3dc26cULL: goto L_3dc26c; case 0x3dc380ULL: goto L_3dc380; case 0x3dc3ccULL: goto L_3dc3cc; case 0x3dc43cULL: goto L_3dc43c; case 0x3dc448ULL: goto L_3dc448; case 0x3dc4f4ULL: goto L_3dc4f4; case 0x3dc640ULL: goto L_3dc640; case 0x3dc6b4ULL: goto L_3dc6b4; case 0x3dc708ULL: goto L_3dc708; case 0x3dc714ULL: goto L_3dc714; case 0x3dc748ULL: goto L_3dc748; case 0x3dc754ULL: goto L_3dc754; case 0x3dc7e4ULL: goto L_3dc7e4; case 0x3dc898ULL: goto L_3dc898; case 0x3dc9a8ULL: goto L_3dc9a8; case 0x3dca5cULL: goto L_3dca5c; case 0x3dcae4ULL: goto L_3dcae4; case 0x3dcb74ULL: goto L_3dcb74; case 0x3dcc28ULL: goto L_3dcc28; case 0x3dcc68ULL: goto L_3dcc68; case 0x3dccf0ULL: goto L_3dccf0; case 0x3dcd08ULL: goto L_3dcd08; case 0x3dcd6cULL: goto L_3dcd6c; case 0x3dcdf4ULL: goto L_3dcdf4; case 0x3dcec0ULL: goto L_3dcec0; case 0x3dcfacULL: goto L_3dcfac; default: abort(); }  // jump table
L_3dbea0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e57a4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e57a4
L_3dbea8:;
  goto L_3dbe34;
L_3dbeac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3dbebc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3dbebc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  goto L_3dcc9c;
L_3dbec4:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
L_3dbef8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[3] = (v[3] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[0] = lift_vf1(0, v[0], 2);
  v[1] = lift_vf1(0, v[1], 2);
L_3dbf14:;
  v[2] = lift_vf1(0, v[2], 2);
  v[3] = lift_vf1(0, v[3], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (36))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dcd30;
L_3dbf38:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
L_3dbf3c:;
  goto L_3dcd48;
L_3dbf70:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dcd5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
L_3dbf90:;
  goto L_3dcd8c;
L_3dbfbc:;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
L_3dbfdc:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (20))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (36))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (52))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (68))), 16); v[3] = (u128)t; }
  { u128 t = (v[0] >> 64) | (v[0] << 64); v[0] = t; }
  { u128 t = (v[1] >> 64) | (v[1] << 64); v[1] = t; }
L_3dc008:;
  { u128 t = (v[2] >> 64) | (v[2] << 64); v[2] = t; }
  { u128 t = (v[3] >> 64) | (v[3] << 64); v[3] = t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[0]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[0] + (40))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[0] + (60))), &t, 16); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4b58UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4b58
  goto L_3dbe34;
L_3dc044:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (4))), &t, 8); }
L_3dc048:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (36))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (52))), &t, 8); }
L_3dc054:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
L_3dc05c:;
  if ((uint32_t)x[8] == 0) goto L_3dce6c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dce84;
L_3dc0a4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
L_3dc0fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
L_3dc100:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  v[16] = (u128)(uint64_t)((uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
L_3dc110:;
  v[17] = (u128)(uint64_t)((uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[18] = (u128)(uint64_t)((uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  v[19] = (u128)(uint64_t)((uint32_t)x[11]);
L_3dc124:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[7] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[16] = (v[16] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[17] = (v[17] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[18] = (v[18] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[19] = (v[19] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  v[0] = lift_vf1(0, v[16], 2);
  v[1] = lift_vf1(0, v[17], 2);
  v[2] = lift_vf1(0, v[18], 2);
  v[3] = lift_vf1(0, v[19], 2);
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 4), &t, 4); }
L_3dc188:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (48))), &t, 8); }
L_3dc194:;
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (68))), &t, 8); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e381cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e381c
  goto L_3dbe34;
L_3dc26c:;
  v[1] = lift_vf1(0, v[7], 2);
  v[2] = lift_vf1(0, v[16], 2);
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (68))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd024;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd068;
L_3dc318:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3dbe34;
L_3dc380:;
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[3] = (v[3] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[0] = lift_vf1(0, v[0], 2);
  v[1] = lift_vf1(0, v[1], 2);
  v[2] = lift_vf1(0, v[2], 2);
  v[3] = lift_vf1(0, v[3], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (36))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dd080;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd098;
L_3dc3cc:;
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
L_3dc43c:;
  v[16] = (u128)(uint64_t)((uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  v[17] = (u128)(uint64_t)((uint32_t)x[9]);
L_3dc448:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[18] = (u128)(uint64_t)((uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[10] = (uint32_t)(int32_t)t; }
  v[19] = (u128)(uint64_t)((uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (53))), 1); v[7] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[16] = (v[16] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[17] = (v[17] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[18] = (v[18] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[19] = (v[19] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  v[0] = lift_vf1(0, v[16], 2);
  v[1] = lift_vf1(0, v[17], 2);
  v[2] = lift_vf1(0, v[18], 2);
  v[3] = lift_vf1(0, v[19], 2);
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (68))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (96))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd0ac;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd0f0;
L_3dc4f4:;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dd10c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3dd13c;
L_3dc640:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[12] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[13] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[12] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[20]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (28))), &t, 8); }
L_3dc6b4:;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[0] + (68))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd39c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd3e0;
L_3dc708:;
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_3dc714:;
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  v[6] = (u128)(uint64_t)((uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
L_3dc748:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[10] = (uint32_t)(int32_t)t; }
L_3dc754:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[7] = (u128)(uint64_t)((uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  v[16] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[6] = (v[6] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[7] = (v[7] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[16] = (v[16] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  v[0] = lift_vf1(0, v[6], 2);
  v[1] = lift_vf1(0, v[7], 2);
  v[2] = lift_vf1(0, v[16], 2);
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (48))), &t, 8); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e33f0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e33f0
  goto L_3dbe34;
L_3dc7e4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[3] = (v[3] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[0] = lift_vf1(0, v[0], 2);
  v[1] = lift_vf1(0, v[1], 2);
  v[2] = lift_vf1(0, v[2], 2);
  v[3] = lift_vf1(0, v[3], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (36))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dd3f8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3dd428;
L_3dc898:;
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dd570;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd588;
L_3dc9a8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = x[28] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[9] = (uint64_t)t; }
  x[11] = x[10];
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ecce8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10BuffersSetEj
  goto L_3dbe34;
L_3dca5c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[0] = lift_vf1(0, v[0], 2);
  v[1] = lift_vf1(0, v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dd5c8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd5e0;
L_3dcae4:;
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  x[1] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3c78UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3c78
  goto L_3dbe34;
L_3dcb74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 8), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[0] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[0] + (68))), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[0] + (96))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd72c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd770;
L_3dcc28:;
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[9] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 2);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ffffff8ULL);
L_3dcc68:;
  x[10] = (uint32_t)(-(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  x[9] = (uint32_t)(-((uint32_t)x[11] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (22))), &t, 2); }
  if (!fz) goto L_3dc318;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (26))), &t, 1); }
L_3dcc9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  goto L_3dcccc;
L_3dcca8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3dbe34;
  goto L_3e33b0;
L_3dcccc:;
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3dbe34;
L_3dccf0:;
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
L_3dcd08:;
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  goto L_3dbe34;
L_3dcd30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dcd48:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dcec4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dcedc;
L_3dcd5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
L_3dcd6c:;
  x[11] = x[11] + (12);
  x[12] = x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (3))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3dcd8c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[26] = (uint64_t)t; }
  x[1] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[26] >> 8);
  x[10] = (uint32_t)((uint32_t)x[26] >> 16);
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)((uint32_t)x[26] >> 24);
  x[1] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
L_3dcdf4:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  goto L_3dbe34;
L_3dce6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dce84:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dcef0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dcf08;
L_3dcec0:;
  goto L_3dcf34;
L_3dcec4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dcedc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dcf48;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dcf60;
L_3dcef0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dcf08:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dcf74;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dcf8c;
L_3dcf34:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dcfb4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dcfcc;
L_3dcf48:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dcf60:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dcfe8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd000;
L_3dcf74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dcf8c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3dbdfc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
L_3dcfac:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  goto L_3dbe00;
L_3dcfb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dcfcc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
  goto L_3dd6c4;
L_3dcfe8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd000:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x2ULL);
  goto L_3dbe20;
L_3dd024:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd068:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd158;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3dd1e0;
L_3dd080:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd098:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd1f0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd208;
L_3dd0ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd0f0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd21c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3dd2e4;
L_3dd10c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3dd13c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3dbe2c;
L_3dd158:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd1e0:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3690UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3690
  goto L_3dbe34;
L_3dd1f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd208:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd2f4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd30c;
L_3dd21c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd2e4:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3aecUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3aec
  goto L_3dbe34;
L_3dd2f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd30c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd320;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd338;
L_3dd320:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd338:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3dbe18;
L_3dd39c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd3e0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd4d8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3dd560;
L_3dd3f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3dd428:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x4ULL);
  goto L_3dd6d8;
L_3dd4d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd560:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4170UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4170
  goto L_3dbe34;
L_3dd570:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd588:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd5f4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd60c;
L_3dd5c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd5e0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd64c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd664;
L_3dd5f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd60c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd694;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dd6ac;
L_3dd64c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd664:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3dbe2c;
L_3dd694:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd6ac:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
L_3dd6c4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x3ULL);
L_3dd6d8:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3db254UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15subGuMDrawArrayiiiPKvS0_
  goto L_3dbe34;
L_3dd72c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd770:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dd78c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3dd854;
L_3dd78c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (77))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dd854:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4558UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4558
  goto L_3dbe34;
L_3dd864:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
L_3dd868:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
L_3dd880:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x4ULL);
L_3dd888:;
  x[1] = (uint32_t)(0x11cULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
L_3dd890:;
  x[2] = (uint32_t)(0x4ULL);
L_3dd894:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
L_3dd89c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(0xfffffffffffffffcULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[19] = (uint64_t)r; }
  if (fz) goto L_3e33b0;
L_3dd8a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3dd89c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3dd8e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (33))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  if ((uint32_t)x[10] == 0) goto L_3dd8d0;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
L_3dd8d0:;
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9]);
L_3dd8e8:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3dea14;
  x[9] = 0x3dd89cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[8] << 1))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x3dd89cULL: goto L_3dd89c; case 0x3dd908ULL: goto L_3dd908; case 0x3dd914ULL: goto L_3dd914; case 0x3dd92cULL: goto L_3dd92c; case 0x3dd9d8ULL: goto L_3dd9d8; case 0x3dda44ULL: goto L_3dda44; case 0x3ddb0cULL: goto L_3ddb0c; case 0x3ddb68ULL: goto L_3ddb68; case 0x3ddb8cULL: goto L_3ddb8c; case 0x3ddcd4ULL: goto L_3ddcd4; case 0x3ddde8ULL: goto L_3ddde8; case 0x3dde34ULL: goto L_3dde34; case 0x3ddea4ULL: goto L_3ddea4; case 0x3ddeb0ULL: goto L_3ddeb0; case 0x3ddf5cULL: goto L_3ddf5c; case 0x3de0a8ULL: goto L_3de0a8; case 0x3de11cULL: goto L_3de11c; case 0x3de170ULL: goto L_3de170; case 0x3de17cULL: goto L_3de17c; case 0x3de1b0ULL: goto L_3de1b0; case 0x3de1bcULL: goto L_3de1bc; case 0x3de24cULL: goto L_3de24c; case 0x3de300ULL: goto L_3de300; case 0x3de410ULL: goto L_3de410; case 0x3de4c4ULL: goto L_3de4c4; case 0x3de54cULL: goto L_3de54c; case 0x3de5dcULL: goto L_3de5dc; case 0x3de690ULL: goto L_3de690; case 0x3de6d0ULL: goto L_3de6d0; case 0x3de758ULL: goto L_3de758; case 0x3de770ULL: goto L_3de770; case 0x3de7d4ULL: goto L_3de7d4; case 0x3de85cULL: goto L_3de85c; case 0x3de928ULL: goto L_3de928; case 0x3dea14ULL: goto L_3dea14; default: abort(); }  // jump table
L_3dd908:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e57a4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e57a4
  goto L_3dd89c;
L_3dd914:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3dd924;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3dd924:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  goto L_3dea08;
L_3dd92c:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dea9c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3deab4;
L_3dd9d8:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3deac8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3deaf8;
L_3dda44:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 4), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 4), 4); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 8); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[11])));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[12])));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4b58UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4b58
  goto L_3dd89c;
L_3ddb0c:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 4), 4); v[7] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[11])));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[12])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3debd8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3debf0;
L_3ddb68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3dea24;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3dea24;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  goto L_3dde98;
L_3ddb8c:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[20] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[21] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[22] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[23] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[20] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[20] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[22] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[22] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[23] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[23] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[20] = lift_fbits((float)((int32_t)(uint64_t)(v[20] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[22] = lift_fbits((float)((int32_t)(uint64_t)(v[22] & 0xffffffffULL)));
  v[23] = lift_fbits((float)((int32_t)(uint64_t)(v[23] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[20])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[21])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[22])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[23])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e381cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e381c
  goto L_3dd89c;
L_3ddcd4:;
  x[0] = (uint32_t)(0x54ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ded90;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dedd4;
L_3ddde8:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[5] = (u128)t; }
  x[21] = x[0];
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dec04;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dec1c;
L_3dde34:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] >> 12);
  x[10] = (uint32_t)((uint32_t)x[8] >> 7);
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[8] = (uint32_t)(-((uint32_t)x[8] << 3));
  x[12] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3ffffff8ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  x[14] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  x[10] = (uint32_t)(-(uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 2); }
  if (fz) goto L_3dea00;
L_3dde84:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
L_3dde98:;
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3dd89c;
L_3ddea4:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e52d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e52d8
  goto L_3dd89c;
L_3ddeb0:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dedec;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dee04;
L_3ddf5c:;
  x[0] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[20] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[21] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); v[22] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); v[23] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (53))), 1); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[20] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[20] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[22] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[22] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[23] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[23] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[20] = lift_fbits((float)((int32_t)(uint64_t)(v[20] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[22] = lift_fbits((float)((int32_t)(uint64_t)(v[22] & 0xffffffffULL)));
  v[23] = lift_fbits((float)((int32_t)(uint64_t)(v[23] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[20])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[21])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[22])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[23])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dee18;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dee5c;
L_3de0a8:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3dee78;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3deea8;
L_3de11c:;
  x[0] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 4), 4); v[5] = (u128)t; }
  x[1] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  v[6] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[7] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3ef4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3ef4
  goto L_3dd89c;
L_3de170:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e51fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e51fc
  goto L_3dd89c;
L_3de17c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[9] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6a10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9moveImageEPK8PS1_RECTii
  goto L_3dd89c;
L_3de1b0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e5f6cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e5f6c
  goto L_3dd89c;
L_3de1bc:;
  x[0] = (uint32_t)(0x24ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df0c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3df0f0;
L_3de24c:;
  x[0] = (uint32_t)(0x54ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[10] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (28))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df108;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df14c;
L_3de300:;
  x[0] = (uint32_t)(0x3cULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e33f0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e33f0
  goto L_3dd89c;
L_3de410:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df164;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3df194;
L_3de4c4:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df2dc;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df2f4;
L_3de54c:;
  x[0] = (uint32_t)(0x24ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df1b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3df1e0;
L_3de5dc:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df1fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3df22c;
L_3de690:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3190UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = x[28] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[9] = (uint64_t)t; }
  x[11] = x[10];
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ecce8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10BuffersSetEj
  goto L_3dd89c;
L_3de6d0:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df308;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df320;
L_3de758:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 4); }
  goto L_3dd89c;
L_3de770:;
  x[0] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3df334;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df34c;
L_3de7d4:;
  x[0] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  x[1] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3c78UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3c78
  goto L_3dd89c;
L_3de85c:;
  x[0] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 4), 4); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 8); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[11])));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[12])));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (84))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df498;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df4dc;
L_3de928:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] & 0x3ULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dea44;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x3fffULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[9] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 2);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ffffff8ULL);
  x[10] = (uint32_t)(-(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  x[9] = (uint32_t)(-((uint32_t)x[11] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (22))), &t, 2); }
  if (!fz) goto L_3dde84;
L_3dea00:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (26))), &t, 1); }
L_3dea08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  goto L_3dea38;
L_3dea14:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3dd89c;
  goto L_3e33b0;
L_3dea24:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
L_3dea38:;
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3dd89c;
L_3dea44:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x3fffULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  goto L_3dd89c;
L_3dea9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3deab4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dec30;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dec48;
L_3deac8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3deaf8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[26] = (uint64_t)t; }
  x[1] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[26] >> 8);
  x[10] = (uint32_t)((uint32_t)x[26] >> 16);
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)((uint32_t)x[26] >> 24);
  x[1] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  goto L_3dd89c;
L_3debd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3debf0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dec5c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3dec74;
L_3dec04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dec1c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dec88;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3deca0;
L_3dec30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dec48:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3decb4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3deccc;
L_3dec5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dec74:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3dece0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3decf8;
L_3dec88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3deca0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ded20;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3ded38;
L_3decb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3deccc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3ded54;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3ded6c;
L_3dece0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3decf8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3dd864;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  goto L_3dd868;
L_3ded20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3ded38:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
  goto L_3df430;
L_3ded54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3ded6c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x2ULL);
  goto L_3dd888;
L_3ded90:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dedd4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3deec4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3def4c;
L_3dedec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dee04:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3def5c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3def74;
L_3dee18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3dee5c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3def88;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3df050;
L_3dee78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3deea8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3dd894;
L_3deec4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3def4c:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3690UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3690
  goto L_3dd89c;
L_3def5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3def74:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df060;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df078;
L_3def88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df050:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3aecUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3aec
  goto L_3dd89c;
L_3df060:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df078:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df08c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df0a4;
L_3df08c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df0a4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3dd880;
L_3df0c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3df0f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x3ULL);
  goto L_3df440;
L_3df108:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df14c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df244;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3df2cc;
L_3df164:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3df194:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x4ULL);
  goto L_3df444;
L_3df1b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3df1e0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  goto L_3dd894;
L_3df1fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3df22c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x2ULL);
  goto L_3dd890;
L_3df244:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df2cc:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4170UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4170
  goto L_3dd89c;
L_3df2dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df2f4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df360;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df378;
L_3df308:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df320:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df38c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df3a4;
L_3df334:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df34c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df3b8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df3d0;
L_3df360:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df378:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df400;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df418;
L_3df38c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df3a4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df450;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df468;
L_3df3b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df3d0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3dd894;
L_3df400:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df418:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
L_3df430:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
L_3df440:;
  x[2] = (uint32_t)(0x3ULL);
L_3df444:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3db254UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15subGuMDrawArrayiiiPKvS0_
  goto L_3dd89c;
L_3df450:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df468:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x3ULL);
  goto L_3dd894;
L_3df498:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df4dc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df4f8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3df5c0;
L_3df4f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (77))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df5c0:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4558UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4558
  goto L_3dd89c;
L_3df5d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3df5e8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
L_3df600:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x4ULL);
L_3df608:;
  x[1] = (uint32_t)(0x11cULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
L_3df610:;
  x[2] = (uint32_t)(0x4ULL);
L_3df614:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
L_3df61c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(0xfffffffffffffffcULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[19] = (uint64_t)r; }
  if (fz) goto L_3e33b0;
L_3df628:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3df61c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3df668;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (33))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  if ((uint32_t)x[10] == 0) goto L_3df650;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
L_3df650:;
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9]);
L_3df668:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e07f0;
  x[9] = 0x3df61cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 1))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x3df61cULL: goto L_3df61c; case 0x3df688ULL: goto L_3df688; case 0x3df694ULL: goto L_3df694; case 0x3df708ULL: goto L_3df708; case 0x3df764ULL: goto L_3df764; case 0x3df820ULL: goto L_3df820; case 0x3df8f4ULL: goto L_3df8f4; case 0x3df918ULL: goto L_3df918; case 0x3df988ULL: goto L_3df988; case 0x3df994ULL: goto L_3df994; case 0x3dfae0ULL: goto L_3dfae0; case 0x3dfb68ULL: goto L_3dfb68; case 0x3dfbbcULL: goto L_3dfbbc; case 0x3dfbd4ULL: goto L_3dfbd4; case 0x3dfc08ULL: goto L_3dfc08; case 0x3dfc14ULL: goto L_3dfc14; case 0x3dfca4ULL: goto L_3dfca4; case 0x3dfd58ULL: goto L_3dfd58; case 0x3dfea0ULL: goto L_3dfea0; case 0x3dffb4ULL: goto L_3dffb4; case 0x3e0018ULL: goto L_3e0018; case 0x3e0024ULL: goto L_3e0024; case 0x3e0134ULL: goto L_3e0134; case 0x3e01bcULL: goto L_3e01bc; case 0x3e0270ULL: goto L_3e0270; case 0x3e02d4ULL: goto L_3e02d4; case 0x3e0314ULL: goto L_3e0314; case 0x3e03c0ULL: goto L_3e03c0; case 0x3e046cULL: goto L_3e046c; case 0x3e0484ULL: goto L_3e0484; case 0x3e050cULL: goto L_3e050c; case 0x3e059cULL: goto L_3e059c; case 0x3e0664ULL: goto L_3e0664; case 0x3e06d4ULL: goto L_3e06d4; case 0x3e07c0ULL: goto L_3e07c0; case 0x3e07f0ULL: goto L_3e07f0; default: abort(); }  // jump table
L_3df688:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e57a4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e57a4
  goto L_3df61c;
L_3df694:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e0878;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e08a8;
L_3df708:;
  x[0] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 4), 4); v[16] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 4), 4); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[8] = (uint64_t)t; }
  x[1] = x[0];
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[6])));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[16])));
  v[7] = lift_fbits((lift_f32(v[6]) + lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[16]) + lift_f32(v[5])));
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3df748;
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[7] = lift_fbits((lift_f32(v[9]) * lift_f32(v[7])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[6])));
L_3df748:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[1] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[1] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[1] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[1]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[1]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[1] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[1] + (20))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3ef4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3ef4
  goto L_3df61c;
L_3df764:;
  x[0] = (uint32_t)(0x54ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); v[4] = (u128)t; }
  if ((((uint32_t)x[11] >> 5) & 1) != 0) goto L_3df7f8;
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[10]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[10]) * lift_f32(v[0])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
L_3df7f8:;
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[1]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[1] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e08c4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0908;
L_3df820:;
  x[0] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 0), 4); v[7] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 4), 4); v[6] = (u128)t; }
  if ((((uint32_t)x[12] >> 5) & 1) != 0) goto L_3df8c4;
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[7] = lift_fbits((lift_f32(v[9]) * lift_f32(v[7])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[10]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[6])));
L_3df8c4:;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[1]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[1] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[1] + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (84))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[1] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[1] + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0920;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0964;
L_3df8f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3e0800;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3e0800;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  goto L_3e06c8;
L_3df918:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e0980;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[24] = x[28];
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e09b4;
L_3df988:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e51fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e51fc
  goto L_3df61c;
L_3df994:;
  x[0] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[20] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[21] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); v[22] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); v[23] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (53))), 1); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[20] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[20] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[22] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[22] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[23] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[23] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[20] = lift_fbits((float)((int32_t)(uint64_t)(v[20] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[22] = lift_fbits((float)((int32_t)(uint64_t)(v[22] & 0xffffffffULL)));
  v[23] = lift_fbits((float)((int32_t)(uint64_t)(v[23] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[20])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[22])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[17])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[19])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[21])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[23])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0aa0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0ae4;
L_3dfae0:;
  x[0] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  x[1] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3c78UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3c78
  goto L_3df61c;
L_3dfb68:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (35))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[4] = (u128)t; }
  x[21] = x[0];
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3dfba0;
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
L_3dfba0:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0d48;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0d60;
L_3dfbbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[2] = (u128)t; }
  v[9] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[10] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  goto L_3df61c;
L_3dfbd4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[9] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6a10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9moveImageEPK8PS1_RECTii
  goto L_3df61c;
L_3dfc08:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e52d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e52d8
  goto L_3df61c;
L_3dfc14:;
  x[0] = (uint32_t)(0x24ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e0d74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e0da4;
L_3dfca4:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e0dbc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e0dec;
L_3dfd58:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[20] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[21] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[22] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[23] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[20] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[20] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[22] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[22] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[23] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[23] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[20] = lift_fbits((float)((int32_t)(uint64_t)(v[20] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[22] = lift_fbits((float)((int32_t)(uint64_t)(v[22] & 0xffffffffULL)));
  v[23] = lift_fbits((float)((int32_t)(uint64_t)(v[23] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[20])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[22])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[17])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[19])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[21])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[23])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e381cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e381c
  goto L_3df61c;
L_3dfea0:;
  x[0] = (uint32_t)(0x54ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[16])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[17])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[19])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0e08;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0e4c;
L_3dffb4:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (35))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 0), 4); v[7] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 4), 4); v[6] = (u128)t; }
  x[21] = x[0];
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3dfff8;
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[7] = lift_fbits((lift_f32(v[9]) * lift_f32(v[7])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[6])));
L_3dfff8:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[21] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[21] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0e64;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0e7c;
L_3e0018:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e5f6cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e5f6c
  goto L_3df61c;
L_3e0024:;
  x[0] = (uint32_t)(0x3cULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[16])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[17])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[19])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e33f0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e33f0
  goto L_3df61c;
L_3e0134:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e0fe0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0ff8;
L_3e01bc:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e100c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e103c;
L_3e0270:;
  x[0] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e1054;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e106c;
L_3e02d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3190UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = x[28] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[9] = (uint64_t)t; }
  x[11] = x[10];
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ecce8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10BuffersSetEj
  goto L_3df61c;
L_3e0314:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e1080;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e1098;
L_3e03c0:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e1204;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e121c;
L_3e046c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 4); }
  goto L_3df61c;
L_3e0484:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e1230;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e1248;
L_3e050c:;
  x[0] = (uint32_t)(0x24ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e125c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e128c;
L_3e059c:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 4), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 4), 4); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 8); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4b58UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4b58
  goto L_3df61c;
L_3e0664:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] >> 12);
  x[10] = (uint32_t)((uint32_t)x[8] >> 7);
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[8] = (uint32_t)(-((uint32_t)x[8] << 3));
  x[12] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3ffffff8ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  x[14] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  x[10] = (uint32_t)(-(uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 2); }
  if (fz) goto L_3e07ac;
L_3e06b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
L_3e06c8:;
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3df61c;
L_3e06d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] & 0x3ULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e0820;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x3fffULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[9] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 2);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ffffff8ULL);
  x[10] = (uint32_t)(-(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  x[9] = (uint32_t)(-((uint32_t)x[11] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (22))), &t, 2); }
  if (!fz) goto L_3e06b4;
L_3e07ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (26))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  goto L_3e0814;
L_3e07c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3e07d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3e07d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); v[9] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[10] = (u128)t; }
  goto L_3df61c;
L_3e07f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3df61c;
  goto L_3e33b0;
L_3e0800:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
L_3e0814:;
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3df61c;
L_3e0820:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x3fffULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  goto L_3df61c;
L_3e0878:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e08a8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3df614;
L_3e08c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0908:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0b00;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3e0b88;
L_3e0920:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0964:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0b98;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3e0c60;
L_3e0980:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[24] = x[28];
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
L_3e09b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[28] = (uint64_t)t; }
  x[1] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[28] >> 8);
  x[10] = (uint32_t)((uint32_t)x[28] >> 16);
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)((uint32_t)x[28] >> 24);
  x[1] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[28] = x[24];
  x[24] = (uint32_t)(0x11cULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x800000ULL);
  goto L_3df61c;
L_3e0aa0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0ae4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0c70;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3e0d38;
L_3e0b00:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0b88:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4170UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4170
  goto L_3df61c;
L_3e0b98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (77))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0c60:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4558UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4558
  goto L_3df61c;
L_3e0c70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0d38:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3aecUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3aec
  goto L_3df61c;
L_3e0d48:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0d60:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0e90;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0ea8;
L_3e0d74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e0da4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x3ULL);
  goto L_3e118c;
L_3e0dbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e0dec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x4ULL);
  goto L_3e1190;
L_3e0e08:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0e4c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0ebc;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3e0f44;
L_3e0e64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0e7c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0f54;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0f6c;
L_3e0e90:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0ea8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0f80;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0f98;
L_3e0ebc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0f44:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3690UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3690
  goto L_3df61c;
L_3e0f54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0f6c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e0fb4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e0fcc;
L_3e0f80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0f98:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
  goto L_3e117c;
L_3e0fb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0fcc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3df5d0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3df5e8;
L_3e0fe0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e0ff8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e10ac;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e10c4;
L_3e100c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e103c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x2ULL);
  goto L_3df610;
L_3e1054:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e106c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e10d8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e10f0;
L_3e1080:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e1098:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e1120;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e1138;
L_3e10ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e10c4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e114c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e1164;
L_3e10d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e10f0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3df614;
L_3e1120:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e1138:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e119c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e11b4;
L_3e114c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e1164:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
L_3e117c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
L_3e118c:;
  x[2] = (uint32_t)(0x3ULL);
L_3e1190:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3db254UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15subGuMDrawArrayiiiPKvS0_
  goto L_3df61c;
L_3e119c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e11b4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e11c8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e11e0;
L_3e11c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e11e0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x2ULL);
  goto L_3df608;
L_3e1204:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e121c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e12a8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e12c0;
L_3e1230:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e1248:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e12d4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e12ec;
L_3e125c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e128c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[24] + (-28));
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  goto L_3df614;
L_3e12a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e12c0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e1300;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e1318;
L_3e12d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e12ec:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e132c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e1344;
L_3e1300:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e1318:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e1374;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e138c;
L_3e132c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e1344:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x3ULL);
  goto L_3df614;
L_3e1374:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e138c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3df600;
L_3e13a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e13c0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
L_3e13d8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x4ULL);
L_3e13e0:;
  x[1] = (uint32_t)(0x11cULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
L_3e13e8:;
  x[2] = (uint32_t)(0x4ULL);
L_3e13ec:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
L_3e13f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(0xfffffffffffffffcULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[19] = (uint64_t)r; }
  if (fz) goto L_3e33b0;
L_3e1400:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3e13f4;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_3e1440;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (33))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  if ((uint32_t)x[10] == 0) goto L_3e1428;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
L_3e1428:;
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9]);
L_3e1440:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e27f8;
  x[9] = 0x3e13f4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 1))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x3e13f4ULL: goto L_3e13f4; case 0x3e1460ULL: goto L_3e1460; case 0x3e146cULL: goto L_3e146c; case 0x3e14f0ULL: goto L_3e14f0; case 0x3e155cULL: goto L_3e155c; case 0x3e1650ULL: goto L_3e1650; case 0x3e1724ULL: goto L_3e1724; case 0x3e1748ULL: goto L_3e1748; case 0x3e18b4ULL: goto L_3e18b4; case 0x3e1934ULL: goto L_3e1934; case 0x3e1940ULL: goto L_3e1940; case 0x3e19d8ULL: goto L_3e19d8; case 0x3e1a44ULL: goto L_3e1a44; case 0x3e1a5cULL: goto L_3e1a5c; case 0x3e1a90ULL: goto L_3e1a90; case 0x3e1a9cULL: goto L_3e1a9c; case 0x3e1b44ULL: goto L_3e1b44; case 0x3e1c18ULL: goto L_3e1c18; case 0x3e1d80ULL: goto L_3e1d80; case 0x3e1e04ULL: goto L_3e1e04; case 0x3e1ea4ULL: goto L_3e1ea4; case 0x3e1fd0ULL: goto L_3e1fd0; case 0x3e1fdcULL: goto L_3e1fdc; case 0x3e2104ULL: goto L_3e2104; case 0x3e21d8ULL: goto L_3e21d8; case 0x3e224cULL: goto L_3e224c; case 0x3e228cULL: goto L_3e228c; case 0x3e2358ULL: goto L_3e2358; case 0x3e2424ULL: goto L_3e2424; case 0x3e24c4ULL: goto L_3e24c4; case 0x3e24dcULL: goto L_3e24dc; case 0x3e2584ULL: goto L_3e2584; case 0x3e266cULL: goto L_3e266c; case 0x3e2758ULL: goto L_3e2758; case 0x3e27c8ULL: goto L_3e27c8; case 0x3e27f8ULL: goto L_3e27f8; default: abort(); }  // jump table
L_3e1460:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e57a4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e57a4
  goto L_3e13f4;
L_3e146c:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2880;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e28b0;
L_3e14f0:;
  x[0] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 4), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 4), 4); v[16] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[8] = (uint64_t)t; }
  x[1] = x[0];
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[6])));
  v[17] = lift_fbits((lift_f32(v[5]) + lift_f32(v[16])));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[6]) + lift_f32(v[11])));
  v[6] = lift_fbits((lift_f32(v[16]) + lift_f32(v[12])));
  v[5] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[17]) + lift_f32(v[12])));
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3e1540;
  v[7] = lift_fbits((lift_f32(v[9]) * lift_f32(v[7])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
L_3e1540:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[1] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[1] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[1] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[1]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[1]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[1] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[1] + (20))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3ef4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3ef4
  goto L_3e13f4;
L_3e155c:;
  x[0] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); v[16] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); v[17] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 0), 4); v[18] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (80))) + 4), 4); v[19] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[12] = (uint64_t)t; }
  v[7] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[6] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[5] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[3] = lift_fbits((lift_f32(v[16]) + lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[17]) + lift_f32(v[12])));
  v[1] = lift_fbits((lift_f32(v[18]) + lift_f32(v[11])));
  v[0] = lift_fbits((lift_f32(v[19]) + lift_f32(v[12])));
  if ((((uint32_t)x[12] >> 5) & 1) != 0) goto L_3e1620;
  v[7] = lift_fbits((lift_f32(v[9]) * lift_f32(v[7])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[10]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[10]) * lift_f32(v[0])));
L_3e1620:;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[1]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[1] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[1] + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (84))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[1] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[1] + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e28cc;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2910;
L_3e1650:;
  x[0] = (uint32_t)(0x54ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 4), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); v[7] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); v[16] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[11] = (uint64_t)t; }
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[6]) + lift_f32(v[12])));
  v[1] = lift_fbits((lift_f32(v[7]) + lift_f32(v[11])));
  v[0] = lift_fbits((lift_f32(v[16]) + lift_f32(v[12])));
  if ((((uint32_t)x[11] >> 5) & 1) != 0) goto L_3e16fc;
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[10]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[10]) * lift_f32(v[0])));
L_3e16fc:;
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[1] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[1] + (68))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[1]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[1] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e292c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2970;
L_3e1724:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3e2808;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3e2808;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  goto L_3e27bc;
L_3e1748:;
  x[0] = (uint32_t)(0x70ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[20] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[21] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); v[22] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); v[23] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (53))), 1); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[20] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[20] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[22] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[22] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[23] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[23] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[20] = lift_fbits((float)((int32_t)(uint64_t)(v[20] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[22] = lift_fbits((float)((int32_t)(uint64_t)(v[22] & 0xffffffffULL)));
  v[23] = lift_fbits((float)((int32_t)(uint64_t)(v[23] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (84))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[20])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[21])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[22])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[23])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2af8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2b3c;
L_3e18b4:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2b58;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[26] = x[28];
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e2b8c;
L_3e1934:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e51fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e51fc
  goto L_3e13f4;
L_3e1940:;
  x[0] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  x[1] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3c78UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3c78
  goto L_3e13f4;
L_3e19d8:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[7] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[16] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (35))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[6]) + lift_f32(v[12])));
  v[1] = lift_fbits((lift_f32(v[7]) + lift_f32(v[11])));
  v[0] = lift_fbits((lift_f32(v[16]) + lift_f32(v[12])));
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3e1a28;
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[10]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[10]) * lift_f32(v[0])));
L_3e1a28:;
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2c78;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2c90;
L_3e1a44:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[2] = (u128)t; }
  v[9] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[10] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  goto L_3e13f4;
L_3e1a5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[9] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6a10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9moveImageEPK8PS1_RECTii
  goto L_3e13f4;
L_3e1a90:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e52d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e52d8
  goto L_3e13f4;
L_3e1a9c:;
  x[0] = (uint32_t)(0x24ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2ca4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e2cd4;
L_3e1b44:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2cec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e2d1c;
L_3e1c18:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[20] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[21] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[22] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[23] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[6] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[20] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[20] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[21] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[21] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[22] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[22] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[23] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[23] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  v[20] = lift_fbits((float)((int32_t)(uint64_t)(v[20] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint64_t)(v[21] & 0xffffffffULL)));
  v[22] = lift_fbits((float)((int32_t)(uint64_t)(v[22] & 0xffffffffULL)));
  v[23] = lift_fbits((float)((int32_t)(uint64_t)(v[23] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (60))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[20])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[21])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[22])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[23])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e381cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e381c
  goto L_3e13f4;
L_3e1d80:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[16] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[17] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 0), 4); v[18] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 4), 4); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (35))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  v[7] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[6] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[5] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[3] = lift_fbits((lift_f32(v[16]) + lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[17]) + lift_f32(v[12])));
  v[1] = lift_fbits((lift_f32(v[18]) + lift_f32(v[11])));
  v[0] = lift_fbits((lift_f32(v[19]) + lift_f32(v[12])));
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3e1de4;
  v[7] = lift_fbits((lift_f32(v[9]) * lift_f32(v[7])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[9]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[6] = lift_fbits((lift_f32(v[10]) * lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[10]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[10]) * lift_f32(v[0])));
L_3e1de4:;
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[21] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[21] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[21] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[21] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2d38;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2d50;
L_3e1e04:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2ef4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2f0c;
L_3e1ea4:;
  x[0] = (uint32_t)(0x54ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (41))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (56))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2f20;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2f64;
L_3e1fd0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e5f6cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e5f6c
  goto L_3e13f4;
L_3e1fdc:;
  x[0] = (uint32_t)(0x3cULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[7] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[17] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[18] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[19] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[19] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[19] = r; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[16] = lift_fbits((float)((int32_t)(uint64_t)(v[16] & 0xffffffffULL)));
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[19] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[17])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[18])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[19])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e33f0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e33f0
  goto L_3e13f4;
L_3e2104:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2f7c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e2fac;
L_3e21d8:;
  x[0] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2fc4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2fdc;
L_3e224c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3190UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = x[28] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef8UL)), 8); x[9] = (uint64_t)t; }
  x[11] = x[10];
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ecce8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10BuffersSetEj
  goto L_3e13f4;
L_3e228c:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e2ff0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3008;
L_3e2358:;
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); v[7] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[6] = lift_fbits((lift_f32(v[11]) + lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[12]) + lift_f32(v[7])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e320c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3224;
L_3e2424:;
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (36))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e3238;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3250;
L_3e24c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 4); }
  goto L_3e13f4;
L_3e24dc:;
  x[0] = (uint32_t)(0x24ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[12]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[12]) + lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3e3264;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e3294;
L_3e2584:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (36))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (52))) + 4), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 4), 4); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 8); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[11])));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[12])));
  v[0] = lift_fbits((lift_f32(v[9]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[9]) * lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[9]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[10]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[10]) * lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[10]) * lift_f32(v[7])));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[0] + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[0] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[0] + (68))) + 4), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4b58UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4b58
  goto L_3e13f4;
L_3e266c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] & 0x3ULL;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e2828;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x200ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x3fffULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[9] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 2);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ffffff8ULL);
  x[10] = (uint32_t)(-(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  x[9] = (uint32_t)(-((uint32_t)x[11] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (22))), &t, 2); }
  if (!fz) goto L_3e27a8;
L_3e2744:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (26))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  goto L_3e281c;
L_3e2758:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] >> 12);
  x[10] = (uint32_t)((uint32_t)x[8] >> 7);
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[8] = (uint32_t)(-((uint32_t)x[8] << 3));
  x[12] = (uint32_t)((uint32_t)x[9] & 0xf8ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3ffffff8ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  x[14] = (uint32_t)((uint32_t)x[8] & 0xf8ULL);
  x[10] = (uint32_t)(-(uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] & 0xf8ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 2); }
  if (fz) goto L_3e2744;
L_3e27a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
L_3e27bc:;
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3e13f4;
L_3e27c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3e27d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3e27d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); v[9] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[10] = (u128)t; }
  goto L_3e13f4;
L_3e27f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3e13f4;
  goto L_3e33b0;
L_3e2808:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
L_3e281c:;
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3e13f4;
L_3e2828:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (49))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x3fffULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] & 0x3c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 5) & 0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  goto L_3e13f4;
L_3e2880:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e28b0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[26] + (-28));
  x[0] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3e13ec;
L_3e28cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2910:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2988;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3e2a50;
L_3e292c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2970:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2a60;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3e2ae8;
L_3e2988:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (77))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2a50:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4558UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4558
  goto L_3e13f4;
L_3e2a60:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2ae8:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e4170UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e4170
  goto L_3e13f4;
L_3e2af8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2b3c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2d64;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  goto L_3e2e2c;
L_3e2b58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[26] = x[28];
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
L_3e2b8c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[28] = (uint64_t)t; }
  x[1] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[28] >> 8);
  x[10] = (uint32_t)((uint32_t)x[28] >> 16);
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)((uint32_t)x[28] >> 24);
  x[1] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[28] = x[26];
  x[26] = (uint32_t)(0x11cULL);
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xffff0000ULL) | 0x800000ULL);
  goto L_3e13f4;
L_3e2c78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2c90:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2e3c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2e54;
L_3e2ca4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e2cd4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[26] + (-28));
  x[0] = (uint32_t)(0x3ULL);
  goto L_3e3194;
L_3e2cec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e2d1c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[26] + (-28));
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x4ULL);
  goto L_3e3198;
L_3e2d38:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2d50:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2e68;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2e80;
L_3e2d64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (45))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2e2c:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3aecUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3aec
  goto L_3e13f4;
L_3e2e3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2e54:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2e94;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2eac;
L_3e2e68:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2e80:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e2ec8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e2ee0;
L_3e2e94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2eac:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[1] = (uint64_t)t; }
  goto L_3e3184;
L_3e2ec8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2ee0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e13a8;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e13c0;
L_3e2ef4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2f0c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e301c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3034;
L_3e2f20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2f64:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e3048;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  goto L_3e30d0;
L_3e2f7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e2fac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[26] + (-28));
  x[0] = (uint32_t)(0x2ULL);
  goto L_3e13e8;
L_3e2fc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e2fdc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e30e0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e30f8;
L_3e2ff0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3008:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e3128;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3140;
L_3e301c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3034:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e3154;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e316c;
L_3e3048:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e30d0:;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e3690UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e3690
  goto L_3e13f4;
L_3e30e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e30f8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x2ULL);
  goto L_3e13ec;
L_3e3128:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3140:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e31a4;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e31bc;
L_3e3154:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e316c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
L_3e3184:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
L_3e3194:;
  x[2] = (uint32_t)(0x3ULL);
L_3e3198:;
  x[4] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3db254UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15subGuMDrawArrayiiiPKvS0_
  goto L_3e13f4;
L_3e31a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e31bc:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e31d0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e31e8;
L_3e31d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e31e8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[0] = (uint32_t)(0x2ULL);
  goto L_3e13e0;
L_3e320c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3224:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e32b0;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e32c8;
L_3e3238:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3250:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e32dc;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e32f4;
L_3e3264:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff000000ULL) | (((uint32_t)x[11] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 4); }
L_3e3294:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)((uint32_t)x[26] + (-28));
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  goto L_3e13ec;
L_3e32b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e32c8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e3308;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3320;
L_3e32dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e32f4:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e3334;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e334c;
L_3e3308:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3320:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e337c;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e3394;
L_3e3334:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e334c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  x[1] = (uint32_t)(0x11cULL);
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x3ULL);
  goto L_3e13ec;
L_3e337c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
L_3e3394:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 4); }
  goto L_3e13d8;
L_3e33b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e33ec;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); v[12] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_3e33ec:;
  abort();
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (26))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[20] = (uint64_t)t; }
  x[21] = x[0];
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  x[11] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[20]), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (6))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (49))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (34))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[0] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[11] >> 4);
  x[19] = x[1];
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  if ((uint32_t)x[9] == 0) goto L_3e3490;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (12))), &t, 4); }
  goto L_3e3528;
L_3e3490:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (9))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e34c8;
  x[9] = (uint32_t)((uint32_t)x[9] + (-255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL));
  x[9] = (uint32_t)(0xffULL);
  goto L_3e34cc;
L_3e34c8:;
  x[10] = (uint32_t)(0ULL);
L_3e34cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  if (!fc) goto L_3e34f0;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e34ec;
  x[13] = (uint32_t)(0xffffffffffff0100ULL);
  x[8] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
L_3e34ec:;
  x[8] = (uint32_t)(0xffULL);
L_3e34f0:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e3510;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e350c;
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (-16711680));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
L_3e350c:;
  x[11] = (uint32_t)(0xffULL);
L_3e3510:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (3))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff000000ULL) | (((uint32_t)x[12] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
L_3e3528:;
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f28UL)), 8); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  x[7] = (uint32_t)(0x100ULL);
  x[1] = x[20];
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[5] = 0ULL;
  x[6] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[1] = (uint32_t)(0x102ULL);
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[4] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_3e360c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e360c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e360c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0xbe2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[7] = (uint32_t)(0x100ULL);
  x[1] = x[20];
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[5] = 0ULL;
  x[6] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x102ULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[21] = (uint32_t)((uint32_t)x[8] >> 24);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[4] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (3))), &t, 1); }
L_3e360c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e3674;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e3674;
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  x[0] = (uint32_t)(0x8006ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b78b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendEquation
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x302ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c1c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendFunc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[4] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[25] = (uint64_t)t; }
  x[1] = (uint32_t)(0x102ULL);
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x3ULL);
  sp = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
  return lift_x01{x[0], x[1]};
L_3e3674:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[25] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_004dbcdc(ulong *param_1,undefined8 param_2,undefined8 param_3,void *param_4) LIFT_C_LABEL("FUN_004dbcdc");
void FUN_004dbcdc(ulong *param_1,undefined8 param_2,undefined8 param_3,void *param_4)
{
  asm_3dbcdc((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)(uintptr_t)param_4, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3dbcdc(0x3dbcdcUL, (void *)&asm_3dbcdc);
