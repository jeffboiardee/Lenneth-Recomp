#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8CSprSSBP10StInfoSSAE13setFontConfigEPcP11StFontLabeli @ 0x2e6364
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

static lift_x01 asm_2e6364(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint32_t)((uint32_t)x[3] + (-34));
  x[22] = (uint32_t)((uint32_t)x[3]);
  x[21] = x[2];
  x[19] = x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[0];
  if ((fc && !fz)) goto L_2e6500;
  x[10] = (uint32_t)(0x88ULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xa792d8UL) + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[0] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa792d8UL);
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (24))), &t, 4); }
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (36))), &t, 1); }
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0] << 16);
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (32))), 8); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25] | (uint64_t)(uint32_t)((uint32_t)x[23] << 8));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] | 0xff000000ULL);
  x[0] = x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (56))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0] << 16);
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (64))), 8); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (72))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25] | (uint64_t)(uint32_t)((uint32_t)x[23] << 8));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] | 0xff000000ULL);
  x[0] = x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (52))), &t, 4); }
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (80))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (68))), &t, 4); }
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (88))), 8); x[23] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[0] = x[23];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (28))), &t, 4); }
  x[0] = x[23];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (96))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (32))), &t, 4); }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_dbits(lift_call_args<double>((unsigned long)(0x2c5a50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])));  // atof (double result)
  v[0] = lift_fbits((float)lift_f64(v[0]));
  x[0] = x[23];
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_dbits(lift_call_args<double>((unsigned long)(0x2c5a50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])));  // atof (double result)
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (104))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((float)lift_f64(v[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (112))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0] << 16);
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (120))), 8); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[8];
  x[0] = (uint64_t)(atoi((const char *)x[0]));  // libc
  x[8] = (uint32_t)((uint32_t)x[25] | (uint64_t)(uint32_t)((uint32_t)x[23] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[0]);
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (72))), &t, 4); }
L_2e6500:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x6bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2e7258;
  x[8] = (uint32_t)((uint32_t)x[22]);
  x[10] = 0x2e6524ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8c74e8UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8c74e8UL);
  switch (x[10]) { case 0x2e6524ULL: goto L_2e6524; case 0x2e6534ULL: goto L_2e6534; case 0x2e655cULL: goto L_2e655c; case 0x2e6598ULL: goto L_2e6598; case 0x2e65c0ULL: goto L_2e65c0; case 0x2e65d0ULL: goto L_2e65d0; case 0x2e6614ULL: goto L_2e6614; case 0x2e6620ULL: goto L_2e6620; case 0x2e6670ULL: goto L_2e6670; case 0x2e66b8ULL: goto L_2e66b8; case 0x2e6708ULL: goto L_2e6708; case 0x2e6740ULL: goto L_2e6740; case 0x2e6764ULL: goto L_2e6764; case 0x2e67a4ULL: goto L_2e67a4; case 0x2e67e8ULL: goto L_2e67e8; case 0x2e6838ULL: goto L_2e6838; case 0x2e6868ULL: goto L_2e6868; case 0x2e6874ULL: goto L_2e6874; case 0x2e68b0ULL: goto L_2e68b0; case 0x2e68ecULL: goto L_2e68ec; case 0x2e6934ULL: goto L_2e6934; case 0x2e697cULL: goto L_2e697c; case 0x2e69c0ULL: goto L_2e69c0; case 0x2e69f0ULL: goto L_2e69f0; case 0x2e6a34ULL: goto L_2e6a34; case 0x2e6a84ULL: goto L_2e6a84; case 0x2e6a98ULL: goto L_2e6a98; case 0x2e6ae8ULL: goto L_2e6ae8; case 0x2e6b38ULL: goto L_2e6b38; case 0x2e6b88ULL: goto L_2e6b88; case 0x2e6bbcULL: goto L_2e6bbc; case 0x2e6c00ULL: goto L_2e6c00; case 0x2e6c48ULL: goto L_2e6c48; case 0x2e6c94ULL: goto L_2e6c94; case 0x2e6cdcULL: goto L_2e6cdc; case 0x2e6d2cULL: goto L_2e6d2c; case 0x2e6d78ULL: goto L_2e6d78; case 0x2e6dc4ULL: goto L_2e6dc4; case 0x2e6dd4ULL: goto L_2e6dd4; case 0x2e6decULL: goto L_2e6dec; case 0x2e6dfcULL: goto L_2e6dfc; case 0x2e6e0cULL: goto L_2e6e0c; case 0x2e6e38ULL: goto L_2e6e38; case 0x2e6e6cULL: goto L_2e6e6c; case 0x2e6eb4ULL: goto L_2e6eb4; case 0x2e6efcULL: goto L_2e6efc; case 0x2e6f4cULL: goto L_2e6f4c; case 0x2e6f98ULL: goto L_2e6f98; case 0x2e6fd4ULL: goto L_2e6fd4; case 0x2e7028ULL: goto L_2e7028; case 0x2e7068ULL: goto L_2e7068; case 0x2e70b4ULL: goto L_2e70b4; case 0x2e7100ULL: goto L_2e7100; case 0x2e714cULL: goto L_2e714c; case 0x2e7188ULL: goto L_2e7188; case 0x2e71c8ULL: goto L_2e71c8; case 0x2e7208ULL: goto L_2e7208; case 0x2e7258ULL: goto L_2e7258; case 0x2e7278ULL: goto L_2e7278; case 0x2e72a4ULL: goto L_2e72a4; case 0x2e72c4ULL: goto L_2e72c4; case 0x2e72ecULL: goto L_2e72ec; case 0x2e7300ULL: goto L_2e7300; case 0x2e7324ULL: goto L_2e7324; case 0x2e7374ULL: goto L_2e7374; default: abort(); }  // jump table
