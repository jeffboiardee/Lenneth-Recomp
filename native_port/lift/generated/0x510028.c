#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp21CampCharFieldDataReadEP10ACTIONDATA @ 0x410028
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

static lift_x01 asm_410028(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_41009c;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x400ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x100000ULL);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 52)) >> 63));
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (44))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
L_41009c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11c8UL)), 8); x[24] = (uint64_t)t; }
  x[20] = x[19] + (16);
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4100c0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_410104;
L_4100c0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_41052c;
  x[10] = 0x4100e0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902630UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902630UL);
  switch (x[10]) { case 0x4100e0ULL: goto L_4100e0; case 0x410120ULL: goto L_410120; case 0x41016cULL: goto L_41016c; case 0x410174ULL: goto L_410174; default: abort(); }  // jump table
L_4100e0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_41052c;
  x[1] = (uint32_t)(0x1345ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD16OpenReadMallocRqEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4104fc;
  x[8] = (uint32_t)(0x1ULL);
  goto L_410528;
L_410104:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_410104;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[8] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 1); }
L_410120:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5800UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5da8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] != 0) goto L_41052c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_410504;
  x[1] = (uint32_t)(0x12bdULL);
  goto L_410508;
L_41016c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[1] = (uint64_t)t; }
  goto L_4101ac;
L_410174:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (44))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
  x[0] = x[8] + (8);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + x[9];
  x[1] = x[8] + (-4);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[19] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(((x[19] + (24))) + 8), &t, 8); }
L_4101ac:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x410d80UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_410d80
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[10] = (uint64_t)t; }
  x[11] = x[8] + (4);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[19] + (24))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (40))), &t, 4); }
  x[9] = x[9] + x[11];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[19] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[19] + (24))) + 8), &t, 8); }
  if (!fz) goto L_41052c;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[24]), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1800ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[0] = (uint32_t)(0xc00ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902588UL)), 8); v[0] = (u128)t; }
  x[21] = x[0];
  x[0] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  x[0] = sp;
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam10storeImageEPK8PS1_RECTPj
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902620UL)), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe48UL)), 8); x[9] = (uint64_t)t; }
  x[8] = 0ULL;
  goto L_41025c;
L_41024c:;
  x[8] = x[8] + (512);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xc00ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (2);
  if (fz) goto L_41034c;
L_41025c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_41024c;
  x[10] = x[21] + x[8];
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (192))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (192))) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (448))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (448))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (224))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (480))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (480))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (128))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (128))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (384))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (384))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (160))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (160))) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (416))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (416))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (64))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (64))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (320))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (96))) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (352))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (352))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (256))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (256))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (32))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (32))) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (288))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (256))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (256))) + 16), 16); v[2] = (u128)t; }
  v[1] = (v[1] | v[0]);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10] + (256))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (288))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (288))) + 16), 16); v[1] = (u128)t; }
  v[2] = (v[2] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10] + (272))), &t, 16); }
  v[3] = (v[3] | v[0]);
  { u128 t = (u128)(v[3]); memcpy((void *)((x[10] + (288))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (320))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (320))) + 16), 16); v[3] = (u128)t; }
  v[1] = (v[1] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10] + (304))), &t, 16); }
  v[2] = (v[2] | v[0]);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10] + (320))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (352))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (352))) + 16), 16); v[2] = (u128)t; }
  v[3] = (v[3] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[3]); memcpy((void *)((x[10] + (336))), &t, 16); }
  v[1] = (v[1] | v[0]);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10] + (352))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (384))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (384))) + 16), 16); v[1] = (u128)t; }
  v[2] = (v[2] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10] + (368))), &t, 16); }
  v[3] = (v[3] | v[0]);
  { u128 t = (u128)(v[3]); memcpy((void *)((x[10] + (384))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (416))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (416))) + 16), 16); v[3] = (u128)t; }
  v[1] = (v[1] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10] + (400))), &t, 16); }
  v[2] = (v[2] | v[0]);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10] + (416))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (448))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (448))) + 16), 16); v[2] = (u128)t; }
  v[3] = (v[3] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[3]); memcpy((void *)((x[10] + (432))), &t, 16); }
  v[1] = (v[1] | v[0]);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10] + (448))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (480))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (480))) + 16), 16); v[1] = (u128)t; }
  v[2] = (v[2] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10] + (464))), &t, 16); }
  v[2] = (v[3] | v[0]);
  v[1] = (v[1] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (480))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (480))) + 16), &t, 16); }
  goto L_41024c;
