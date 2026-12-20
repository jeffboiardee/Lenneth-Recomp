#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap12FileReadFuncEv @ 0x4e0234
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

static lift_x01 asm_4e0234(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4418UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)(0x409cULL);
  x[28] = 0ULL;
  x[27] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0xffffffffffffed40ULL);
  x[20] = (uint32_t)(0x64ULL);
  x[8] = x[23] + x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x911880UL);
  goto L_4e02cc;
L_4e0298:;
  x[0] = x[21] + (8);
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9118beUL);
L_4e02a8:;
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8fa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture22recreateFromTgaSlzFileERPS_PKcbb
L_4e02b0:;
  x[8] = x[23] + x[28];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (624))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (629))), &t, 1); }
  x[27] = (uint32_t)(0x1ULL);
L_4e02c0:;
  x[28] = x[28] + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e06fc;
L_4e02cc:;
  x[19] = x[23] + x[28];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 2); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_4e02c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (630))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4e02c0;
  x[8] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e0310;
  x[9] = 0x4e0298ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x4e0298ULL: goto L_4e0298; case 0x4e02b0ULL: goto L_4e02b0; case 0x4e02fcULL: goto L_4e02fc; case 0x4e03c0ULL: goto L_4e03c0; default: abort(); }  // jump table
L_4e02fc:;
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9118abUL);
  goto L_4e02a8;
L_4e0310:;
  x[21] = x[23] + x[28];
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  if ((fc && !fz)) goto L_4e03f8;
  x[10] = 0x4e033cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x911886UL) + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x911886UL);
  switch (x[10]) { case 0x4e033cULL: goto L_4e033c; case 0x4e0368ULL: goto L_4e0368; case 0x4e0380ULL: goto L_4e0380; case 0x4e03a8ULL: goto L_4e03a8; case 0x4e03d8ULL: goto L_4e03d8; default: abort(); }  // jump table
L_4e033c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (21))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4e03f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (21))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[9]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (629))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 2); x[1] = (uint64_t)t; }
L_4e0368:;
  x[8] = x[23] + x[28];
  x[0] = x[8] + (616);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD16OpenReadMallocRqEPPvi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (629))), &t, 1); }
L_4e0380:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4e0394;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (24))), &t, 1); }
L_4e0394:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4e03f8;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (629))), &t, 1); }
L_4e03a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4e03f0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (24))), &t, 1); }
  goto L_4e03ec;
L_4e03c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac22d8UL)), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x911898UL);
  goto L_4e02a8;
L_4e03d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (21))), &t, 1); }
  x[8] = x[23] + x[28];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (628))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4e06a8;
L_4e03ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[8] = (uint64_t)t; }
L_4e03f0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (629))), &t, 1); }
L_4e03f8:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (628))), 1); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4e0504;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e05a8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e06f0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e06f0;
  x[8] = x[23] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (616))), 8); x[25] = (uint64_t)t; }
  if (x[25] == 0) goto L_4e06b8;
  { int32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); x[0] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  if (x[0] == 0) goto L_4e06c8;
  x[24] = x[0];
  x[0] = x[25];
  x[1] = x[24];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[8] = (uint64_t)t; }
  x[9] = x[24] + (12);
  x[10] = x[24] + (20);
  x[25] = x[24] + (8);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[0] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[9]);
  x[1] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[10] = (uint64_t)t; }
  x[9] = x[25];
  x[8] = (uint32_t)((uint32_t)x[10] & 0x8ULL);
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_4e0488;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  x[9] = x[25] + x[9];
L_4e0488:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x12c4ULL);
  x[0] = x[9] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e04ac;
  x[8] = (uint32_t)(0x180ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x8ULL);
L_4e04ac:;
  if ((uint32_t)x[8] == 0) goto L_4e04b8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  x[25] = x[25] + x[8];
L_4e04b8:;
  x[1] = x[25] + (12);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (616))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[19] + (616))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[24] = (uint64_t)t; }
  x[9] = x[23] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (364))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (626))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (629))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[25] = (uint64_t)t; }
  goto L_4e06f0;
L_4e0504:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e05ec;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e06f0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e06f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4e06f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver9StopMusicEv
  x[8] = x[23] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (616))), 8); x[24] = (uint64_t)t; }
  if (x[24] == 0) goto L_4e0598;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD9GetLengthEi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (624))), 2); x[8] = (uint64_t)t; }
  x[19] = x[25];
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa188UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD19checkFileChangeListEi
  x[5] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  x[1] = x[24];
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  x[25] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13SendMusicWaveEPhjP11CPSCallbackji
L_4e0598:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (629))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (629))), &t, 1); }
  goto L_4e06e8;
L_4e05a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[24] = x[23] + x[28];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (626))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (364))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e06e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (616))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[8] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[24] + (616))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (630))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (628))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e06e4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (624))), &t, 2); }
  x[27] = (uint32_t)(0x1ULL);
  goto L_4e06e4;
L_4e05ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4e06f0;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (630))), &t, 1); }
  x[8] = x[23] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (616))), 8); x[9] = (uint64_t)t; }
  x[24] = x[8] + (616);
  if (x[9] == 0) goto L_4e0674;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (628))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e0674;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[27] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10StartMusicEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x409eULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8f3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e066c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0xffffffffffffffdfULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8f44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12ChangeVolumeEhj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x7fULL);
  x[2] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8f44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12ChangeVolumeEhj
L_4e066c:;
  x[27] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (624))), &t, 2); }
L_4e0674:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15LazyFreeManager8instanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4e06e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0x18ULL);
  x[9] = x[0] + x[10] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (8)), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e06d4;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[11] = x[11] + (8);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  goto L_4e06e0;
L_4e06a8:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (630))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (629))), &t, 1); }
  goto L_4e06f0;
L_4e06b8:;
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (629))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[25] = (uint64_t)t; }
  goto L_4e06f0;
L_4e06c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[25] = (uint64_t)t; }
  goto L_4e06e8;
L_4e06d4:;
  x[0] = x[0] + x[10] * x[13];
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
L_4e06e0:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[24]), &t, 8); }
L_4e06e4:;
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (629))), &t, 1); }
L_4e06e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[24] = (uint64_t)t; }
L_4e06f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4418UL)), 8); x[21] = (uint64_t)t; }
  goto L_4e02c0;
L_4e06fc:;
  if ((uint32_t)x[27] == 0) goto L_4e0780;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x7ULL);
  x[11] = (uint32_t)(0x8ULL);
  x[9] = x[10] + (728);
  x[10] = x[10] + (712);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4e0734;
L_4e071c:;
  x[9] = x[9] + (-16);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[10] = x[10] + (-16);
  if (fz) goto L_4e0780;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_4e071c;
L_4e0734:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4e071c;
  x[12] = 0ULL;
  x[13] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
L_4e0744:;
  x[14] = x[9] + x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 4); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 1); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (13))), 2); x[0] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (16);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (8))), &t, 2); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (-16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (-8))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[14] + (-4))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[14] + (-3))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4e0744;
  goto L_4e071c;
L_4e0780:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4e0234(0x4e0234UL, (void *)&asm_4e0234);
