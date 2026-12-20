#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZNSt6__ndk16__sortIRNS_6__lessImmEEPmEEvT0_S5_T_ @ 0x2e264c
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

static lift_x01 asm_2e264c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(sp + (-96)), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  x[21] = x[2];
  x[20] = x[1];
  x[19] = x[0];
  x[26] = (uint32_t)(0x1f39ULL);
L_2e2678:;
  x[22] = x[20] + (-8);
  x[27] = x[20] + (-16);
  x[23] = x[19];
L_2e2684:;
  x[9] = x[20] - x[23];
  x[8] = (uint64_t)((int64_t)x[9] >> 3);
  x[19] = x[23];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_2e292c;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xf7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2e2960;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = ((fn != fv)) ? (uint64_t)(x[8] + 1) : (uint64_t)x[8];
  x[10] = x[10] << 2;
  x[10] = x[10] & 0xfffffffffffffff8ULL;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[19] + x[10];
  if ((fn != fv)) goto L_2e2704;
  x[9] = x[8] + (3);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = ((fn != fv)) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  x[8] = x[8] << 1;
  x[8] = x[8] & 0xfffffffffffffff8ULL;
  x[1] = x[19] + x[8];
  x[3] = x[23] + x[8];
  x[0] = x[19];
  x[2] = x[23];
  x[4] = x[22];
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2b6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2e2b6c
L_2e26ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2730;
  x[8] = x[22];
  goto L_2e2754;
L_2e2704:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2860;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e288c;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  goto L_2e26ec;
L_2e2730:;
  x[8] = x[27];
L_2e2734:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2e2828;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[8] = x[8] + (-8);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2734;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8] + (8)), &t, 8); }
  x[8] = x[8] + (8);
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
L_2e2754:;
  x[24] = x[19] + (8);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e27a8;
L_2e2760:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  x[9] = x[24] + (-8);
L_2e2768:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (8)), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e2768;
  x[24] = x[9] + (8);
L_2e2778:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (-8)), 8); x[12] = (uint64_t)t; }
  x[8] = x[8] + (-8);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2778;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2e27a4;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  x[23] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[23]);
  goto L_2e2760;
L_2e27a4:;
  x[24] = x[9];
L_2e27a8:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2e27cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e27cc;
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[23]), &t, 8); }
L_2e27cc:;
  if ((uint32_t)x[0] != 0) goto L_2e2800;
  x[0] = x[19];
  x[1] = x[24];
  x[2] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2cf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk127__insertion_sort_incompleteIRNS_6__lessImmEEPmEEbT0_S5_T_
  x[23] = x[24] + (8);
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[23];
  x[1] = x[20];
  x[2] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2cf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk127__insertion_sort_incompleteIRNS_6__lessImmEEPmEEbT0_S5_T_
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2e2920;
  if ((((uint32_t)x[25] >> 0) & 1) != 0) goto L_2e2684;
L_2e2800:;
  x[8] = x[24] - x[19];
  x[9] = x[20] - x[24];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_2e2908;
  x[0] = x[19];
  x[1] = x[24];
  x[2] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e264cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16__sortIRNS_6__lessImmEEPmEEvT0_S5_T_
  x[23] = x[24] + (8);
  goto L_2e2684;
L_2e2828:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = x[19] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e28c8;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2e2b50;
  x[8] = x[19] + (16);
L_2e2844:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e28c0;
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2e2844;
  goto L_2e2b50;
L_2e2860:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e28b0;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e28b8;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[23]), &t, 8); }
  goto L_2e28a8;
L_2e288c:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e28b8;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_2e28a8:;
  x[0] = (uint32_t)(0x2ULL);
  goto L_2e26ec;
L_2e28b0:;
  x[0] = (uint32_t)(0ULL);
  goto L_2e26ec;
L_2e28b8:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_2e26ec;
L_2e28c0:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (-8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[22]), &t, 8); }
L_2e28c8:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2e2b50;
  x[9] = x[22];
L_2e28d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[11] = (uint64_t)t; }
L_2e28d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (8);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e28d8;
  x[23] = x[8] + (-8);
