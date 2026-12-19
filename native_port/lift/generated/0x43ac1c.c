#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN18CMenuOptionLicense16loadLicenseTextsEv @ 0x33ac1c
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

static lift_x01 asm_33ac1c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[1] = sp + (16);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (16))), &t, 8); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x8de198UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  if (x[0] == 0) goto L_33ae8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_33ae8c;
  x[20] = x[0];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp) + 8), &t, 8); }
  if ((fn != fv)) goto L_33ae84;
  x[26] = x[20] + x[8];
  x[21] = x[19] + (144);
  x[25] = x[20];
  x[27] = x[20];
  goto L_33aca8;
L_33ac94:;
  if ((uint32_t)x[8] == 0) goto L_33adc0;
L_33ac98:;
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp), &t, 8); }
  if (fc) goto L_33adc0;
L_33aca8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_33ac94;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_33ad2c;
  x[28] = x[25] - x[27];
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  if (fc) goto L_33aef8;
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x16ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_33ad40;
  x[8] = (uint32_t)((uint32_t)x[28] << 1);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_33ad64;
L_33acf0:;
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_33ad10;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_33ad84;
  x[8] = x[0] - x[27];
  x[8] = x[25] + x[8];
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_33ad84;
L_33ad10:;
  x[9] = x[27];
  x[8] = x[0];
L_33ad18:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  x[8] = x[8] + (1);
  if (!fz) goto L_33ad18;
  goto L_33ad68;
L_33ad2c:;
  x[1] = sp + (8);
  x[2] = sp;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x33b95cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE24__emplace_back_slow_pathIJRPKcSC_EEEvDpOT_
  goto L_33ad74;
L_33ad40:;
  x[8] = x[28] + (16);
  x[23] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[23];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[23] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_33acf0;
L_33ad64:;
  x[8] = x[0];
L_33ad68:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (152))), &t, 8); }
L_33ad74:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  x[27] = x[25] + (1);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (8))), &t, 8); }
  goto L_33ac98;
L_33ad84:;
  x[10] = x[28] & 0xffffffffffffffe0ULL;
  x[11] = x[0] + (16);
  x[9] = x[27] + x[10];
  x[8] = x[0] + x[10];
  x[12] = x[27] + (16);
  x[13] = x[10];
L_33ad9c:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 16), 16); v[1] = (u128)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[12] = x[12] + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[11] + (-16))) + 16), &t, 16); }
  x[11] = x[11] + (32);
  if (!fz) goto L_33ad9c;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_33ad18;
  goto L_33ad68;
L_33adc0:;
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if ((!fc || fz)) goto L_33ae84;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_33ae3c;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 8); }
  if (fc) goto L_33af04;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x16ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_33ae50;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_33ae74;
L_33ae00:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_33ae20;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_33aebc;
  x[8] = x[0] - x[27];
  x[8] = x[25] + x[8];
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_33aebc;
L_33ae20:;
  x[9] = x[27];
  x[8] = x[0];
L_33ae28:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  x[8] = x[8] + (1);
  if (!fz) goto L_33ae28;
  goto L_33ae78;
L_33ae3c:;
  x[0] = x[19] + (144);
  x[1] = sp + (8);
  x[2] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x33b95cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE24__emplace_back_slow_pathIJRPKcSC_EEEvDpOT_
  goto L_33ae84;
L_33ae50:;
  x[8] = x[23] + (16);
  x[22] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[22];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[22] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[21] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[21] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_33ae00;
L_33ae74:;
  x[8] = x[0];
L_33ae78:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  x[8] = x[21] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (152))), &t, 8); }
L_33ae84:;
  x[0] = x[20];
  free((void *)x[0]);
L_33ae8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_33af00;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_33aebc:;
  x[10] = x[23] & 0xffffffffffffffe0ULL;
  x[11] = x[0] + (16);
  x[9] = x[27] + x[10];
  x[8] = x[0] + x[10];
  x[12] = x[27] + (16);
  x[13] = x[10];
L_33aed4:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 16), 16); v[1] = (u128)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[12] = x[12] + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[11] + (-16))) + 16), &t, 16); }
  x[11] = x[11] + (32);
  if (!fz) goto L_33aed4;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_33ae28;
  goto L_33ae78;
L_33aef8:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_33af00:;
  abort();
L_33af04:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (152))), &t, 8); }
  abort();
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (152))), &t, 8); }
  abort();
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (152))), &t, 8); }
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CMenuOptionLicense_loadLicenseTexts(CMenuOptionLicense *self)
{
  asm_33ac1c((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_33ac1c(0x33ac1cUL, (void *)&asm_33ac1c);
