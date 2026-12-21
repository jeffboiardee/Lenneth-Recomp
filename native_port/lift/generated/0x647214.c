#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x547214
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

static lift_x01 asm_547214(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5472b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1476))), 2); x[9] = (uint64_t)t; }
  x[11] = 0x547264ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9146e0UL) + (x[8] << 1))), 2); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9146e0UL);
  switch (x[11]) { case 0x547264ULL: goto L_547264; case 0x5472d0ULL: goto L_5472d0; case 0x5472ecULL: goto L_5472ec; case 0x547368ULL: goto L_547368; case 0x5473a0ULL: goto L_5473a0; case 0x5473d0ULL: goto L_5473d0; case 0x547624ULL: goto L_547624; case 0x5476ecULL: goto L_5476ec; default: abort(); }  // jump table
L_547264:;
  if ((((uint32_t)x[9] >> 12) & 1) != 0) goto L_547434;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5476ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2504))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5476ec;
  x[1] = (uint32_t)(0x8c5ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52820UL);
  x[22] = (uint32_t)(0x8c5ULL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52820UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5476ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (2504))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (10))), &t, 1); }
  goto L_5476ec;
L_5472b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5476ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (20))), &t, 4); }
  if (!fz) goto L_5476ec;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (10))), &t, 1); }
  goto L_5476ec;
L_5472d0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5476ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (2504))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (10))), &t, 1); }
  goto L_5476ec;
L_5472ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_547300;
  x[8] = (uint32_t)((uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (20))), &t, 4); }
L_547300:;
  if ((uint32_t)x[8] != 0) goto L_5476ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5476ec;
  x[8] = (uint32_t)(0x19ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52820UL)), 8); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8c5ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD9GetLengthEi
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x8c5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa188UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19checkFileChangeListEi
  x[5] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  x[1] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13SendMusicWaveEPhjP11CPSCallbackji
  return lift_x01{x[0], x[1]};
L_547368:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6592))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5476ec;
  x[8] = (uint32_t)(0x1b49ULL);
  x[9] = 0ULL;
  x[11] = x[10] + x[8];
  x[8] = (uint32_t)(0xf0ULL);
L_547384:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_54763c;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x7fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (176);
  if (!fz) goto L_547384;
  goto L_5476e4;
L_5473a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[11] & 0xffffffffULL;
  if ((fn != fv)) goto L_54743c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac47f8UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_547444;
  x[13] = 0ULL;
  x[14] = (uint32_t)(0ULL);
  goto L_5474d8;
L_5473d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5476ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10StartMusicEi
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15LazyFreeManager8instanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52820UL)), 8); x[8] = (uint64_t)t; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[8] == 0) goto L_5476ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[10] = x[0] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_547898;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[11] = x[11] + (8);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (2080))), &t, 8); }
  goto L_5476ec;
L_547434:;
  x[8] = (uint32_t)(0xfULL);
  goto L_5476e8;
L_54743c:;
  x[14] = (uint32_t)(0ULL);
  goto L_547510;
L_547444:;
  x[13] = x[11] & 0xfffffffffffffffeULL;
  x[14] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[16] = x[8] + (1736);
  x[17] = x[13];
  goto L_547498;
L_54745c:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[0] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[1]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[3]);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[0]);
  x[16] = x[16] + (16);
  if (fz) goto L_5474cc;
L_547498:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 8), 8); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (6))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (6))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[1] & 0xfffffffeULL);
  if (!fz) goto L_5474b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 8); x[1] = (uint64_t)t; }
L_5474b8:;
  x[4] = (uint32_t)((uint32_t)x[4] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54745c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[3] = (uint64_t)t; }
  goto L_54745c;
L_5474cc:;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  if (fz) goto L_547510;
L_5474d8:;
  x[15] = x[8] + (1728);
  goto L_5474ec;
L_5474e0:;
  x[13] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_547510;
L_5474ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[13] << 3))), 8); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5474e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 8); x[16] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  goto L_5474e0;
L_547510:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_547538;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5476fc;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_547710;
  x[14] = 0ULL;
  x[13] = (uint32_t)(0ULL);
  goto L_547758;
L_547538:;
  if ((((uint32_t)x[9] >> 12) & 1) != 0) goto L_547550;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52820UL)), 8); x[0] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (2080))), &t, 8); }
L_547550:;
  x[10] = 0xffffffffffffffffULL;
  x[9] = (uint32_t)(0x1b49ULL);
  x[11] = (uint32_t)(0xc4ULL);
L_54755c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_54757c;
  x[10] = x[10] + (-1);
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x80ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (176);
  if (!fz) goto L_54755c;
  goto L_547628;
