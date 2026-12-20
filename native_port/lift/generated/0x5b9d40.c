#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x4b9d40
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

static lift_x01 asm_4b9d40(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (87))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b9de0;
  x[10] = 0x4b9d68ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90fc9dUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x90fc9dUL);
  switch (x[10]) { case 0x4b9d68ULL: goto L_4b9d68; case 0x4b9d74ULL: goto L_4b9d74; case 0x4b9d78ULL: goto L_4b9d78; case 0x4b9d7cULL: goto L_4b9d7c; case 0x4b9d80ULL: goto L_4b9d80; case 0x4b9d84ULL: goto L_4b9d84; case 0x4b9d88ULL: goto L_4b9d88; case 0x4b9d8cULL: goto L_4b9d8c; case 0x4b9d90ULL: goto L_4b9d90; case 0x4b9d94ULL: goto L_4b9d94; case 0x4b9d98ULL: goto L_4b9d98; case 0x4b9d9cULL: goto L_4b9d9c; case 0x4b9da0ULL: goto L_4b9da0; case 0x4b9da4ULL: goto L_4b9da4; case 0x4b9da8ULL: goto L_4b9da8; case 0x4b9dacULL: goto L_4b9dac; case 0x4b9db0ULL: goto L_4b9db0; case 0x4b9db4ULL: goto L_4b9db4; case 0x4b9db8ULL: goto L_4b9db8; case 0x4b9dbcULL: goto L_4b9dbc; case 0x4b9dc0ULL: goto L_4b9dc0; case 0x4b9dc4ULL: goto L_4b9dc4; case 0x4b9dc8ULL: goto L_4b9dc8; case 0x4b9dccULL: goto L_4b9dcc; case 0x4b9dd0ULL: goto L_4b9dd0; case 0x4b9dd8ULL: goto L_4b9dd8; case 0x4b9ddcULL: goto L_4b9ddc; case 0x4b9de0ULL: goto L_4b9de0; case 0x4b9de8ULL: goto L_4b9de8; case 0x4b9df0ULL: goto L_4b9df0; case 0x4b9e0cULL: goto L_4b9e0c; case 0x4b9e10ULL: goto L_4b9e10; case 0x4b9e14ULL: goto L_4b9e14; case 0x4b9e2cULL: goto L_4b9e2c; case 0x4b9e30ULL: goto L_4b9e30; case 0x4b9e38ULL: goto L_4b9e38; case 0x4b9e54ULL: goto L_4b9e54; case 0x4b9e64ULL: goto L_4b9e64; case 0x4b9e9cULL: goto L_4b9e9c; case 0x4b9ee0ULL: goto L_4b9ee0; case 0x4b9ee8ULL: goto L_4b9ee8; case 0x4b9f2cULL: goto L_4b9f2c; case 0x4b9f34ULL: goto L_4b9f34; case 0x4b9f38ULL: goto L_4b9f38; case 0x4b9f3cULL: goto L_4b9f3c; case 0x4b9f78ULL: goto L_4b9f78; case 0x4ba014ULL: goto L_4ba014; case 0x4ba038ULL: goto L_4ba038; case 0x4ba05cULL: goto L_4ba05c; case 0x4ba0ccULL: goto L_4ba0cc; case 0x4ba158ULL: goto L_4ba158; case 0x4ba15cULL: goto L_4ba15c; case 0x4ba160ULL: goto L_4ba160; case 0x4ba164ULL: goto L_4ba164; default: abort(); }  // jump table
L_4b9d68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4b9d78;
  x[9] = (uint32_t)(0x8ULL);
L_4b9d74:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (40))), &t, 4); }
L_4b9d78:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4b9d7c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4b9d80:;
  goto L_4b9d88;
L_4b9d84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[9] = (uint64_t)t; }
L_4b9d88:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[10] = (uint64_t)t; }
L_4b9d8c:;
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
L_4b9d90:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x88ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4b9d94:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4b9d98:;
  if ((fn == fv)) goto L_4b9dc0;
L_4b9d9c:;
  goto L_4b9de0;
L_4b9da0:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4b9da4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2264))), 8); x[9] = (uint64_t)t; }
L_4b9da8:;
  x[10] = (uint32_t)(0x322fULL);
L_4b9dac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
L_4b9db0:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
L_4b9db4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
L_4b9db8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4b9dbc:;
  if (!fz) goto L_4b9de0;
L_4b9dc0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4b9dc4:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4b9dc8:;
  return lift_x01{x[0], x[1]};
L_4b9dcc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (40))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (40))) + 4), 4); x[9] = (uint64_t)t; }
L_4b9dd0:;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4b9dd8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4b9ddc:;
  if ((fz || fn != fv)) goto L_4b9de4;
L_4b9de0:;
  return lift_x01{x[0], x[1]};
L_4b9de4:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
L_4b9de8:;
  return lift_x01{x[0], x[1]};
L_4b9df0:;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (87))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4ba0d0;
L_4b9e0c:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0x90f000UL);
L_4b9e10:;
  x[9] = x[9] + (3256);
L_4b9e14:;
  x[10] = 0x4b9e2cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[19] = x[0];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  switch (x[10]) { case 0x4b9e2cULL: goto L_4b9e2c; case 0x4b9e30ULL: goto L_4b9e30; case 0x4b9e34ULL: goto L_4b9e34; case 0x4b9e38ULL: goto L_4b9e38; case 0x4b9e3cULL: goto L_4b9e3c; case 0x4b9e40ULL: goto L_4b9e40; case 0x4b9e44ULL: goto L_4b9e44; case 0x4b9e48ULL: goto L_4b9e48; case 0x4b9e4cULL: goto L_4b9e4c; case 0x4b9e50ULL: goto L_4b9e50; case 0x4b9e54ULL: goto L_4b9e54; case 0x4b9e58ULL: goto L_4b9e58; case 0x4b9e5cULL: goto L_4b9e5c; case 0x4b9e60ULL: goto L_4b9e60; case 0x4b9e64ULL: goto L_4b9e64; case 0x4b9e68ULL: goto L_4b9e68; case 0x4b9e6cULL: goto L_4b9e6c; case 0x4b9e70ULL: goto L_4b9e70; case 0x4b9e74ULL: goto L_4b9e74; case 0x4b9e78ULL: goto L_4b9e78; case 0x4b9e7cULL: goto L_4b9e7c; case 0x4b9e80ULL: goto L_4b9e80; case 0x4b9e84ULL: goto L_4b9e84; case 0x4b9e88ULL: goto L_4b9e88; case 0x4b9e8cULL: goto L_4b9e8c; case 0x4b9e94ULL: goto L_4b9e94; case 0x4b9e9cULL: goto L_4b9e9c; case 0x4b9ea0ULL: goto L_4b9ea0; case 0x4b9ea4ULL: goto L_4b9ea4; case 0x4b9eacULL: goto L_4b9eac; case 0x4b9eb4ULL: goto L_4b9eb4; case 0x4b9ec8ULL: goto L_4b9ec8; case 0x4b9ed0ULL: goto L_4b9ed0; case 0x4b9ed4ULL: goto L_4b9ed4; case 0x4b9ed8ULL: goto L_4b9ed8; case 0x4b9ef0ULL: goto L_4b9ef0; case 0x4b9ef4ULL: goto L_4b9ef4; case 0x4b9efcULL: goto L_4b9efc; case 0x4b9f18ULL: goto L_4b9f18; case 0x4b9f28ULL: goto L_4b9f28; case 0x4b9f60ULL: goto L_4b9f60; case 0x4b9fa4ULL: goto L_4b9fa4; case 0x4b9ff0ULL: goto L_4b9ff0; case 0x4b9ff8ULL: goto L_4b9ff8; case 0x4b9ffcULL: goto L_4b9ffc; case 0x4ba000ULL: goto L_4ba000; case 0x4ba028ULL: goto L_4ba028; case 0x4ba02cULL: goto L_4ba02c; case 0x4ba030ULL: goto L_4ba030; case 0x4ba03cULL: goto L_4ba03c; case 0x4ba0d8ULL: goto L_4ba0d8; case 0x4ba0fcULL: goto L_4ba0fc; case 0x4ba120ULL: goto L_4ba120; case 0x4ba190ULL: goto L_4ba190; case 0x4ba1dcULL: goto L_4ba1dc; case 0x4ba21cULL: goto L_4ba21c; case 0x4ba220ULL: goto L_4ba220; case 0x4ba224ULL: goto L_4ba224; case 0x4ba228ULL: goto L_4ba228; default: abort(); }  // jump table