L_2e28e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (-8)), 8); x[12] = (uint64_t)t; }
  x[9] = x[9] + (-8);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e28e8;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2684;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  goto L_2e28d4;
L_2e2908:;
  x[0] = x[24] + (8);
  x[1] = x[20];
  x[2] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e264cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16__sortIRNS_6__lessImmEEPmEEvT0_S5_T_
  x[20] = x[24];
  goto L_2e2678;
L_2e2920:;
  x[20] = x[24];
  if ((((uint32_t)x[25] >> 0) & 1) == 0) goto L_2e2678;
  goto L_2e2b50;
L_2e292c:;
  x[10] = 0x2e2944ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8c71f8UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8c71f8UL);
  switch (x[10]) { case 0x2e2944ULL: goto L_2e2944; case 0x2e2948ULL: goto L_2e2948; case 0x2e2978ULL: goto L_2e2978; case 0x2e2980ULL: goto L_2e2980; case 0x2e29a0ULL: goto L_2e29a0; case 0x2e29c0ULL: goto L_2e29c0; case 0x2e29c4ULL: goto L_2e29c4; case 0x2e29e0ULL: goto L_2e29e0; case 0x2e29e4ULL: goto L_2e29e4; case 0x2e29e8ULL: goto L_2e29e8; case 0x2e2a04ULL: goto L_2e2a04; case 0x2e2a08ULL: goto L_2e2a08; case 0x2e2a0cULL: goto L_2e2a0c; case 0x2e2a1cULL: goto L_2e2a1c; case 0x2e2a28ULL: goto L_2e2a28; case 0x2e2a2cULL: goto L_2e2a2c; case 0x2e2a34ULL: goto L_2e2a34; case 0x2e2a3cULL: goto L_2e2a3c; case 0x2e2a4cULL: goto L_2e2a4c; case 0x2e2a68ULL: goto L_2e2a68; case 0x2e2a74ULL: goto L_2e2a74; case 0x2e2a78ULL: goto L_2e2a78; case 0x2e2a80ULL: goto L_2e2a80; case 0x2e2a84ULL: goto L_2e2a84; case 0x2e2a90ULL: goto L_2e2a90; case 0x2e2a94ULL: goto L_2e2a94; case 0x2e2a9cULL: goto L_2e2a9c; case 0x2e2ac0ULL: goto L_2e2ac0; case 0x2e2ac8ULL: goto L_2e2ac8; case 0x2e2accULL: goto L_2e2acc; case 0x2e2ad0ULL: goto L_2e2ad0; case 0x2e2ad4ULL: goto L_2e2ad4; case 0x2e2ad8ULL: goto L_2e2ad8; case 0x2e2adcULL: goto L_2e2adc; case 0x2e2ae0ULL: goto L_2e2ae0; case 0x2e2ae8ULL: goto L_2e2ae8; case 0x2e2af0ULL: goto L_2e2af0; case 0x2e2af4ULL: goto L_2e2af4; case 0x2e2af8ULL: goto L_2e2af8; case 0x2e2afcULL: goto L_2e2afc; case 0x2e2b00ULL: goto L_2e2b00; case 0x2e2b04ULL: goto L_2e2b04; case 0x2e2b0cULL: goto L_2e2b0c; case 0x2e2b10ULL: goto L_2e2b10; case 0x2e2b14ULL: goto L_2e2b14; case 0x2e2b18ULL: goto L_2e2b18; case 0x2e2b1cULL: goto L_2e2b1c; case 0x2e2b24ULL: goto L_2e2b24; case 0x2e2b28ULL: goto L_2e2b28; case 0x2e2b2cULL: goto L_2e2b2c; case 0x2e2b4cULL: goto L_2e2b4c; case 0x2e2b50ULL: goto L_2e2b50; default: abort(); }  // jump table
L_2e2944:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (-8))), 8); x[8] = (uint64_t)t; }
L_2e2948:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2b50;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (-8))), &t, 8); }
  goto L_2e2b50;
