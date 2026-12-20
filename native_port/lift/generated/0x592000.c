#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x492000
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

static lift_x01 asm_492000(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[20] = x[0] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (88))), 4); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[1] + (-2296));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_492044;
  x[9] = (uint32_t)(0x1e41ULL);
  x[9] = (uint32_t)((uint32_t)x[9] >> ((uint32_t)x[8] & 31));
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_492140;
L_492044:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4920cc;
  x[10] = 0x492068ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904ea4UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904ea4UL);
  switch (x[10]) { case 0x492068ULL: goto L_492068; case 0x4921f8ULL: goto L_4921f8; case 0x492234ULL: goto L_492234; case 0x4922b0ULL: goto L_4922b0; default: abort(); }  // jump table
L_492068:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[9] = (uint64_t)t; }
  x[0] = x[20];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[11] | 0xeULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (134))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (142))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (24))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD16OpenReadMallocRqEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_492580;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_4920b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  goto L_492588;
L_4920cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4922c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (32))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffff1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a7608UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field19RealTimeVRAMInitOneEi
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a7608UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field19RealTimeVRAMInitOneEi
  x[0] = (uint32_t)(0x3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a7608UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field19RealTimeVRAMInitOneEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffeULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  goto L_492588;
L_492140:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(sp), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904f00UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8c8d0UL);
  if ((fc && !fz)) goto L_492314;
  x[12] = 0x49217cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904ea0UL) + (x[10] << 0))), 1); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x904ea0UL);
  switch (x[12]) { case 0x49217cULL: goto L_49217c; case 0x49238cULL: goto L_49238c; case 0x4923a8ULL: goto L_4923a8; case 0x4923b0ULL: goto L_4923b0; default: abort(); }  // jump table
L_49217c:;
  x[8] = x[8] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4925ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[9] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffffff1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (134))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (142))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (24))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8fa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture22recreateFromTgaSlzFileERPS_PKcbb
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_492580;
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (85))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (8))), &t, 1); }
  goto L_4920b4;
L_4921f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1710UL)), 8); x[8] = (uint64_t)t; }
  x[1] = x[19] + (40);
  x[2] = (uint32_t)(0x1000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc628UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CSplitDecompress6DecodeEP8COMPINFOi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_492588;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46af50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field7LoadTIMEPjb
  x[8] = (uint32_t)(0x3ULL);
  goto L_492584;
L_492234:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_492588;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffbffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (32))), &t, 8); }
  if (x[0] == 0) goto L_492580;
  x[1] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (24))), &t, 8); }
  if (x[0] == 0) goto L_492580;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1710UL)), 8); x[8] = (uint64_t)t; }
  x[3] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[2] = (uint64_t)t; }
  x[1] = x[19] + (40);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc584UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CSplitDecompress10InitDecodeEP8COMPINFOP10COMPHEADERPhi
  x[8] = (uint32_t)(0x2ULL);
  goto L_492584;
L_4922b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[8] = (uint32_t)(0x4ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_4922c4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (118))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4922d4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (126))), 2); x[21] = (uint64_t)t; }
  goto L_492438;
L_4922d4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (136))), &t, 2); }
  if ((fn == fv)) goto L_492370;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (126))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  if ((uint32_t)x[9] == 0) goto L_492438;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (124))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[9] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[21] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  goto L_492438;
L_492314:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4923b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(sp), &t, 8); }
  if (x[20] == 0) goto L_492338;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f7f3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPictureD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_492338:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffff1ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  goto L_492588;
L_492370:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (124))), 2); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_492430;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (118))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (126))), &t, 2); }
  goto L_492438;
L_49238c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffffbffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_4923a8:;
  x[10] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_4923b0:;
  x[10] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_4923b8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (118))), 2); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 1) & 1) != 0) goto L_4923cc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (126))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_4924d8;
  goto L_492588;
L_4923cc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (138))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (136))), &t, 2); }
  if ((fn == fv)) goto L_492410;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (126))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
  if ((uint32_t)x[12] == 0) goto L_4924d4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (124))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[13]);
  x[12] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[12]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_4924d8;
  goto L_492588;
L_492410:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (124))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4924cc;
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffffffdULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (118))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (126))), &t, 2); }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_4924d8;
  goto L_492588;
L_492430:;
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (126))), &t, 2); }
  if ((uint32_t)x[21] == 0) goto L_492580;
L_492438:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (-2309));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0x23ULL);
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)(0x46ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[9] + (-2305));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0xb3ULL);
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)(0x64ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8f8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x904ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x4aULL);
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (108))), &t, 4); }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_492588;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4924a8;
  x[4] = (uint32_t)(0x80ULL);
  x[3] = (uint32_t)(0ULL);
  goto L_4924c4;