L_4b9e2c:;
  x[10] = (uint64_t)&LIFT_DATA_AT(0x90f000UL);
L_4b9e30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (3248))), 8); v[0] = (u128)t; }
L_4b9e34:;
  x[10] = (uint64_t)&LIFT_DATA_AT(0xac4000UL);
L_4b9e38:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (91))), 1); x[9] = (uint64_t)t; }
L_4b9e3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (4048))), 8); x[10] = (uint64_t)t; }
L_4b9e40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); v[1] = (u128)t; }
L_4b9e44:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4b9e48:;
  x[9] = x[10] + (x[9] << 3);
L_4b9e4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[9] = (uint64_t)t; }
L_4b9e50:;
  x[10] = (uint32_t)(0x5ULL);
L_4b9e54:;
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
L_4b9e58:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (86))), &t, 1); }
L_4b9e5c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4b9e60:;
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
L_4b9e64:;
  x[9] = (uint32_t)(-((uint32_t)x[9] >> 1));
L_4b9e68:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (12))), &t, 8); }
L_4b9e6c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (62))), &t, 2); }
L_4b9e70:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (87))), &t, 1); }
L_4b9e74:;
  goto L_4ba0d0;
L_4b9e78:;
  x[8] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4b9e7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2264))), 8); x[8] = (uint64_t)t; }
L_4b9e80:;
  x[22] = (uint32_t)(0ULL);
L_4b9e84:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_4b9e88:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (362))), 2); x[9] = (uint64_t)t; }
L_4b9e8c:;
  x[21] = x[8] + (280);
  if ((uint32_t)x[9] == 0) goto L_4b9f04;
L_4b9e94:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (178))), 2); x[8] = (uint64_t)t; }
  x[21] = x[21] + (96);
L_4b9e9c:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
L_4b9ea0:;
  if ((uint32_t)x[8] != 0) goto L_4b9e94;
L_4b9ea4:;
  x[23] = x[21] + (82);
  goto L_4b9f08;
L_4b9eac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
L_4b9eb4:;
  x[11] = (uint32_t)(0x322fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (93))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4b9ec8:;
  if (fz) goto L_4b9fd4;
  goto L_4ba0d0;
L_4b9ed0:;
  x[8] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4b9ed4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2264))), 8); x[8] = (uint64_t)t; }
L_4b9ed8:;
  x[22] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_4b9ee0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (362))), 2); x[9] = (uint64_t)t; }
  x[21] = x[8] + (280);
L_4b9ee8:;
  if ((uint32_t)x[9] == 0) goto L_4b9fe0;
L_4b9eec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (178))), 2); x[8] = (uint64_t)t; }
L_4b9ef0:;
  x[21] = x[21] + (96);
L_4b9ef4:;
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  if ((uint32_t)x[8] != 0) goto L_4b9eec;
L_4b9efc:;
  x[23] = x[21] + (82);
  goto L_4b9fe4;
L_4b9f04:;
  x[23] = x[8] + (362);
L_4b9f08:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (91))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b9f2c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
L_4b9f18:;
  if (x[20] == 0) goto L_4b9f2c;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9488UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButtonD1Ev
  x[0] = x[20];
L_4b9f28:;
  lift_delete((void *)x[0]);
L_4b9f2c:;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x1ULL);
L_4b9f34:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (64))) + 16), &t, 16); }
L_4b9f38:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (92))), &t, 2); }
L_4b9f3c:;
  x[8] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (88))), &t, 2); }
  x[8] = (uint32_t)(0xffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[21] + (90))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 16), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  x[8] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(0x80ULL);
L_4b9f60:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[8] = (uint32_t)(0x10001000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (10))), &t, 1); }
  x[9] = (uint32_t)(0x1000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (68))), &t, 2); }
L_4b9f78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (91))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (86))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (91))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90fca8UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0xfffffffffffffff8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (40))), &t, 4); }
L_4b9fa4:;
  x[9] = (uint32_t)(0x4040ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x400000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[8] = (uint64_t)t; }
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (12))), &t, 8); }
  if (!fz) goto L_4ba0d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (87))), 1); x[8] = (uint64_t)t; }
L_4b9fd4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (87))), &t, 1); }
  goto L_4ba0d0;
L_4b9fe0:;
  x[23] = x[8] + (362);
L_4b9fe4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (91))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba008;
L_4b9ff0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_4ba008;
L_4b9ff8:;
  x[0] = x[20];
L_4b9ffc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9488UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButtonD1Ev
L_4ba000:;
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_4ba008:;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x1ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (64))) + 16), &t, 16); }
L_4ba014:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (92))), &t, 2); }
  x[8] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (88))), &t, 2); }
  x[8] = (uint32_t)(0xffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[21] + (90))), &t, 1); }
L_4ba028:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[21] + (32))) + 16), &t, 16); }
L_4ba02c:;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21]) + 16), &t, 16); }
L_4ba030:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  x[8] = (uint32_t)(0x8080ULL);
L_4ba038:;
  x[9] = (uint32_t)(0x80ULL);
L_4ba03c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[8] = (uint32_t)(0x10001000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (10))), &t, 1); }
  x[9] = (uint32_t)(0x1000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (68))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (91))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7ULL);
L_4ba05c:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (86))), &t, 1); }
  x[9] = (uint32_t)(0xfffffffffffffff0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (91))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (60))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (62))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (64))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (40))), &t, 4); }
  x[9] = (uint32_t)(0x4040ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x400000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (66))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (384));
  x[9] = (uint32_t)((uint32_t)x[9] + (-384));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (64))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (66))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4ba0d0;
