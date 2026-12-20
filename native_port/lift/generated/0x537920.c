#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x437920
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

static lift_x01 asm_437920(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp + (-32)), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 20) & 1) != 0) goto L_43794c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (456))), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (456);
  x[9] = x[10] + (4);
  goto L_437964;
L_43794c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (480))), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (480);
  x[9] = x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[0] = (uint64_t)t; }
  x[9] = x[9] + (8);
  x[10] = x[10] + (4);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (480))), &t, 8); }
L_437964:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[0] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  if (fz) goto L_43798c;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_437990;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1016))), 1); x[0] = (uint64_t)t; }
  goto L_437990;
L_43798c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1019))), 1); x[0] = (uint64_t)t; }
L_437990:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x118ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[11] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (192))), 2); x[11] = (uint64_t)t; }
  if (!fz) goto L_4379c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 4); }
  goto L_437b54;
L_4379c8:;
  if ((uint32_t)x[11] == 0) goto L_437b54;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if ((fc && !fz)) goto L_437a04;
  x[11] = (uint32_t)((uint32_t)x[10]);
  x[13] = 0x4379f4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902ad8UL) + (x[11] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x902ad8UL);
  switch (x[13]) { case 0x4379f4ULL: goto L_4379f4; case 0x437a04ULL: goto L_437a04; case 0x437a50ULL: goto L_437a50; case 0x437a6cULL: goto L_437a6c; case 0x437aa0ULL: goto L_437aa0; case 0x437adcULL: goto L_437adc; case 0x437af4ULL: goto L_437af4; case 0x437b10ULL: goto L_437b10; default: abort(); }  // jump table
L_4379f4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[0] = (u128)t; }
  goto L_437a78;
L_437a04:;
  x[11] = (uint32_t)(0x118ULL);
  x[11] = x[9] + x[8] * x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (199))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_437b60;
  x[10] = (uint32_t)((uint32_t)x[10] + (-28));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_437b54;
  x[12] = 0x437a38ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902b0cUL) + (x[10] << 0))), 1); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x902b0cUL);
  switch (x[12]) { case 0x437a38ULL: goto L_437a38; case 0x437b9cULL: goto L_437b9c; case 0x437bb4ULL: goto L_437bb4; case 0x437bccULL: goto L_437bcc; case 0x437be4ULL: goto L_437be4; case 0x437bfcULL: goto L_437bfc; case 0x437c14ULL: goto L_437c14; default: abort(); }  // jump table
L_437a38:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (232))), 4); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437a50:;
  x[10] = (uint32_t)(0x118ULL);
  x[19] = x[9] + x[8] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (198))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[1] = (u128)t; }
  goto L_437b28;
L_437a6c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[0] = (u128)t; }
L_437a78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[10] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  goto L_437b54;
L_437aa0:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[11]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[9] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  goto L_437b54;
L_437adc:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (198))), 1); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437af4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (202))), 1); x[8] = (uint64_t)t; }
L_437b08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437b10:;
  x[10] = (uint32_t)(0x118ULL);
  x[19] = x[9] + x[8] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (198))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[1] = (u128)t; }
L_437b28:;
  x[8] = (uint32_t)(0x3b800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
L_437b50:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
L_437b54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
L_437b60:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x38ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_437b54;
  x[12] = 0x437b54ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902b14UL) + (x[10] << 1))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x902b14UL);
  switch (x[12]) { case 0x437b54ULL: goto L_437b54; case 0x437b84ULL: goto L_437b84; case 0x437c2cULL: goto L_437c2c; case 0x437c44ULL: goto L_437c44; case 0x437c5cULL: goto L_437c5c; case 0x437c7cULL: goto L_437c7c; case 0x437c9cULL: goto L_437c9c; case 0x437cbcULL: goto L_437cbc; case 0x437cd4ULL: goto L_437cd4; case 0x437d04ULL: goto L_437d04; case 0x437d1cULL: goto L_437d1c; case 0x437d50ULL: goto L_437d50; case 0x437d68ULL: goto L_437d68; case 0x437d80ULL: goto L_437d80; case 0x437da4ULL: goto L_437da4; case 0x437dbcULL: goto L_437dbc; case 0x437dd4ULL: goto L_437dd4; case 0x437df8ULL: goto L_437df8; case 0x437e1cULL: goto L_437e1c; case 0x437e40ULL: goto L_437e40; case 0x437e58ULL: goto L_437e58; case 0x437e7cULL: goto L_437e7c; case 0x437e98ULL: goto L_437e98; case 0x437ec8ULL: goto L_437ec8; case 0x437eecULL: goto L_437eec; case 0x437f10ULL: goto L_437f10; case 0x437f34ULL: goto L_437f34; case 0x437f54ULL: goto L_437f54; default: abort(); }  // jump table
L_437b84:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (180))), 4); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437b9c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (240))), 4); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437bb4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437bcc:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437be4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (216))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_437b08;
L_437bfc:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (218))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_437b08;
L_437c14:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (220))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_437b08;
L_437c2c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (197))), 1); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437c44:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (259))), 1); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437c5c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437c7c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 1) & 0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437c9c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 2) & 0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437cbc:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (262))), 1); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437cd4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (265))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (266))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (267))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
  goto L_437b54;
L_437d04:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_437b08;
L_437d1c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (268))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x4000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  goto L_437b54;
L_437d50:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_437b54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (81))), 1); x[8] = (uint64_t)t; }
  goto L_437e6c;
L_437d68:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_437b54;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (70))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_437e6c;
L_437d80:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 15));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437da4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_437b08;
L_437dbc:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (200))), 1); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437dd4:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 19));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437df8:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 2));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437e1c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 22));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437e40:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (188))), 4); x[8] = (uint64_t)t; }
  goto L_437b08;
L_437e58:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_437fb0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (83))), 4); x[8] = (uint64_t)t; }
L_437e6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437e7c:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_437fb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (90))), 2); x[8] = (uint64_t)t; }
  goto L_437eb0;
L_437e98:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_437fb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (94))), 2); x[8] = (uint64_t)t; }
L_437eb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  goto L_437b54;
L_437ec8:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 5));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437eec:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 3));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437f10:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 9));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437f34:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 26) & 0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_437b50;
L_437f54:;
  x[10] = (uint32_t)(0x118ULL);
  x[9] = x[9] + (258);
  x[10] = x[8] * x[10];
  x[11] = (uint32_t)(0x60ULL);
  if (x[10] != 0) goto L_437f7c;
L_437f68:;
  x[9] = x[9] + (280);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[10] = x[10] + (-280);
  if (fz) goto L_437fb0;
  if (x[10] == 0) goto L_437f68;
L_437f7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-66))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_437f68;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-12))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 5) & 1) == 0) goto L_437f68;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_437f68;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  goto L_437b54;
L_437fb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  goto L_437b54;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_437920(0x437920UL, (void *)&asm_437920);