L_4924a8:;
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4925b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4925b8
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (108))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (108))) + 4), 4); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
L_4924c4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4925b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4925b8
  goto L_492588;
L_4924cc:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (126))), &t, 2); }
  if ((uint32_t)x[10] == 0) goto L_492580;
L_4924d4:;
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_492588;
L_4924d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(sp), &t, 8); }
  if (x[0] == 0) goto L_492588;
  x[8] = x[9] + (x[8] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 4), 4); v[5] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 48) << 8);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (108))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (108))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (60))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (60))) + 4), 4); v[4] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[2] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  x[11] = (uint32_t)(0xa00ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[16] = (u128)(uint64_t)(0x3e800000ULL);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  v[7] = lift_fbits((float)((uint64_t)(v[4] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  x[9] = x[9] + x[10] * x[11];
  x[4] = (uint32_t)(0x8080ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[6]) * lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[7]) * lift_f32(v[16])));
  x[1] = x[9] + (2184);
  x[5] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 41)) >> 48));
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  goto L_492588;
L_492580:;
  x[8] = (uint32_t)(0xffULL);
L_492584:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_492588:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4925b4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4925ac:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_492588;
L_4925b4:;
  abort();
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[24] = (uint32_t)(0x200ULL);
  x[23] = (uint32_t)((uint32_t)x[4]);
  x[19] = (uint32_t)((uint32_t)x[3]);
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[21] = (uint32_t)((uint32_t)x[1]);
  x[22] = x[0];
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0xe1000000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x66ULL);
  x[10] = (uint32_t)(0x64ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = x[8] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 2); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (8)), 2); x[17] = (uint64_t)t; }
  x[22] = x[22] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4927d4;
  x[16] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(((uint32_t)x[19] & 0x3ULL) << 5);
  x[14] = (uint32_t)(0xa00ULL);
  x[15] = (uint32_t)(0x97fULL);
  goto L_492678;
L_492668:;
  x[22] = x[17];
L_49266c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4927d8;
L_492678:;
  x[1] = (uint32_t)((uint32_t)x[17] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4926a8;
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_492758;
  if ((uint32_t)x[17] != 0) goto L_49266c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[17] = (uint64_t)t; }
  x[22] = x[22] + (4);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (14))), &t, 2); }
  goto L_49266c;
L_4926a8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[22] + (4);
  if ((fn != fv)) goto L_492668;
  x[1] = (uint32_t)(0ULL);
  goto L_492734;
L_4926c0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 2); x[2] = (uint64_t)t; }
L_4926c4:;
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[3] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  x[17] = x[17] + (6);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[2] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[2]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[2] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[3] = (uint64_t)t; }
  x[2] = x[9] + x[2] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (2184))), 8); x[2] = (uint64_t)t; }
  x[2] = (x[2] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[3]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[2] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[3] = (uint64_t)t; }
  x[2] = x[9] + x[2] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (2184))), 8); x[4] = (uint64_t)t; }
  x[5] = x[3] + (24);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)(x[8]), &t, 8); }
  x[3] = (x[3] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[2] + (2184))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_492668;
L_492734:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (16))), &t, 2); }
  if (!fz) goto L_4926c0;
  x[2] = (uint32_t)(0x7f40ULL);
  goto L_4926c4;
L_492758:;
  if ((((uint32_t)x[16] >> 0) & 1) == 0) goto L_4927c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[24]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[17] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[16] + (8))), &t, 4); }
  x[13] = x[17] & 0xfffffffffffffffcULL;
  x[13] = x[13] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[16]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  x[13] = x[9] + x[13] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (2184))), 8); x[13] = (uint64_t)t; }
  x[13] = x[13] & 0xfffffffffffffffcULL;
  x[13] = x[13] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[16]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[13] = x[9] + x[13] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (2184))), 8); x[17] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  x[17] = x[1] + (16);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[13] + (2184))), &t, 8); }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[8]), &t, 8); }
L_4927c4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[13] = (uint64_t)t; }
  x[22] = x[22] + (4);
  x[16] = (uint32_t)(0x1ULL);
  goto L_49266c;
L_4927d4:;
  x[11] = (uint32_t)(((uint32_t)x[19] & 0x3ULL) << 5);
L_4927d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0x97fULL);
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[14]);
  x[11] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[24]);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (8))), &t, 4); }
  x[11] = x[13] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[11] = (uint64_t)(int64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  x[11] = x[9] + x[11] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2184))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  x[9] = x[9] + x[10] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2184))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (2184))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_492000(0x492000UL, (void *)&asm_492000);
