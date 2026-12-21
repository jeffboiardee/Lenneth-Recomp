#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15CDLCPriceGetter6ActionEv @ 0x32a560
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

static lift_x01 asm_32a560(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_32a6e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_32a738;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f8UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32a800;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32aab0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32a96c;
L_32a5d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f88b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager15exePurchaseProcEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_32a88c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32aae0;
L_32a5f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_32a614;
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x98ULL);
  x[8] = x[22] + x[8] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (80))), &t, 4); }
L_32a614:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x98ULL);
  x[8] = x[22] + x[8] * x[9];
  x[0] = x[8] + (88);
  x[2] = 0ULL;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32ab44;
L_32a644:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_32a6b4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32ab8c;
L_32a65c:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x98ULL);
  x[8] = x[22] + x[8] * x[9];
  x[0] = x[8] + (88);
  x[8] = x[25] + (152);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32a698;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (152))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[25] + (160))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[25] + (160))) + 8), 8); x[10] = (uint64_t)t; }
  x[11] = x[25] + (153);
  x[12] = x[8] >> 1;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  x[2] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_32a698:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32abd4;
L_32a6a0:;
  x[0] = x[25] + (152);
  x[2] = 0ULL;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_32a6b4:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)(0x98ULL);
  x[8] = x[22] + x[9] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_32a938;
  x[8] = x[8] >> 1;
  if (x[8] == 0) goto L_32a948;
L_32a6d0:;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19]) + 4), &t, 4); }
  goto L_32aab0;
L_32a6e4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32a764;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32a844;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x78ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32aab0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_32a8f4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_32a88c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_32a72c;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_32a72c:;
  x[8] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_32aab0;
L_32a738:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32a9d0;
L_32a748:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f9260UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager4initEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[19]), &t, 4); }
  goto L_32a8e8;
L_32a764:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5748UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x2f0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44160000ULL);
  x[11] = (uint32_t)(0x43c80000ULL);
  x[2] = (uint32_t)(0x70000000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (16))), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8cba67UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8cba7aUL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x8cac9eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bf130UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog22createRetryYesNoButtonEPKcS1_S1_ii
  x[9] = (uint32_t)(0x6eULL);
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (9))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (4))), &t, 4); }
  goto L_32aab0;
L_32a800:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_32a894;
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[10] = (uint32_t)(0x98ULL);
  x[9] = x[22] + x[9] * x[10];
  x[9] = x[9] + (84);
L_32a81c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  x[24] = (uint32_t)((uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32a898;
  x[8] = (uint32_t)((uint32_t)x[24] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (152);
  if (!fz) goto L_32a81c;
  goto L_32a898;
L_32a844:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_32a908;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32a88c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5748UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (4))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (9))), &t, 1); }
  goto L_32aab0;
L_32a88c:;
  x[8] = (uint32_t)(0ULL);
  goto L_32aab0;
L_32a894:;
  x[24] = (uint32_t)((uint32_t)x[8]);
L_32a898:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32aa34;
L_32a8a0:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_32aa9c;
L_32a8a8:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x98ULL);
  x[0] = sp;
  x[8] = x[22] + x[8] * x[9];
  x[1] = x[8] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e9eccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEC2ERKS5_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[0] = (uint64_t)t; }
  x[1] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f96acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager14setRestoreInitENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32a8e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_32a8e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
L_32a8e8:;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (4))), &t, 4); }
  goto L_32aab0;
L_32a8f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_32aaac;
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (4))), &t, 4); }
  goto L_32aab0;
L_32a908:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5748UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (4))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (9))), &t, 2); }
  goto L_32aab0;
L_32a938:;
  x[8] = (uint32_t)(0x98ULL);
  x[8] = x[22] + x[9] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_32a6d0;
L_32a948:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32ac1c;
L_32a950:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f98b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager7releaseEv
  x[9] = (uint32_t)(0x64ULL);
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (4))), &t, 4); }
  goto L_32aab0;
L_32a96c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a5d0;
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
  goto L_32a5d0;
L_32a9d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a748;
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
  goto L_32a748;
L_32aa34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a8a0;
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
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_32a8a8;
L_32aa9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5630UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f98b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_PurchaseManager7releaseEv
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (4))), &t, 4); }
L_32aaac:;
  x[8] = (uint32_t)(0x1ULL);
L_32aab0:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_32ac80;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[25] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_32aae0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a5f0;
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
  goto L_32a5f0;
L_32ab44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a644;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f33ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19AndroidStoreManagerC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5338UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32a644;
L_32ab8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a65c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f33ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19AndroidStoreManagerC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5338UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32a65c;
L_32abd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a6a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f33ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19AndroidStoreManagerC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5338UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb8UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_32a6a0;
L_32ac1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5370UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_32a950;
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
  goto L_32a950;
L_32ac80:;
  abort();
  goto L_32ac8c;
L_32ac8c:;
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0430UL)), 8); x[0] = (uint64_t)t; }
  (void)0;  // __cxa_guard_abort
  x[0] = x[19];
  abort();
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_32acc4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  goto L_32acc0;
L_32acc0:;
  lift_delete((void *)x[0]);
L_32acc4:;
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CDLCPriceGetter_Action(CDLCPriceGetter *self)
{
  asm_32a560((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_32a560(0x32a560UL, (void *)&asm_32a560);
