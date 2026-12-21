#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15CDLCItemRecover9ActionBuyEv @ 0x32b540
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

static lift_x01 asm_32b540(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3e8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_32b5c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb23fb8UL)), 8); x[0] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xb23000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xacd000UL);
  if (x[0] == 0) goto L_32b590;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (236))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
L_32b590:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5dbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_32b650;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5dcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32b7b4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5e6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32b83c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7d0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32b994;
L_32b5b0:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 4); }
  goto L_32b994;
L_32b5c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_32b994;
  x[8] = (uint32_t)((uint32_t)x[8]);
  x[10] = 0x32b5e8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8dd778UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8dd778UL);
  switch (x[10]) { case 0x32b5e8ULL: goto L_32b5e8; case 0x32b6ccULL: goto L_32b6cc; case 0x32b6d8ULL: goto L_32b6d8; case 0x32b728ULL: goto L_32b728; default: abort(); }  // jump table
L_32b5e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32b9bc;
L_32b5f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (32);
  x[1] = x[8] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e9eccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEC2ERKS5_
  x[0] = sp + (8);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (32);
  x[2] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f9840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager15setPurchaseInitENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32b63c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_32b63c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (32))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32b718;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_32b718;
L_32b650:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3e8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32b898;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3f2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32b994;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (236))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_32b670;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32b684;
L_32b670:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb23fc0UL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xb23000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
L_32b684:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_32b994;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_32b6a8;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_32b6a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb23fc0UL)), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (4024))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (236))), &t, 4); }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32b948;
  x[8] = (uint32_t)(0x7d0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b6cc:;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b6d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32ba24;
L_32b6e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f88b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager15exePurchaseProcEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_32b994;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32ba8c;
L_32b708:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_32b928;
L_32b718:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b728:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (80))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_32b7a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5e48UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_32b76c;
  x[0] = (uint32_t)(0x594ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2f4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData10StSaveDataC2Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_32b76c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8dd7d8UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[23] << 3))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = x[8] << 3;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8dd784UL) + (x[8] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); x[9] = (uint64_t)t; }
  x[0] = x[20];
  x[8] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[8] & 31));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x324648UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CVPSystemData4SaveEv
L_32b7a4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (48))), &t, 4); }
  goto L_32b994;
L_32b7b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_32b7c0;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (4024))), &t, 8); }
L_32b7c0:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x44200000ULL);
  x[8] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x43c80000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  x[2] = (uint32_t)(0x36b0ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[2] = v[0];
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac56c0UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[22] + (4024))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3be0f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog25createLittleLine1OkButtonEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  x[8] = (uint32_t)(0x5e6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b83c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (236))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_32b85c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb23fc0UL)), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb23000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
L_32b85c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_32b994;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_32b880;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_32b880:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = (uint32_t)(0x7d0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (4024))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (236))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b898:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_32b8a4;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (4024))), &t, 8); }
L_32b8a4:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0x44200000ULL);
  x[8] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x43c80000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  x[2] = (uint32_t)(0x36b0ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[2] = v[0];
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b58UL)), 8); x[8] = (uint64_t)t; }
  x[5] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8]) + 8), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[22] + (4024))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bf130UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog22createRetryYesNoButtonEPKcS1_S1_ii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4024))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  x[8] = (uint32_t)(0x3f2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b928:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f35f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_ConnectProt11getInstanceEv
  x[8] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (8)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_32b960;
  x[0] = x[8] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f1154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_DeviceSystem16isNetworkConnectEPKc
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_32b96c;
  goto L_32b980;
L_32b948:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb23fb0UL)), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 63)) >> 63));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  goto L_32b994;
L_32b960:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f1154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_DeviceSystem16isNetworkConnectEPKc
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_32b980;
L_32b96c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32baf0;
L_32b974:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32b5b0;
L_32b980:;
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x3e8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb23fb0UL)), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb23000UL);
L_32b994:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32bb54;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_32b9bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32b5f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[1] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[1]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1] + (152))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (48))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1] + (80))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (128))), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (144))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a88UL)), 8); x[0] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32b5f8;
L_32ba24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32b6e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[1] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[1]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1] + (152))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (48))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1] + (80))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (128))), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (144))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a88UL)), 8); x[0] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32b6e8;
L_32ba8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32b708;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[20]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (4))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (152))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (80))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (128))), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (144))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a88UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32b708;
L_32baf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32b974;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[20]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (4))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (152))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (80))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[20] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (128))), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (144))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a88UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32b974;
L_32bb54:;
  abort();
  goto L_32bb60;
L_32bb60:;
  x[19] = x[0];
  x[0] = x[20];
  goto L_32bbac;
L_32bbac:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CDLCItemRecover_ActionBuy(CDLCItemRecover *self)
{
  asm_32b540((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_32b540(0x32b540UL, (void *)&asm_32b540);