L_4ba0cc:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 2); }
L_4ba0d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
L_4ba0d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4ba0fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  switch (x[10]) { case 0x4ba10cULL: goto L_4ba10c; case 0x4ba110ULL: goto L_4ba110; case 0x4ba114ULL: goto L_4ba114; case 0x4ba118ULL: goto L_4ba118; case 0x4ba11cULL: goto L_4ba11c; case 0x4ba120ULL: goto L_4ba120; case 0x4ba124ULL: goto L_4ba124; case 0x4ba128ULL: goto L_4ba128; case 0x4ba12cULL: goto L_4ba12c; case 0x4ba130ULL: goto L_4ba130; case 0x4ba134ULL: goto L_4ba134; case 0x4ba138ULL: goto L_4ba138; case 0x4ba13cULL: goto L_4ba13c; case 0x4ba140ULL: goto L_4ba140; case 0x4ba144ULL: goto L_4ba144; case 0x4ba148ULL: goto L_4ba148; case 0x4ba14cULL: goto L_4ba14c; case 0x4ba150ULL: goto L_4ba150; case 0x4ba154ULL: goto L_4ba154; case 0x4ba158ULL: goto L_4ba158; case 0x4ba15cULL: goto L_4ba15c; case 0x4ba160ULL: goto L_4ba160; case 0x4ba164ULL: goto L_4ba164; case 0x4ba168ULL: goto L_4ba168; case 0x4ba16cULL: goto L_4ba16c; case 0x4ba174ULL: goto L_4ba174; case 0x4ba17cULL: goto L_4ba17c; case 0x4ba180ULL: goto L_4ba180; case 0x4ba184ULL: goto L_4ba184; case 0x4ba194ULL: goto L_4ba194; case 0x4ba1a8ULL: goto L_4ba1a8; case 0x4ba1b0ULL: goto L_4ba1b0; case 0x4ba1b4ULL: goto L_4ba1b4; case 0x4ba1b8ULL: goto L_4ba1b8; case 0x4ba1d0ULL: goto L_4ba1d0; case 0x4ba1d4ULL: goto L_4ba1d4; case 0x4ba1dcULL: goto L_4ba1dc; case 0x4ba1f8ULL: goto L_4ba1f8; case 0x4ba208ULL: goto L_4ba208; case 0x4ba240ULL: goto L_4ba240; case 0x4ba284ULL: goto L_4ba284; case 0x4ba2d0ULL: goto L_4ba2d0; case 0x4ba2d8ULL: goto L_4ba2d8; case 0x4ba2dcULL: goto L_4ba2dc; case 0x4ba2e0ULL: goto L_4ba2e0; case 0x4ba308ULL: goto L_4ba308; case 0x4ba30cULL: goto L_4ba30c; case 0x4ba310ULL: goto L_4ba310; case 0x4ba314ULL: goto L_4ba314; case 0x4ba31cULL: goto L_4ba31c; case 0x4ba3b8ULL: goto L_4ba3b8; case 0x4ba3dcULL: goto L_4ba3dc; case 0x4ba400ULL: goto L_4ba400; case 0x4ba470ULL: goto L_4ba470; case 0x4ba4bcULL: goto L_4ba4bc; case 0x4ba4fcULL: goto L_4ba4fc; case 0x4ba500ULL: goto L_4ba500; case 0x4ba504ULL: goto L_4ba504; case 0x4ba508ULL: goto L_4ba508; default: abort(); }  // jump table
L_4ba10c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[9] = (uint64_t)t; }
L_4ba110:;
  x[10] = (uint32_t)(0x80ULL);
L_4ba114:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba118:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (36))), &t, 4); }
L_4ba11c:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
L_4ba120:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba124:;
  return lift_x01{x[0], x[1]};
L_4ba128:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (48))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (48))) + 4), 4); x[9] = (uint64_t)t; }
L_4ba12c:;
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
L_4ba130:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba134:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
L_4ba138:;
  if ((fn == fv)) goto L_4ba178;
L_4ba13c:;
  goto L_4ba194;
L_4ba140:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); x[9] = (uint64_t)t; }
L_4ba144:;
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
L_4ba148:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba14c:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 4); }
L_4ba150:;
  if (fz) goto L_4ba178;
L_4ba154:;
  goto L_4ba194;
L_4ba158:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4ba15c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2264))), 8); x[9] = (uint64_t)t; }
L_4ba160:;
  x[11] = (uint32_t)(0x322fULL);
L_4ba164:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
L_4ba168:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
L_4ba16c:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba174:;
  if (!fz) goto L_4ba194;
L_4ba178:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba17c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba180:;
  return lift_x01{x[0], x[1]};
L_4ba184:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
L_4ba190:;
  if (fz) goto L_4ba198;
L_4ba194:;
  return lift_x01{x[0], x[1]};
L_4ba198:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_4ba1a8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
L_4ba1b0:;
  x[29] = sp + (48);
L_4ba1b4:;
  x[21] = (uint64_t)lift_tls;
L_4ba1b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (87))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
L_4ba1d0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba1d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
L_4ba1dc:;
  if (fz) goto L_4ba2a4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ba288;
  if ((uint32_t)x[9] != 0) goto L_4ba2c0;
  x[8] = (uint32_t)(0xdULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (88))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (91))), &t, 1); }
L_4ba1f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (6460))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6456))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x39800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
L_4ba208:;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 4); }
L_4ba21c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6458))), 2); x[9] = (uint32_t)(int32_t)t; }
L_4ba220:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (6462))), 2); x[11] = (uint32_t)(int32_t)t; }
L_4ba224:;
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
L_4ba228:;
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[0] = sp + (4);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  x[8] = (uint32_t)((uint32_t)x[8] + (49152));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
L_4ba240:;
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[2] = (u128)(uint64_t)(0x3f800000ULL);
  x[1] = sp;
  v[3] = v[2];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef0a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu15PspToCocosPosWHEffRfS0_ff
  x[0] = (uint32_t)(0x8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9374UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButtonC1Ebff
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (87))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba284:;
  goto L_4ba2bc;
L_4ba288:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (512));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (44))), &t, 4); }
  if ((fn != fv)) goto L_4ba2c0;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_4ba2bc;
L_4ba2a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (44))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4ba2c0;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_4ba2bc:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (87))), &t, 1); }
L_4ba2c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (16))), &t, 4); }
  if (x[9] == 0) goto L_4ba328;
L_4ba2d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x39800000ULL);
L_4ba2d8:;
  v[4] = (u128)(uint64_t)((uint32_t)x[9]);