L_41034c:;
  x[0] = sp;
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[9] = (uint32_t)(0xaaabULL);
  x[8] = 0ULL;
  v[0] = ((u128)0x1f001f001f001fULL << 64) | 0x1f001f001f001fULL;
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
L_410368:;
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 16); v[1] = (u128)t; }
  { u128 a_ = v[1], r_ = 0; for (int i = 0; i < 8; ++i) { uint64_t e = (uint64_t)(a_ >> (16 * i)) & 0xffffULL; uint64_t o = e >> 5; r_ |= (u128)(o & 0xffffULL) << (16 * i); } v[3] = r_; }  // ushr
  v[2] = (v[1] & v[0]);
  { u128 a_ = v[1], r_ = 0; for (int i = 0; i < 8; ++i) { uint64_t e = (uint64_t)(a_ >> (16 * i)) & 0xffffULL; uint64_t o = e >> 10; r_ |= (u128)(o & 0xffffULL) << (16 * i); } v[1] = r_; }  // ushr
  v[3] = (v[3] & v[0]);
  v[1] = (v[1] & v[0]);
  v[2] = lift_vi(0, v[3], v[2], 16, 8);
  v[1] = lift_vi(0, v[2], v[1], 16, 8);
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[1] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[2] = r; }
  x[10] = (uint32_t)((uint64_t)(v[2] >> 0) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 8) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 8)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 8);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 16) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 16)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 16);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 24) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 24)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 24);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 32) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 32)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 32);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 40) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 40)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 40);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 48) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 48)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 48);
  x[10] = (uint32_t)((uint64_t)(v[2] >> 56) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7fULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] >> 33;
  v[1] = (v[1] & ~((u128)0xffULL << 56)) | ((u128)((uint64_t)((uint32_t)x[10]) & 0xffULL) << 56);
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[1] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[1] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 5) & 0xffffULL)) << (16 * i); } v[1] = r; }
  v[1] = (v[1] | v[2]);
  { u128 a_ = v[2], r_ = 0; for (int i = 0; i < 8; ++i) { uint64_t e = (uint64_t)(a_ >> (16 * i)) & 0xffffULL; uint64_t o = e << 10; r_ |= (u128)(o & 0xffffULL) << (16 * i); } v[2] = r_; }  // shl
  v[1] = (v[1] | v[2]);
  v[2] = lift_vi(3, v[1], 0, 16, 8);
  v[1] = (v[1] | ((((u128)0x8000800080008000ULL) << 64) | (u128)0x8000800080008000ULL));
  v[1] = (v[1] & ~ v[2]);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[21] + (x[8] << 0))), &t, 16); }
  x[8] = x[8] + (16);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xc00ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_410368;
  x[8] = (uint32_t)(0x1f6ULL);
  x[0] = sp;
  x[1] = x[21];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  x[0] = x[21];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-7))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_41052c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[10] = (uint64_t)t; }
  x[9] = 0ULL;
  goto L_4104e0;
L_4104c8:;
  x[11] = (uint32_t)(0x64ULL);
L_4104cc:;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 4); }
L_4104d0:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (48);
  if (fc) goto L_41052c;
L_4104e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4104c8;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4104d0;
  x[11] = (uint32_t)(0x1ULL);
  goto L_4104cc;
L_4104fc:;
  x[8] = (uint32_t)(0x3ULL);
  goto L_410528;
L_410504:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (1278))), 2); x[1] = (uint64_t)t; }
L_410508:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_410524;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffbffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
L_410524:;
  x[8] = (uint32_t)(0xffULL);
L_410528:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 1); }
L_41052c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 12) & 1) == 0) goto L_410554;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xc0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[24]), &t, 2); }
  if ((fn != fv)) goto L_410554;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffefffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
L_410554:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_410588;
  x[9] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x100000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (3072));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4105b0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_410588;
L_41057c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffefffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
L_410588:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4105c0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_4105b0:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_41057c;
  goto L_410588;
L_4105c0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_410028(0x410028UL, (void *)&asm_410028);
