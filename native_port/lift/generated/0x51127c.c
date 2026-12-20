#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp23CampCharacterGraphicOutEP10ACTIONDATA @ 0x41127c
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

static lift_x01 asm_41127c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 11) & 1) == 0) goto L_411450;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38a8UL)), 8); x[21] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_411320;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x4000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x132aULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (94))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD9GetLengthEi
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (16))), &t, 8); }
  x[0] = (uint32_t)(0x18000ULL);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1000ULL);
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (32))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (92))), &t, 2); }
L_411320:;
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4113ac;
L_411324:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_4113e8;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41143c;
  x[20] = x[19] + (16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_411450;
  x[10] = 0x41136cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902664UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902664UL);
  switch (x[10]) { case 0x41136cULL: goto L_41136c; case 0x411460ULL: goto L_411460; case 0x411470ULL: goto L_411470; case 0x4114d8ULL: goto L_4114d8; default: abort(); }  // jump table
L_41136c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_411450;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xaULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x902684UL) + x[8] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (-4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (94))), &t, 1); }
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (2719));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x902684UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD16OpenReadMallocRqEPPvi
  return lift_x01{x[0], x[1]};
L_4113ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (100))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4113cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5800UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4113e8;
L_4113cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_411324;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_411324;
L_4113e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (32))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffbfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3630UL)), 8); x[20] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] != 0) goto L_411450;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 1); }
  goto L_411450;
L_41143c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (94))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (92))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 2); }
L_411450:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_411460:;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (78))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (74))), &t, 2); }
  goto L_411450;
L_411470:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (74))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x64ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-9));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4114ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[14] = (uint64_t)t; }
  goto L_4114f0;
L_4114d8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_411450;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (78))), &t, 1); }
  goto L_411450;
L_4114ec:;
  x[14] = (uint32_t)(0ULL);
L_4114f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025d0UL)), 8); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025d8UL)), 8); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025f0UL)), 8); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025e8UL)), 8); v[4] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025e0UL)), 8); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025c8UL)), 8); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[5] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (76))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e9088UL)), 8); v[5] = (u128)t; }
  x[13] = (uint32_t)(0x43800000ULL);
  x[0] = x[0] & 0xfffffffffffffffcULL;
  x[11] = (uint32_t)(0xffffULL);
  x[12] = (uint32_t)(0x1eULL);
  v[0] = (u128)0x0ULL;
  x[3] = (uint32_t)(0x435e0000ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[15] = (uint32_t)(0x100ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (60))), &t, 8); }
  { uint64_t e = (uint32_t)((uint32_t)x[13]); v[4] = lift_vsplat(e, 2); }
  x[16] = x[10] + (1024);
  x[0] = x[0] | 0x1ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[17] + (134))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[17] + (93))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[17] + (11))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[17] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[17] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[17] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[17] + (92))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (12))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[17] + (72))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(((x[17] + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)(((x[17] + (32))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[17] + (84))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (124))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[17] + (120))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[5] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((x[17] + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[17] + (96))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[17] + (132))), &t, 2); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[17]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[0] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(0xa00ULL);
  x[14] = (uint64_t)(((int64_t)((uint64_t)x[14] << 32)) >> 32) << 3;
  x[0] = x[3] + x[0] * x[2];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[14] << 0))), 8); x[0] = (uint64_t)t; }
  x[0] = x[0] & 0xfffffffffffffffcULL;
  x[0] = x[0] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[17]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[0] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9025f8UL)), 8); v[4] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[1] = (uint64_t)t; }
  x[0] = x[3] + x[0] * x[2];
  x[14] = x[0] + x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[0] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[14]), &t, 8); }
  x[17] = x[1] + (136);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[9]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (144))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (145))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (146))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (228))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (136))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[1] + (148))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902600UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[1] + (188))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902608UL)), 8); v[4] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[1] + (156))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902610UL)), 8); v[3] = (u128)t; }
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[0] = (uint32_t)(0x42580000ULL);
  x[3] = (uint32_t)(0x12ULL);
  x[2] = x[1] + (260);
  x[8] = x[8] | 0x1ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[1] + (270))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (229))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (147))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[1] + (208))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(((x[1] + (168))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)(((x[1] + (168))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[1] + (196))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[1] + (212))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (220))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (136))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)(x[2]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (256))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[5] & 0xffffffffffffffffULL)); memcpy((void *)((x[1] + (248))), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((x[1] + (232))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[1] + (232))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (268))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (128))), 8); x[8] = (uint64_t)t; }
  x[10] = x[1] + (272);
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (136))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  x[17] = (x[17] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[14] + (128))), &t, 8); }
  goto L_411450;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_41127c(0x41127cUL, (void *)&asm_41127c);