L_4ba2dc:;
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
L_4ba2e0:;
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[2] = (u128)(uint64_t)(0xc1a00000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[4])));
  v[3] = (u128)(uint64_t)(0x40800000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = (u128)(uint64_t)(0x3f800000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[0] = sp + (4);
  x[1] = sp;
L_4ba308:;
  v[3] = v[2];
L_4ba30c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp) + 4), &t, 4); }
L_4ba310:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef0a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu15PspToCocosPosWHEffRfS0_ff
L_4ba314:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 4), 4); v[0] = (u128)t; }
L_4ba31c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9514UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton11setPositionEff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9524UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton6updateEv
L_4ba328:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 2); }
  x[8] = (uint32_t)(0x1964ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ba374;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (x[20] == 0) goto L_4ba370;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9488UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButtonD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_4ba370:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_4ba374:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba398;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4ba398:;
  abort();
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp + (-32)), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
L_4ba3b8:;
  x[29] = sp + (16);
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (87))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4ba474;
  x[10] = 0x4ba3ecULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90fcc1UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x90fcc1UL);
L_4ba3dc:;
  x[19] = x[0];
  x[0] = x[0] + (8);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  switch (x[10]) { case 0x4ba3ecULL: goto L_4ba3ec; case 0x4ba3f0ULL: goto L_4ba3f0; case 0x4ba3f4ULL: goto L_4ba3f4; case 0x4ba3f8ULL: goto L_4ba3f8; case 0x4ba3fcULL: goto L_4ba3fc; case 0x4ba400ULL: goto L_4ba400; case 0x4ba404ULL: goto L_4ba404; case 0x4ba408ULL: goto L_4ba408; case 0x4ba40cULL: goto L_4ba40c; case 0x4ba410ULL: goto L_4ba410; case 0x4ba414ULL: goto L_4ba414; case 0x4ba418ULL: goto L_4ba418; case 0x4ba41cULL: goto L_4ba41c; case 0x4ba420ULL: goto L_4ba420; case 0x4ba424ULL: goto L_4ba424; case 0x4ba428ULL: goto L_4ba428; case 0x4ba42cULL: goto L_4ba42c; case 0x4ba430ULL: goto L_4ba430; case 0x4ba434ULL: goto L_4ba434; case 0x4ba438ULL: goto L_4ba438; case 0x4ba43cULL: goto L_4ba43c; case 0x4ba440ULL: goto L_4ba440; case 0x4ba444ULL: goto L_4ba444; case 0x4ba448ULL: goto L_4ba448; case 0x4ba44cULL: goto L_4ba44c; case 0x4ba454ULL: goto L_4ba454; case 0x4ba45cULL: goto L_4ba45c; case 0x4ba460ULL: goto L_4ba460; case 0x4ba464ULL: goto L_4ba464; case 0x4ba474ULL: goto L_4ba474; case 0x4ba488ULL: goto L_4ba488; case 0x4ba490ULL: goto L_4ba490; case 0x4ba494ULL: goto L_4ba494; case 0x4ba498ULL: goto L_4ba498; case 0x4ba4b0ULL: goto L_4ba4b0; case 0x4ba4b4ULL: goto L_4ba4b4; case 0x4ba4bcULL: goto L_4ba4bc; case 0x4ba4d8ULL: goto L_4ba4d8; case 0x4ba4e8ULL: goto L_4ba4e8; case 0x4ba520ULL: goto L_4ba520; case 0x4ba564ULL: goto L_4ba564; case 0x4ba5b0ULL: goto L_4ba5b0; case 0x4ba5b8ULL: goto L_4ba5b8; case 0x4ba5bcULL: goto L_4ba5bc; case 0x4ba5c0ULL: goto L_4ba5c0; case 0x4ba5e8ULL: goto L_4ba5e8; case 0x4ba5ecULL: goto L_4ba5ec; case 0x4ba5f0ULL: goto L_4ba5f0; case 0x4ba5f4ULL: goto L_4ba5f4; case 0x4ba5fcULL: goto L_4ba5fc; case 0x4ba698ULL: goto L_4ba698; case 0x4ba6bcULL: goto L_4ba6bc; case 0x4ba6e0ULL: goto L_4ba6e0; case 0x4ba6f8ULL: goto L_4ba6f8; case 0x4ba750ULL: goto L_4ba750; case 0x4ba79cULL: goto L_4ba79c; case 0x4ba7dcULL: goto L_4ba7dc; case 0x4ba7e0ULL: goto L_4ba7e0; case 0x4ba7e4ULL: goto L_4ba7e4; case 0x4ba7e8ULL: goto L_4ba7e8; default: abort(); }  // jump table
L_4ba3ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (86))), 1); x[9] = (uint64_t)t; }
L_4ba3f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[1] = (uint64_t)t; }
L_4ba3f4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 4); }
L_4ba3f8:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x3ULL);
L_4ba3fc:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (86))), &t, 1); }
L_4ba400:;
  if ((uint32_t)x[1] != 0) goto L_4ba40c;
L_4ba404:;
  x[1] = (uint32_t)(0x10ULL);
L_4ba408:;
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (40))), &t, 4); }
L_4ba40c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba410:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (87))), &t, 1); }
L_4ba414:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b4384UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp6FadeInEPN8xpLibgte7CVECTOREa
L_4ba418:;
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4ba42c;
L_4ba41c:;
  goto L_4ba474;
L_4ba420:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[1] = (uint64_t)t; }
L_4ba424:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b4384UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp6FadeInEPN8xpLibgte7CVECTOREa
L_4ba428:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4ba474;
L_4ba42c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (87))), 1); x[8] = (uint64_t)t; }
L_4ba430:;
  goto L_4ba454;
L_4ba434:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4ba438:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2264))), 8); x[9] = (uint64_t)t; }
L_4ba43c:;
  x[10] = (uint32_t)(0x322fULL);
L_4ba440:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
L_4ba444:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
L_4ba448:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (93))), 1); x[10] = (uint64_t)t; }
L_4ba44c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba474;
L_4ba454:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (87))), &t, 1); }
L_4ba45c:;
  goto L_4ba474;
L_4ba460:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 1); x[8] = (uint64_t)t; }
L_4ba464:;
  x[1] = (uint32_t)(-(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b4418UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7FadeOutEPN8xpLibgte7CVECTOREa
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4ba474;
L_4ba470:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 2); }
L_4ba474:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
L_4ba488:;
  x[9] = (uint32_t)(0x322fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
L_4ba490:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_4ba494:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
L_4ba498:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba4a8;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_4ba4a8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (24))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (24))) + 4), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3163ULL);
L_4ba4b0:;
  x[8] = x[8] + x[10];
L_4ba4b4:;
  x[9] = (uint32_t)((uint32_t)x[9] << 12);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 4); }
L_4ba4bc:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[9] = (uint32_t)(int32_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)(0xeULL);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
L_4ba4d8:;
  return lift_x01{x[0], x[1]};
L_4ba4e8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  if (fz) goto L_4ba528;
  if ((uint32_t)x[9] != 0) goto L_4ba550;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[9] = (uint64_t)t; }
L_4ba4fc:;
  x[9] = (uint32_t)((uint32_t)x[9] + (14));