L_2e6524:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7448UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (28))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e7374;
L_2e6534:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6b0c;
L_2e655c:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73b0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  goto L_2e6608;
L_2e6598:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7410UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6b0c;
L_2e65c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7458UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e7374;
L_2e65d0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73b0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = (uint32_t)(0x3f800000ULL);
L_2e6608:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x1bULL);
  goto L_2e7364;
L_2e6614:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7380UL)), 8); v[0] = (u128)t; }
  x[9] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e72f4;
L_2e6620:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7370UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x24ULL);
  goto L_2e736c;
L_2e6670:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7390UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  goto L_2e6d70;
L_2e66b8:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74e0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x16ULL);
  goto L_2e736c;
L_2e6708:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74d8UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7458UL)), 8); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e7130;
L_2e6740:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74d0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xae14ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f470000ULL);
  v[1] = (u128)0xffffffffff000000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[1] = lift_vsplat(e, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  goto L_2e677c;
L_2e6764:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74d0UL)), 8); v[0] = (u128)t; }
  v[1] = (u128)0xffffffffff000000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e677c:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffff000000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x39ULL);
  goto L_2e736c;
L_2e67a4:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  v[0] = (u128)0xffffffffff000000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffff000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x28ULL);
  goto L_2e736c;
L_2e67e8:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74c0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xc0c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffc00000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x1aULL);
  goto L_2e736c;
L_2e6838:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f4000003f400000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xddddULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffdd0000ULL);
  goto L_2e6b14;
L_2e6868:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73f8UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6e40;
L_2e6874:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73f8UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74b8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xcc8bULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xff8b0000ULL);
  goto L_2e6f84;
L_2e68b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74b0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3fa60000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[1] = lift_vsplat(e, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6fc8;
L_2e68ec:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73b0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  goto L_2e701c;
L_2e6934:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc0e00000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  goto L_2e6a78;
L_2e697c:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7398UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xc0c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffc00000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x20ULL);
  goto L_2e7364;
L_2e69c0:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73b8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c74a0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xeeeeULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffee0000ULL);
  goto L_2e71f4;
L_2e69f0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7418UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x1eULL);
  goto L_2e7364;
L_2e6a34:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xc0c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffc00000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = (uint32_t)(0x40400000ULL);
L_2e6a78:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x18ULL);
  goto L_2e736c;
L_2e6a84:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6c18;
L_2e6a98:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7498UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x22ULL);
  goto L_2e736c;
L_2e6ae8:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7490UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6b0c:;
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
L_2e6b14:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6b24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (936))), 8); v[0] = (u128)t; }
L_2e6b28:;
  x[8] = (uint32_t)(0xffffffffc0e00000ULL);
L_2e6b2c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x14ULL);
  goto L_2e736c;
L_2e6b38:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7478UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7488UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3fc00000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x2dULL);
  goto L_2e736c;
L_2e6b88:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6bec;
L_2e6bbc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7480UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6bec:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x18ULL);
  goto L_2e7364;
L_2e6c00:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  x[8] = (uint32_t)(0x3333ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3fb30000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[0] = lift_vsplat(e, 2); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6c18:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (984))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc0e00000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  goto L_2e6eac;
L_2e6c48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7478UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f4000003f400000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x2dULL);
  goto L_2e736c;
L_2e6c94:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7398UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb4b8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffa20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  goto L_2e724c;
L_2e6cdc:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7470UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x19ULL);
  goto L_2e736c;
