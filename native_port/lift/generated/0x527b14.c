#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp19CampSetupItemScrollEP10ACTIONDATA @ 0x427b14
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

static lift_x01 asm_427b14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_427b48;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
  goto L_427d90;
L_427b48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac43d0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0620UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[24] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[25] = x[10] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431158UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp24GetItemExplanationHeightEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_427c68;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_427c68;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[26] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d38UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (35))), &t, 1); }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_427c1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2440))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0xdcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[20]);
  x[11] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (30))), &t, 2); }
  goto L_427c58;
L_427c1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2440))), 8); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xdcULL);
  x[10] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[10] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffefULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
L_427c58:;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_427c68:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 1))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_427c90;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_427c9c;
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_427c90;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c08UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xccULL);
  x[2] = (uint32_t)(0x26ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
L_427c90:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) == 0) goto L_427cc4;
  goto L_427d90;
L_427c9c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xdcULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[20]);
  x[2] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43092cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18ItemExplanationOutEsii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_427d90;
L_427cc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_427d8c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_427d20;
  x[11] = (uint32_t)((uint32_t)x[9] + (-4));
  x[12] = (uint32_t)((uint32_t)x[9] + (4));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x4ULL);
  x[12] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (10))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_427d90;
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffeffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[23]), &t, 4); }
L_427d20:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 12) & 1) != 0) goto L_427da8;
L_427d28:;
  if ((((uint32_t)x[9] >> 14) & 1) == 0) goto L_427e60;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_427e24;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_427e60;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6fULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_427dec;
L_427d8c:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_427d90:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_427da8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_427df8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6fULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_427dec:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  goto L_427d90;
L_427df8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  if ((fn != fv)) goto L_427d28;
  x[8] = (uint32_t)(0xfff0ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 4); }
  goto L_427f84;
L_427e24:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_427e60;
  x[8] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  x[9] = (uint32_t)(0x10ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[23]), &t, 4); }
  goto L_427f84;
L_427e60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_427ec4;
L_427e6c:;
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_427f44;
L_427e70:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[12] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[12] = x[8] + x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e90UL)), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 13) & 1) == 0) goto L_427f08;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 5) & 1) != 0) goto L_427e9c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_427f08;
L_427e9c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_427f08;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 0))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_427f08;
  x[9] = (uint32_t)((uint32_t)x[13] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (x[11] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  goto L_427f34;
L_427ec4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 3) & 1) != 0) goto L_427ed4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_427e6c;
L_427ed4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] + (8));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_427fa0;
  x[9] = (uint32_t)((uint32_t)x[12] + (-8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[13] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[13]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 4));
  goto L_427f78;
L_427f08:;
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_427d90;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_427f1c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_427d90;
L_427f1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_427d90;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (x[11] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
L_427f34:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  goto L_427f84;
L_427f44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_427f54;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_427e70;
L_427f54:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_428010;
  x[9] = (uint32_t)((uint32_t)x[11] + (-8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[12] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 4));
L_427f78:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
L_427f84:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  return lift_x01{x[0], x[1]};
L_427fa0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_427e6c;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_427e6c;
  x[11] = (uint32_t)(~(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_427e6c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[9] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (12))), &t, 2); }
  goto L_427d90;
L_428010:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_427e70;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6fULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  goto L_427d90;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_427b14(0x427b14UL, (void *)&asm_427b14);