L_4ba500:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x70ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba504:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_4ba508:;
  if (fz) goto L_4ba548;
  goto L_4ba550;
L_4ba520:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_4ba528:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x322fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba550;
L_4ba548:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba550:;
  return lift_x01{x[0], x[1]};
L_4ba564:;
  x[9] = x[9] + (3269);
  x[10] = 0x4ba57cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  switch (x[10]) { case 0x4ba57cULL: goto L_4ba57c; case 0x4ba580ULL: goto L_4ba580; case 0x4ba584ULL: goto L_4ba584; case 0x4ba588ULL: goto L_4ba588; case 0x4ba58cULL: goto L_4ba58c; case 0x4ba590ULL: goto L_4ba590; case 0x4ba594ULL: goto L_4ba594; case 0x4ba598ULL: goto L_4ba598; case 0x4ba59cULL: goto L_4ba59c; case 0x4ba5a0ULL: goto L_4ba5a0; case 0x4ba5a4ULL: goto L_4ba5a4; case 0x4ba5a8ULL: goto L_4ba5a8; case 0x4ba5acULL: goto L_4ba5ac; case 0x4ba5b0ULL: goto L_4ba5b0; case 0x4ba5b4ULL: goto L_4ba5b4; case 0x4ba5b8ULL: goto L_4ba5b8; case 0x4ba5bcULL: goto L_4ba5bc; case 0x4ba5c0ULL: goto L_4ba5c0; case 0x4ba5c4ULL: goto L_4ba5c4; case 0x4ba5c8ULL: goto L_4ba5c8; case 0x4ba5ccULL: goto L_4ba5cc; case 0x4ba5d0ULL: goto L_4ba5d0; case 0x4ba5d4ULL: goto L_4ba5d4; case 0x4ba5d8ULL: goto L_4ba5d8; case 0x4ba5dcULL: goto L_4ba5dc; case 0x4ba5e4ULL: goto L_4ba5e4; case 0x4ba5ecULL: goto L_4ba5ec; case 0x4ba5f0ULL: goto L_4ba5f0; case 0x4ba5f4ULL: goto L_4ba5f4; case 0x4ba604ULL: goto L_4ba604; case 0x4ba618ULL: goto L_4ba618; case 0x4ba620ULL: goto L_4ba620; case 0x4ba624ULL: goto L_4ba624; case 0x4ba628ULL: goto L_4ba628; case 0x4ba640ULL: goto L_4ba640; case 0x4ba644ULL: goto L_4ba644; case 0x4ba64cULL: goto L_4ba64c; case 0x4ba668ULL: goto L_4ba668; case 0x4ba678ULL: goto L_4ba678; case 0x4ba6b0ULL: goto L_4ba6b0; case 0x4ba6f4ULL: goto L_4ba6f4; case 0x4ba740ULL: goto L_4ba740; case 0x4ba748ULL: goto L_4ba748; case 0x4ba74cULL: goto L_4ba74c; case 0x4ba750ULL: goto L_4ba750; case 0x4ba778ULL: goto L_4ba778; case 0x4ba77cULL: goto L_4ba77c; case 0x4ba780ULL: goto L_4ba780; case 0x4ba784ULL: goto L_4ba784; case 0x4ba78cULL: goto L_4ba78c; case 0x4ba7a0ULL: goto L_4ba7a0; case 0x4ba828ULL: goto L_4ba828; case 0x4ba84cULL: goto L_4ba84c; case 0x4ba870ULL: goto L_4ba870; case 0x4ba888ULL: goto L_4ba888; case 0x4ba8e0ULL: goto L_4ba8e0; case 0x4ba92cULL: goto L_4ba92c; case 0x4ba96cULL: goto L_4ba96c; case 0x4ba970ULL: goto L_4ba970; case 0x4ba974ULL: goto L_4ba974; case 0x4ba978ULL: goto L_4ba978; default: abort(); }  // jump table
L_4ba57c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[9] = (uint64_t)t; }
L_4ba580:;
  if ((uint32_t)x[9] != 0) goto L_4ba58c;
L_4ba584:;
  x[9] = (uint32_t)(0x8ULL);
L_4ba588:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (40))), &t, 4); }
L_4ba58c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba590:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba594:;
  goto L_4ba59c;
L_4ba598:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[9] = (uint64_t)t; }
L_4ba59c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[10] = (uint64_t)t; }
L_4ba5a0:;
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
L_4ba5a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba5a8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
L_4ba5ac:;
  if ((fn != fv)) goto L_4ba608;
L_4ba5b0:;
  x[9] = (uint32_t)(0x80ULL);
L_4ba5b4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba5b8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
L_4ba5bc:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba5c0:;
  return lift_x01{x[0], x[1]};
L_4ba5c4:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4ba5c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2264))), 8); x[9] = (uint64_t)t; }
L_4ba5cc:;
  x[10] = (uint32_t)(0x322fULL);
L_4ba5d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
L_4ba5d4:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
L_4ba5d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
L_4ba5dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba608;
L_4ba5e4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4ba5e8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba5ec:;
  return lift_x01{x[0], x[1]};
L_4ba5f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[8] = (uint64_t)t; }
L_4ba5f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
L_4ba5fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (52))), &t, 4); }
L_4ba604:;
  if ((fz || fn != fv)) goto L_4ba60c;
L_4ba608:;
  return lift_x01{x[0], x[1]};
L_4ba60c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_4ba618:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ba648;
L_4ba620:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba624:;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
L_4ba628:;
  if (fz) goto L_4ba660;
  if ((uint32_t)x[9] != 0) goto L_4ba688;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (8));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
L_4ba640:;
  if (fz) goto L_4ba680;
L_4ba644:;
  goto L_4ba688;
L_4ba648:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[8] = (uint64_t)t; }
L_4ba64c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (52))), &t, 4); }
  if (!fz) goto L_4ba688;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_4ba660:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
L_4ba668:;
  x[10] = (uint32_t)(0x322fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
L_4ba678:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba688;
L_4ba680:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba688:;
  return lift_x01{x[0], x[1]};
L_4ba698:;
  x[29] = sp + (64);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
L_4ba6b0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[10] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (87))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
L_4ba6bc:;
  x[9] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (62))), &t, 2); }
  if ((fc && !fz)) goto L_4ba800;
  x[12] = 0x4ba6f0ULL;
  x[11] = (uint64_t)&LIFT_DATA_AT(0x90fcc9UL);