L_2e2960:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2980;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e299c;
L_2e2978:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[19]), &t, 8); }
  goto L_2e29ac;
L_2e2980:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e29b8;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[19] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[19] + (8))) + 8), &t, 8); }
  if (fc) goto L_2e29bc;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19]) + 8), &t, 8); }
  goto L_2e29bc;
L_2e299c:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e29a0:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19]) + 8), &t, 8); }
  if (fc) goto L_2e29b8;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_2e29ac:;
  x[8] = x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_2e29bc;
L_2e29b8:;
  x[8] = x[10];
L_2e29bc:;
  x[10] = x[19] + (24);
L_2e29c0:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e29c4:;
  if (fz) goto L_2e2b50;
  x[9] = (uint32_t)(0x18ULL);
L_2e29cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2a0c;
  x[13] = x[9];
L_2e29dc:;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
L_2e29e0:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (x[13] << 0))), &t, 8); }
L_2e29e4:;
  if (fz) goto L_2e2a04;
L_2e29e8:;
  x[8] = x[19] + x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-16))), 8); x[8] = (uint64_t)t; }
  x[13] = x[12];
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e29dc;
  x[8] = x[19] + x[12];
  goto L_2e2a08;
L_2e2a04:;
  x[8] = x[19];
L_2e2a08:;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
L_2e2a0c:;
  x[11] = x[10] + (8);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2e2b50;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
L_2e2a1c:;
  x[9] = x[9] + (8);
  x[10] = x[11];
  goto L_2e29cc;
L_2e2a28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[9] = (uint64_t)t; }
L_2e2a2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (-8))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2a34:;
  if (fc) goto L_2e2aa0;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2a3c:;
  if (fc) goto L_2e2ae0;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (-8))), &t, 8); }
  goto L_2e2b50;
L_2e2a4c:;
  x[1] = x[19] + (8);
  x[2] = x[19] + (16);
  x[3] = x[19] + (24);
  x[0] = x[19];
  x[4] = x[22];
  x[5] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
L_2e2a68:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
L_2e2a74:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
L_2e2a78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e2b6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2e2b6c
  return lift_x01{x[0], x[1]};
L_2e2a80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[8] = (uint64_t)t; }
L_2e2a84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2ac4;
L_2e2a90:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2a94:;
  if (fc) goto L_2e2afc;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[19]), &t, 8); }
L_2e2a9c:;
  goto L_2e2b0c;
L_2e2aa0:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2b50;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (-8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2b50;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19]) + 8), &t, 8); }
L_2e2ac0:;
  goto L_2e2b50;
L_2e2ac4:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2ac8:;
  if (fc) goto L_2e2b18;
L_2e2acc:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2ad0:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[19] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[19] + (8))) + 8), &t, 8); }
L_2e2ad4:;
  if (fc) goto L_2e2b1c;
L_2e2ad8:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19]) + 8), &t, 8); }
L_2e2adc:;
  goto L_2e2b1c;
L_2e2ae0:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19]) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (-8))), 8); x[9] = (uint64_t)t; }
L_2e2ae8:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2b50;
L_2e2af0:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_2e2af4:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (-8))), &t, 8); }
L_2e2af8:;
  goto L_2e2b50;
L_2e2afc:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2b00:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19]) + 8), &t, 8); }
L_2e2b04:;
  if (fc) goto L_2e2b18;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_2e2b0c:;
  x[8] = x[9];
L_2e2b10:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (16))), &t, 8); }
L_2e2b14:;
  goto L_2e2b1c;
L_2e2b18:;
  x[8] = x[10];
L_2e2b1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (-8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_2e2b24:;
  if (fc) goto L_2e2b50;
L_2e2b28:;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (16))), &t, 8); }
L_2e2b2c:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (-8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (8))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2b50;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[19] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[19] + (8))) + 8), &t, 8); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2e2b50;
L_2e2b4c:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19]) + 8), &t, 8); }
L_2e2b50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2e264c(0x2e264cUL, (void *)&asm_2e264c);