L_2e6d2c:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7468UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = (uint32_t)(0x3fc00000ULL);
L_2e6d70:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  goto L_2e70ac;
L_2e6d78:;
  x[8] = (uint32_t)(0x999aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f990000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[0] = lift_vsplat(e, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6b28;
L_2e6dc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7460UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (28))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e7374;
L_2e6dd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7460UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc1100000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (28))), &t, 8); }
  goto L_2e7374;
L_2e6dec:;
  x[8] = (uint32_t)(0x4545ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x4c450000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (56))), &t, 4); }
  goto L_2e7374;
L_2e6dfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7450UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (28))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e7374;
L_2e6e0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7430UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7438UL)), 8); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7440UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  x[8] = (uint32_t)(0xffffffffff000000ULL);
  goto L_2e7054;
L_2e6e38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7428UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6e40:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6f7c;
L_2e6e6c:;
  x[8] = (uint32_t)(0x999aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f590000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[0] = lift_vsplat(e, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7420UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xeeeeULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffee0000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
L_2e6eac:;
  x[8] = (uint32_t)(0x14ULL);
  goto L_2e7364;
L_2e6eb4:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = (uint32_t)(0xffffffffc1100000ULL);
  goto L_2e6b2c;
L_2e6efc:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7418UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40800000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x1eULL);
  goto L_2e736c;
L_2e6f4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73b0UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7408UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6f7c:;
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
L_2e6f84:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x1bULL);
  goto L_2e736c;
L_2e6f98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7390UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e6fc8:;
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  goto L_2e70a0;
L_2e6fd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73f8UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7400UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc0800000ULL);
L_2e701c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x1bULL);
  goto L_2e736c;
L_2e7028:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73f0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
L_2e7054:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x23ULL);
  goto L_2e7364;
L_2e7068:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7390UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
L_2e70a0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
L_2e70ac:;
  x[8] = (uint32_t)(0x1cULL);
  goto L_2e736c;
L_2e70b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73c8UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xc0c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffc00000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x18ULL);
  goto L_2e736c;
L_2e7100:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e0UL)), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[0] = (u128)t; }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e7130:;
  x[8] = (uint32_t)(0xccccULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffcc0000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x17ULL);
  goto L_2e736c;
L_2e714c:;
  x[8] = (uint32_t)(0x70a4ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f3d0000ULL);
  v[0] = (u128)0xffffffffff000000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[0] = lift_vsplat(e, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffff000000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e6b24;
L_2e7188:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73c8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73d0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb8b8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb80000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x18ULL);
  goto L_2e7364;
L_2e71c8:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73b8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73c0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x7676ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xff760000ULL);
L_2e71f4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(0x19ULL);
  goto L_2e7364;
L_2e7208:;
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7398UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb4b8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffa20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73a8UL)), 8); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  x[8] = (uint32_t)(0x40000000ULL);
L_2e724c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x20ULL);
  goto L_2e736c;
L_2e7258:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7360UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x26ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (68))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  goto L_2e7318;
L_2e7278:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7360UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x2ULL);
  x[11] = (uint32_t)(0x26ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (32))), &t, 4); }
  x[10] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e7374;
L_2e72a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7380UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x1cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (68))), &t, 4); }
  x[9] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  goto L_2e72e0;
L_2e72c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7380UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x2ULL);
  x[10] = (uint32_t)(0x1cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (68))), &t, 4); }
L_2e72e0:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (32))), &t, 4); }
  goto L_2e7374;
L_2e72ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7390UL)), 8); v[0] = (u128)t; }
  x[9] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
L_2e72f4:;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x1cULL);
  goto L_2e7310;
L_2e7300:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7388UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x30ULL);
L_2e7310:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (68))), &t, 4); }
L_2e7318:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (32))), &t, 4); }
  goto L_2e7374;
L_2e7324:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7370UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xb2b2ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xffb20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7378UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x40400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (48))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  x[8] = (uint32_t)(0x24ULL);
L_2e7364:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (52))), &t, 8); }
  v[0] = ((u128)0x0ULL << 64) | 0x100000001ULL;
L_2e736c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (68))), &t, 8); }
L_2e7374:;
  x[0] = x[20];
  x[1] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  x[4] = (uint32_t)(0x64ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7698UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7AddFontEPKciii
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CSprSSBP_StInfoSSAE_setFontConfig(StInfoSSAE *self,char *param_1,StFontLabel *param_2,int param_3)
{
  asm_2e6364((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_2e6364(0x2e6364UL, (void *)&asm_2e6364);