L_4ba6e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 1); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  switch (x[12]) { case 0x4ba6f0ULL: goto L_4ba6f0; case 0x4ba6f4ULL: goto L_4ba6f4; case 0x4ba6f8ULL: goto L_4ba6f8; case 0x4ba6fcULL: goto L_4ba6fc; case 0x4ba700ULL: goto L_4ba700; case 0x4ba704ULL: goto L_4ba704; case 0x4ba708ULL: goto L_4ba708; case 0x4ba70cULL: goto L_4ba70c; case 0x4ba710ULL: goto L_4ba710; case 0x4ba714ULL: goto L_4ba714; case 0x4ba718ULL: goto L_4ba718; case 0x4ba71cULL: goto L_4ba71c; case 0x4ba720ULL: goto L_4ba720; case 0x4ba724ULL: goto L_4ba724; case 0x4ba728ULL: goto L_4ba728; case 0x4ba72cULL: goto L_4ba72c; case 0x4ba730ULL: goto L_4ba730; case 0x4ba734ULL: goto L_4ba734; case 0x4ba738ULL: goto L_4ba738; case 0x4ba73cULL: goto L_4ba73c; case 0x4ba740ULL: goto L_4ba740; case 0x4ba744ULL: goto L_4ba744; case 0x4ba748ULL: goto L_4ba748; case 0x4ba74cULL: goto L_4ba74c; case 0x4ba750ULL: goto L_4ba750; case 0x4ba758ULL: goto L_4ba758; case 0x4ba760ULL: goto L_4ba760; case 0x4ba768ULL: goto L_4ba768; case 0x4ba778ULL: goto L_4ba778; case 0x4ba78cULL: goto L_4ba78c; case 0x4ba794ULL: goto L_4ba794; case 0x4ba798ULL: goto L_4ba798; case 0x4ba79cULL: goto L_4ba79c; case 0x4ba7b4ULL: goto L_4ba7b4; case 0x4ba7b8ULL: goto L_4ba7b8; case 0x4ba7c0ULL: goto L_4ba7c0; case 0x4ba7dcULL: goto L_4ba7dc; case 0x4ba7ecULL: goto L_4ba7ec; case 0x4ba824ULL: goto L_4ba824; case 0x4ba868ULL: goto L_4ba868; case 0x4ba8b4ULL: goto L_4ba8b4; case 0x4ba8bcULL: goto L_4ba8bc; case 0x4ba8c0ULL: goto L_4ba8c0; case 0x4ba8c4ULL: goto L_4ba8c4; case 0x4ba8ecULL: goto L_4ba8ec; case 0x4ba8f0ULL: goto L_4ba8f0; case 0x4ba8f4ULL: goto L_4ba8f4; case 0x4ba8f8ULL: goto L_4ba8f8; case 0x4ba900ULL: goto L_4ba900; case 0x4ba914ULL: goto L_4ba914; case 0x4ba918ULL: goto L_4ba918; case 0x4ba99cULL: goto L_4ba99c; case 0x4ba9c0ULL: goto L_4ba9c0; case 0x4ba9e4ULL: goto L_4ba9e4; case 0x4ba9fcULL: goto L_4ba9fc; case 0x4baa54ULL: goto L_4baa54; case 0x4baaa0ULL: goto L_4baaa0; case 0x4baae0ULL: goto L_4baae0; case 0x4baae4ULL: goto L_4baae4; case 0x4baae8ULL: goto L_4baae8; case 0x4baaecULL: goto L_4baaec; default: abort(); }  // jump table
L_4ba6f0:;
  x[0] = sp + (8);
L_4ba6f4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGEC1Ev
L_4ba6f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[1] = (uint64_t)t; }
L_4ba6fc:;
  x[0] = sp + (8);
L_4ba700:;
  x[3] = (uint32_t)(0x1ULL);
L_4ba704:;
  x[2] = (uint32_t)(0ULL);
L_4ba708:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
L_4ba70c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[8] = (uint64_t)t; }
L_4ba710:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[9] = (uint64_t)t; }
L_4ba714:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (85))), 1); x[10] = (uint64_t)t; }
L_4ba718:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (87))), 1); x[12] = (uint64_t)t; }
L_4ba71c:;
  x[0] = sp + (8);
L_4ba720:;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
L_4ba724:;
  x[9] = (uint32_t)((uint32_t)x[8] << 3);
L_4ba728:;
  x[11] = (uint32_t)(-(uint32_t)x[9]);
L_4ba72c:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (62))), &t, 2); }
L_4ba730:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (30))), 2); x[11] = (uint64_t)t; }
L_4ba734:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
L_4ba738:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (85))), &t, 1); }
L_4ba73c:;
  x[10] = (uint32_t)((uint32_t)x[12] + (1));
L_4ba740:;
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
L_4ba744:;
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
L_4ba748:;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
L_4ba74c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-336));
L_4ba750:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (87))), &t, 1); }
L_4ba758:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  goto L_4ba800;
L_4ba760:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_4ba768:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4ba800;
L_4ba778:;
  x[8] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4ba77c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2264))), 8); x[8] = (uint64_t)t; }
L_4ba780:;
  x[9] = (uint32_t)(0x322fULL);
L_4ba784:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
L_4ba78c:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_4ba794:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 2); }
L_4ba798:;
  goto L_4ba800;
L_4ba79c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 2); x[9] = (uint32_t)(int32_t)t; }
L_4ba7a0:;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4ba800;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_4ba7fc;
L_4ba7b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 4); x[10] = (uint64_t)t; }
L_4ba7b8:;
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba7c0:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (52))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4ba800;
  x[9] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (84))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (80))), &t, 2); }
  goto L_4ba7fc;
L_4ba7dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 4); x[10] = (uint64_t)t; }
L_4ba7e0:;
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 1));
L_4ba7e4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba7e8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (52))), &t, 4); }
L_4ba7ec:;
  if ((fn != fv)) goto L_4ba800;
  x[9] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (52))), &t, 4); }
L_4ba7fc:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (87))), &t, 1); }
L_4ba800:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba820;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_4ba820:;
  abort();
L_4ba824:;
  x[19] = x[0];
L_4ba828:;
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  x[0] = x[19];
  abort();
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (87))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ba86c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
L_4ba84c:;
  if (fz) goto L_4ba884;
  if ((uint32_t)x[9] != 0) goto L_4ba8ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (8));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
  if (fz) goto L_4ba8a4;
L_4ba868:;
  goto L_4ba8ac;
L_4ba86c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[8] = (uint64_t)t; }
L_4ba870:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (52))), &t, 4); }
  if (!fz) goto L_4ba8ac;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (82))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_4ba884:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4ba888:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2264))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x322fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (93))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ba8ac;
L_4ba8a4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (87))), &t, 1); }
L_4ba8ac:;
  return lift_x01{x[0], x[1]};
L_4ba8b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (3784))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (88))), 2); x[9] = (uint64_t)t; }
L_4ba8bc:;
  x[10] = (uint32_t)(0x80ULL);
L_4ba8c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (91))), 1); x[2] = (uint64_t)t; }
L_4ba8c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x30000ULL);
  x[1] = x[0] + (8);
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + x[10];
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bbc84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10SysGrpDispEPmPKNS_6OBJECTEi
  return lift_x01{x[0], x[1]};
L_4ba8e0:;
  sp = sp + (-96);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (24))), &t, 8); }
L_4ba8ec:;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
L_4ba8f0:;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
L_4ba8f4:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
L_4ba8f8:;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
L_4ba900:;
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac40e0UL)), 8); x[24] = (uint64_t)t; }
  x[25] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_4ba914:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (984))), 8); x[25] = (uint64_t)t; }