L_54757c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[12] = (uint32_t)(0xffULL);
  x[10] = (uint32_t)(-(uint32_t)x[10]);
  x[8] = x[8] + x[11];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (140))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (124))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (108))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (92))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (60))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (44))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (28))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (12))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-4))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (-20))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x14ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (-12))), &t, 1); }
  if (fz) goto L_547624;
  x[10] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (-11))), &t, 2); }
  { uint64_t t = (uint64_t)(0x547a0cULL); memcpy((void *)((x[8] + (-20))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6ULL);
  x[11] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1476))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_547610;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x100ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
L_547610:;
  x[10] = (uint32_t)((uint32_t)x[10] | 0x400ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5274cUL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (1476))), &t, 2); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_547628;
L_547624:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
L_547628:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_5476ec;
L_54763c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1480))), 8); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[13] = (uint32_t)(0x1b49ULL);
  x[14] = (uint32_t)(0xffULL);
  x[11] = x[10] + x[8];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (-64))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x40ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + x[9];
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[12] + (x[13] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (-56))), &t, 1); }
  if (fz) goto L_5476e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0098UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_54769c;
  x[11] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (48))), &t, 4); }
L_54769c:;
  x[8] = x[10] + x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3fd8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x180ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (-55))), &t, 2); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (-64))), &t, 8); }
  x[10] = (uint32_t)(0x7c5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (-40))), &t, 4); }
  x[10] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (-53))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (-48))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (-16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (-16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0x543bf0ULL); memcpy((void *)((x[8] + (-24))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2560))), &t, 1); }
  x[9] = 0x543bf0ULL;
L_5476e4:;
  x[8] = (uint32_t)(0x4ULL);
L_5476e8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 1); }
L_5476ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_5476fc:;
  x[13] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_547780;
L_547708:;
  x[14] = (uint32_t)(0ULL);
  goto L_547858;
L_547710:;
  x[14] = x[12] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[16] = x[8] + (1768);
  x[17] = x[14];
L_547724:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 8), 8); x[1] = (uint64_t)t; }
  x[16] = x[16] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 2); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[15] + 1) : (uint64_t)(uint32_t)x[15]);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  if (!fz) goto L_547724;
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[13]);
  if (fz) goto L_547778;
L_547758:;
  x[15] = x[8] + (1760);
L_54775c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[14] << 3))), 8); x[16] = (uint64_t)t; }
  x[14] = x[14] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_54775c;
L_547778:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_547708;
L_547780:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_547794;
  x[11] = 0ULL;
  x[14] = (uint32_t)(0ULL);
  goto L_547820;
L_547794:;
  x[11] = x[10] & 0xfffffffeULL;
  x[14] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[16] = x[8] + (1736);
  x[17] = x[11];
  goto L_5477f8;
L_5477ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (6))), 2); x[2] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_54780c;
L_5477b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[2] & 0xffffULL);
  x[3] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[4] & 0xffffULL);
  x[0] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[0] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[1]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[3] & (uint32_t)x[2]);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[0]);
  x[16] = x[16] + (16);
  if (fz) goto L_547814;
L_5477f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 0), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[16] + (-8))) + 8), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (2016))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (2016))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_5477ac;
  if ((uint32_t)x[1] != 0) goto L_5477b4;
L_54780c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (6))), 2); x[4] = (uint64_t)t; }
  goto L_5477b4;
L_547814:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  if (fz) goto L_547858;
L_547820:;
  x[15] = x[8] + (x[11] << 3);
  x[15] = x[15] + (1728);
  x[10] = x[10] - x[11];
  goto L_54783c;
L_547830:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[15] = x[15] + (8);
  if (fz) goto L_547858;
L_54783c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2016))), 4); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_547830;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  goto L_547830;
L_547858:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5476ec;
  if ((uint32_t)x[14] != 0) goto L_5476ec;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5476ec;
  if ((((uint32_t)x[9] >> 12) & 1) != 0) goto L_5478b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8ef8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12FadeOutMusicEs
  x[8] = (uint32_t)(0x3eULL);
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (20))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (10))), &t, 1); }
  goto L_5476ec;
L_547898:;
  x[8] = (uint32_t)(0x18ULL);
  x[0] = x[0] + x[9] * x[8];
  x[1] = (uint64_t)&LIFT_DATA_AT(0xc52820UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (2080))), &t, 8); }
  goto L_5476ec;
L_5478b4:;
  x[8] = (uint32_t)(0x3ULL);
  goto L_5476e8;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_547214(0x547214UL, (void *)&asm_547214);