L_4ba918:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[10] = (uint32_t)(0xa8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x30000ULL);
L_4ba92c:;
  x[20] = x[0];
  x[8] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[19] = x[9] + x[10];
  if ((fn == fv)) goto L_4ba964;
  x[8] = (uint32_t)(0ULL);
  goto L_4ba980;
L_4ba964:;
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba96c:;
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
L_4ba970:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x8ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_4ba974:;
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
L_4ba978:;
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_4ba980:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[21] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[1] = sp;
  x[8] = (uint32_t)((uint32_t)x[9] + (-16));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)(0x44000000ULL);
L_4ba99c:;
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[8] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = (u128)(uint64_t)(0ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  x[2] = (uint32_t)(0x2000000ULL);
  x[6] = (uint32_t)(0xffULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
L_4ba9c0:;
  x[5] = (uint32_t)((uint32_t)x[21]);
  v[2] = v[8];
  v[3] = v[1];
  v[7] = v[5];
  v[6] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb64cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z17xpSetPrimPolyG4FPPmRPhjjjjffffffffi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[21] | 0x2000000ULL);
  x[1] = sp;
L_4ba9e4:;
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[4] = (u128)(uint64_t)(0ULL);
  x[6] = (uint32_t)(0xffULL);
L_4ba9fc:;
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  v[2] = v[8];
  v[3] = v[1];
  v[7] = v[5];
  v[6] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb64cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z17xpSetPrimPolyG4FPPmRPhjjjjffffffffi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[2] = (u128)t; }
  x[1] = sp;
  v[4] = (u128)(uint64_t)(0ULL);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = (u128)(uint64_t)(0ULL);
  x[6] = (uint32_t)(0xffULL);
  v[2] = v[8];
  v[3] = v[1];
  v[6] = v[8];
  v[7] = v[5];
L_4baa54:;
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb64cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z17xpSetPrimPolyG4FPPmRPhjjjjffffffffi
  x[1] = sp;
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[25]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_4baaa0:;
  if (!fz) goto L_4baac4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); v[8] = (u128)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_4baac4:;
  abort();
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[20] = (uint64_t)lift_tls;
L_4baae0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
L_4baae4:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xac1000UL);
L_4baae8:;
  x[21] = (uint64_t)&LIFT_DATA_AT(0xac4000UL);
L_4baaec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (3784))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (224))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xb0ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x30000ULL);
  x[19] = x[8] + x[11];
  x[8] = x[9] + x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (12))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (12))) + 4), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[13]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[14]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffff01ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 9);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff01ffULL);
  x[8] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[3] = (uint32_t)((uint32_t)x[8] | 0x2000000ULL);
  x[1] = sp;
  x[2] = (uint32_t)(0x2000000ULL);
  x[4] = (uint32_t)(0x2000000ULL);
  x[6] = (uint32_t)(0xffULL);
  v[3] = v[1];
  v[4] = v[0];
  v[6] = v[2];
  v[7] = v[5];
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[3]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb64cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z17xpSetPrimPolyG4FPPmRPhjjjjffffffffi
  x[1] = sp;
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bac14;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4bac14:;
  abort();
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-56))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (8))), 16); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (88))), 2); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (72))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (56))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (40))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (24))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((sp + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((sp + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4bad2c;
  x[9] = x[11] + (x[9] << 3);
  x[11] = (uint32_t)(0x80ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x30000ULL);
  x[22] = x[10] + (1);
  x[19] = x[9] + x[11];
  x[23] = (uint64_t)&LIFT_DATA_AT(0x90fcdcUL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x90fcceUL);
L_4bac9c:;
  x[9] = (uint32_t)((uint32_t)x[8] + (-48));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4bace8;
  x[20] = (uint32_t)((uint32_t)x[8] + (-13));
L_4bacb4:;
  x[1] = sp;
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bbc84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10SysGrpDispEPmPKNS_6OBJECTEi
  x[8] = x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-31))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 12);
L_4bacd4:;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[22] = x[22] + (1);
  if ((uint32_t)x[8] != 0) goto L_4bac9c;
  goto L_4bad2c;
L_4bace8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4bad2c;
  x[9] = 0x4bacb4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[20] = (uint32_t)(0x1fULL);
  switch (x[9]) { case 0x4bacb4ULL: goto L_4bacb4; case 0x4bad08ULL: goto L_4bad08; case 0x4bad14ULL: goto L_4bad14; case 0x4bad1cULL: goto L_4bad1c; case 0x4bad24ULL: goto L_4bad24; case 0x4bad2cULL: goto L_4bad2c; default: abort(); }  // jump table
L_4bad08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x9000ULL);
  goto L_4bacd4;
L_4bad14:;
  x[20] = (uint32_t)(0x20ULL);
  goto L_4bacb4;
L_4bad1c:;
  x[20] = (uint32_t)(0x21ULL);
  goto L_4bacb4;
L_4bad24:;
  x[20] = (uint32_t)(0x22ULL);
  goto L_4bacb4;
L_4bad2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bad54;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_4bad54:;
  abort();
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x30000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x70ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[9] + x[10];
  if (!fz) goto L_4bb01c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  x[0] = sp + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(0x323eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 1); x[23] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGEC1Ev
  x[10] = (uint32_t)(0x138ULL);
  x[8] = 0x7000000000000ULL;
  x[9] = (uint32_t)(0x7ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xc0000ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (98))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (88))), &t, 4); }
  x[0] = sp + (72);
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[23] = x[23] + (-1);
  x[8] = (uint32_t)(0x198ULL);
  x[9] = (uint32_t)(0x120ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = x[22] + x[23] * x[9];
  x[9] = (uint32_t)(0x1d14ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (50));
  x[0] = sp + (72);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (90))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x138ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (90))), &t, 2); }
  x[0] = sp + (72);
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[8] = (uint32_t)(0x198ULL);
  x[9] = (uint32_t)(0x120ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = x[22] + x[23] * x[9];
  x[9] = (uint32_t)(0x1d15ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (250));
  x[0] = sp + (72);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (90))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x138ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (90))), &t, 2); }
  x[0] = sp + (72);
  x[1] = (uint32_t)(0x8ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[8] = (uint32_t)(0x198ULL);
  x[9] = (uint32_t)(0x120ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = x[22] + x[23] * x[9];
  x[9] = (uint32_t)(0x1d16ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (240));
  x[0] = sp + (72);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (90))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x138ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (90))), &t, 2); }
  x[0] = sp + (72);
  x[1] = (uint32_t)(0x9ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (90))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x198ULL);
  x[10] = (uint32_t)(0x120ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 2); }
  x[8] = x[22] + x[23] * x[10];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (58))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (7436))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (68))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (64))), &t, 4); }
  x[1] = sp + (56);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b8684UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7NumDispEPmPKNS_6NUMBERE
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (90))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x138ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (90))), &t, 2); }
  x[0] = sp + (72);
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[1] = sp + (72);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (58))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x120ULL);
  x[9] = x[22] + x[23] * x[9];
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (58))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (7438))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (69))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (64))), &t, 4); }
  x[1] = sp + (56);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b8684UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7NumDispEPmPKNS_6NUMBERE
  x[0] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 4); x[8] = (uint64_t)t; }
L_4bb01c:;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (48))), &t, 8); }
  if ((fn == fv)) goto L_4bb038;
  x[8] = (uint32_t)(0ULL);
  goto L_4bb054;
L_4bb038:;
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x8ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_4bb054:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac40e0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[11] = (uint64_t)t; }
  x[24] = (uint32_t)(0xcULL);
  x[25] = (uint32_t)(0x1e8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  x[20] = (uint32_t)((uint32_t)x[11] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[26] = (uint32_t)(0x130ULL);
  x[8] = x[9] + x[10];
  x[27] = (uint32_t)(0xfffffffffffffffcULL);
  x[28] = (uint32_t)(0x1f8ULL);
  x[1] = sp + (72);
  x[2] = (uint32_t)(0x2000000ULL);
  x[6] = (uint32_t)(0x120ULL);
  x[7] = (uint32_t)(0xfffffffffffffffcULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 4); }
  x[21] = (uint32_t)(0x120ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ea9e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimPolyG4PmRPhjjjjiiiiiiii
  x[22] = (uint32_t)(0x4eULL);
  x[23] = (uint32_t)(0x5eULL);
  x[1] = sp + (72);
  x[2] = (uint32_t)(0x2000000ULL);
  x[6] = (uint32_t)(0x1f8ULL);
  x[7] = (uint32_t)(0xfffffffffffffffcULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ea9e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimPolyG4PmRPhjjjjiiiiiiii
  x[1] = sp + (72);
  x[2] = (uint32_t)(0x2000000ULL);
  x[6] = (uint32_t)(0x1f8ULL);
  x[7] = (uint32_t)(0x5eULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ea9e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimPolyG4PmRPhjjjjiiiiiiii
  x[1] = sp + (72);
  x[2] = (uint32_t)(0x2000000ULL);
  x[6] = (uint32_t)(0x120ULL);
  x[7] = (uint32_t)(0x5eULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ea9e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimPolyG4PmRPhjjjjiiiiiiii
  x[2] = (uint32_t)((uint32_t)x[20] | 0x2000000ULL);
  x[1] = sp + (72);
  x[3] = (uint32_t)(0x130ULL);
  x[4] = (uint32_t)(0xcULL);
  x[5] = (uint32_t)(0xb8ULL);
  x[6] = (uint32_t)(0x42ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ea89cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13xpSetPrimTilePmRPhjiiii
  x[1] = sp + (72);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac40e0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bb218;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_4bb218:;
  abort();
  x[19] = x[0];
  x[0] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  x[0] = x[19];
  abort();
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[0] = sp + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGEC1Ev
  x[8] = (uint32_t)(0xc7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (50))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (51))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[1] = (uint64_t)t; }
  x[0] = sp + (24);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xb0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x30000ULL);
  x[10] = (uint32_t)(0x200ULL);
  x[11] = (uint32_t)(0x201ULL);
  x[20] = x[20] + x[8];
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (42))), &t, 2); }
  x[1] = sp + (24);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4bb344;
  x[0] = sp + (24);
  x[1] = (uint32_t)(0xeULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  x[8] = (uint32_t)(0xa8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x920000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  x[1] = sp + (24);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[8] = (uint32_t)(0xc7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (22))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x12eULL);
  x[9] = (uint32_t)(0x100ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x920000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (23))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[1] = sp + (8);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b8684UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7NumDispEPmPKNS_6NUMBERE
L_4bb344:;
  x[0] = sp + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bb370;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[21] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_4bb370:;
  abort();
  goto L_4bb378;
L_4bb378:;
  x[19] = x[0];
  x[0] = sp + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  x[0] = x[19];
  abort();
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[9] = (uint64_t)t; }
  x[0] = sp + (8);
  x[21] = x[8] + (-1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[23] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGEC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4638UL)), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(0xc7ULL);
  x[9] = (uint32_t)(0x12ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (34))), &t, 1); }
  x[9] = x[22] + x[21] * x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (35))), &t, 1); }
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xb0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x30000ULL);
  x[10] = (uint32_t)(0x200ULL);
  x[11] = (uint32_t)(0x201ULL);
  x[19] = x[23] + x[8];
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (26))), &t, 2); }
  x[1] = sp + (8);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[8] = (uint32_t)(0x12ULL);
  x[8] = x[22] + x[21] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_4bb4ac;
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[11] = (uint32_t)(0x60ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (26))), &t, 2); }
  x[1] = sp + (8);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
L_4bb4ac:;
  x[8] = (uint32_t)(0x12ULL);
  x[8] = x[22] + x[21] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[1] = (uint64_t)t; }
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[11] = (uint32_t)(0x78ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (26))), &t, 2); }
  x[1] = sp + (8);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[8] = (uint32_t)(0x12ULL);
  x[8] = x[22] + x[21] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[1] = (uint64_t)t; }
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[11] = (uint32_t)(0x90ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (26))), &t, 2); }
  x[1] = sp + (8);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bb58c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_4bb58c:;
  abort();
  x[19] = x[0];
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  x[0] = x[19];
  abort();
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[0] = sp + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGEC1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[1] = (uint64_t)t; }
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (26))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xc7ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (34))), &t, 1); }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 28) & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x30000ULL);
  x[0] = x[9] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (35))), &t, 1); }
  x[1] = sp + (8);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bb68c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_4bb68c:;
  abort();
  goto L_4bb694;
L_4bb694:;
  x[19] = x[0];
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  x[0] = x[19];
  abort();
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x12ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4638UL)), 8); x[11] = (uint64_t)t; }
  x[20] = x[0];
  x[0] = sp + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (-18))), 2); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  x[10] = (uint32_t)(0x31a9ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = x[8] + (-4);
  x[8] = x[8] + (-6);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0xfULL);
  x[21] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGEC1Ev
  x[8] = (uint32_t)(0xc7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (34))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (52))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ec8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (35))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[20] = (uint64_t)t; }
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xb0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x30000ULL);
  x[10] = (uint32_t)(0x200ULL);
  x[11] = (uint32_t)(0x201ULL);
  x[20] = x[20] + x[8];
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (26))), &t, 2); }
  x[1] = sp + (8);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
  if ((uint32_t)x[19] == 0) goto L_4bb7f0;
  x[0] = sp + (8);
  x[3] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[19]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7f60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgInitEPNS_7MESSAGEEiii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[11] = (uint32_t)(0x70ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (26))), &t, 2); }
  x[1] = sp + (8);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b80dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MsgDispEPmPKNS_7MESSAGEEb
L_4bb7f0:;
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bb81c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_4bb81c:;
  abort();
  x[19] = x[0];
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp7MESSAGED1Ev
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4b9d40(0x4b9d40UL, (void *)&asm_4b9d40);
