#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field10SetDataSubEPK13LINKTABLEDATAPKvb @ 0x4446f8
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

static lift_x01 asm_4446f8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (16))), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4452a8;
  x[10] = 0x444754ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902ce0UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[21] = x[0];
  x[19] = x[1];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902ce0UL);
  switch (x[10]) { case 0x444754ULL: goto L_444754; case 0x444960ULL: goto L_444960; case 0x444978ULL: goto L_444978; case 0x4449a0ULL: goto L_4449a0; case 0x4449c0ULL: goto L_4449c0; case 0x444a3cULL: goto L_444a3c; case 0x444a58ULL: goto L_444a58; case 0x444af0ULL: goto L_444af0; case 0x444b70ULL: goto L_444b70; case 0x444b9cULL: goto L_444b9c; case 0x444bbcULL: goto L_444bbc; case 0x444bdcULL: goto L_444bdc; case 0x444bf4ULL: goto L_444bf4; case 0x4452a8ULL: goto L_4452a8; default: abort(); }  // jump table
L_444754:;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0000UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
  if (x[0] == 0) goto L_4452a8;
  x[23] = x[0];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (36)), 2); x[8] = (uint64_t)t; }
  x[23] = x[23] + (36);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)(0x80ULL);
  x[25] = (uint32_t)(0x8080ULL);
  x[10] = x[8] & 0xffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[23] + (-10))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[23] + (-12))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  x[8] = x[10] + ((uint64_t)(uint8_t)(uint32_t)x[8] << 3);
  x[26] = x[8] << 3;
  x[20] = x[26] + (504);
  x[19] = x[0];
  x[0] = (uint32_t)(0x1ULL);
  x[1] = x[20];
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cc8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5858UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2180UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac57e8UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2690UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe10UL)), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[4]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d48UL)), 8); x[4] = (uint64_t)t; }
  x[10] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = x[26] + (432);
  x[13] = (uint32_t)(0x47800000ULL);
  x[16] = 0xffffffffffffffffULL;
  x[17] = (uint64_t)&LIFT_DATA_AT(0x902d12UL);
  goto L_44484c;
L_444824:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[6] = (uint64_t)(int64_t)t; }
  x[6] = x[19] + x[6];
  x[5] = x[6] + x[5];
  x[6] = x[0] + x[10];
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[6] + (64))), &t, 8); }
L_444838:;
  x[10] = x[10] + (72);
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (20);
  if (fz) goto L_444c5c;
L_44484c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (-8))), 2); x[5] = (uint64_t)t; }
  x[26] = x[0] + x[10];
  v[0] = lift_fbits((float)((uint32_t)x[5]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[26] + (8))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (-6))), 2); x[6] = (uint64_t)t; }
  v[1] = lift_fbits((float)((uint32_t)x[6]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[26] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (-4))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (16))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (-2))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[26] + (20))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 1); x[7] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[26] + (48))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[26] + (40))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)((x[26] + (52))), &t, 2); }
  x[7] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4448ec;
  x[5] = 0x4448b4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (x[7] << 0))), 1); x[6] = (uint64_t)t; }
  x[5] = x[5] + (x[6] << 2);
  switch (x[5]) { case 0x4448b4ULL: goto L_4448b4; case 0x4448c8ULL: goto L_4448c8; case 0x4448d4ULL: goto L_4448d4; case 0x4448e0ULL: goto L_4448e0; default: abort(); }  // jump table
L_4448b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[1]), &t, 4); }
  goto L_44490c;
L_4448c8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[5] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)(x[3]), &t, 2); }
  goto L_44490c;
L_4448d4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[5] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)(x[4]), &t, 2); }
  goto L_44490c;
L_4448e0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(x[2]), &t, 4); }
  goto L_44490c;
L_4448ec:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44490c;
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)(x[9]), &t, 2); }
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc((lift_f32(v[0]) * 256.0)));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc((lift_f32(v[1]) * 256.0)));
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(x[14]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(x[15]), &t, 4); }
L_44490c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3))), 1); x[6] = (uint64_t)t; }
  x[5] = x[0] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[5] + (56))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[6] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_444934;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[7] = (uint64_t)(int64_t)t; }
  x[6] = x[19] + x[6];
  x[6] = x[6] + x[7];
  goto L_444938;
L_444934:;
  x[6] = 0xffffffffffffffffULL;
L_444938:;
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[5]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[5] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[5] + (24))) + 8), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[5] + (59))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[5] + (57))), &t, 2); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 4); x[5] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444824;
  x[5] = x[0] + x[10];
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[5] + (64))), &t, 8); }
  goto L_444838;
L_444960:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x40000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  goto L_4452a8;
L_444978:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24a0UL)), 8); x[23] = (uint64_t)t; }
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_444d90;
  if (x[19] == 0) goto L_444ea0;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[1] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  goto L_444ea4;
L_4449a0:;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfdd8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  goto L_4452a8;
L_4449c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5088UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_4452a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfdd8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[21]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
  if (x[0] == 0) goto L_4452a8;
  { int32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5878UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  x[8] = x[8] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); x[9] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  x[8] = x[8] + (x[9] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4960UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (28);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x454200UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager16clearBackConRegsEv
  goto L_4452a8;
L_444a3c:;
  x[20] = x[19] + (4);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46af24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16PaletteRectHOSEIEP8PS1_RECT
  x[1] = x[19] + (12);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  goto L_4452a8;
L_444a58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfca8UL)), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4452a8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (360))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_445248;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (364))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_445248;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(sp), &t, 8); }
  x[9] = (uint32_t)(0xaULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = sp;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4bc0UL)), 8); x[21] = (uint64_t)t; }
  x[8] = x[8] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43bc7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18OpenReadMallocDataEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_4452a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1]) + 0), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1]) + 4), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2668UL)), 8); x[25] = (uint64_t)t; }
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_445240;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0xaULL);
  x[25] = x[8] + (8);
  goto L_444c2c;
L_444af0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4452a8;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  if (x[0] == 0) goto L_4452a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[9] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_444b60;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[20] = x[19] + (12);
  x[1] = x[19] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x21ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_444b54;
  x[8] = (uint32_t)(0x20ULL);
  x[0] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[8] = (uint32_t)(0x4014ULL);
  x[9] = (uint32_t)((uint32_t)x[21] + (-32));
  x[10] = (uint32_t)(0xf00000ULL);
  x[1] = x[19] + x[8];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (18))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (12))), &t, 4); }
L_444b54:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[9] = (uint64_t)t; }
L_444b60:;
  x[8] = x[19] + (8);
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_444e10;
  x[20] = x[19] + (12);
  goto L_444e1c;
L_444b70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4452a8;
  x[0] = x[19];
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fead4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress15allocAndDecodeNEPK10COMPHEADERPmi
  if (x[0] == 0) goto L_4452a8;
  x[1] = (uint32_t)((uint32_t)x[20] & 0x1ULL);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x446430UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12TimDataSetupEPhi
  goto L_445234;
L_444b9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_444db4;
  if (x[19] == 0) goto L_444f40;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[1] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  goto L_444f44;
L_444bbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d90UL)), 8); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_444de4;
  if (x[19] == 0) goto L_444fdc;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[1] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  goto L_444fe0;
L_444bdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x100000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  goto L_4452a8;
L_444bf4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[0] = (uint64_t)(int64_t)t; }
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5658UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  if (x[0] == 0) goto L_4452a8;
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[2] = (uint64_t)(int64_t)t; }
  x[1] = x[19];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_4452a8;
L_444c1c:;
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (8);
  if (fz) goto L_445240;
L_444c2c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x17ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444c1c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[8] * x[26];
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 2); x[27] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (360))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (364))), &t, 4); }
  goto L_444c1c;
L_444c5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1478))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_444c88;
  x[12] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[11] & 31));
  x[12] = (uint32_t)(0x4cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_444c9c;
L_444c88:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (396))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (400))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (402))), &t, 2); }
L_444c9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb02134UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444cb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1284))), 2); x[9] = (uint32_t)(int32_t)t; }
L_444cb0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xf4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x140ULL);
  if (fz) goto L_444cd8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1e7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_444cd8;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x18aULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x140ULL);
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_444cd8:;
  x[1] = (uint32_t)(0xe0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431e9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field20vppspFieldInitScreenEii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3388UL)), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + (4);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33b0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2340UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[11] = x[8] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2750UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1480UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] << 16);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  if ((fn != fv)) goto L_4452a8;
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = x[11] + (4);
  x[11] = x[11] + (10);
  x[12] = (uint32_t)(0x100ULL);
L_444d6c:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 1); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (13))), &t, 1); }
  x[10] = x[10] + (16);
  if ((fn != fv)) goto L_444d6c;
  goto L_4452a8;
L_444d90:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[8] = x[23] + (x[8] << 4);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (10))), &t, 1); }
  goto L_444f10;
L_444db4:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x30ULL);
  x[1] = x[0];
  x[8] = x[10] + x[8] * x[9];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (40))), &t, 1); }
  goto L_444fc4;
L_444de4:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feaa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress19AllocExtractBufferNEPK10COMPHEADERi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c00UL)), 8); x[9] = (uint64_t)t; }
  x[1] = x[0];
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 1); }
  goto L_445054;
L_444e10:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[20] = x[8] + (4);
L_444e1c:;
  x[1] = x[8] + (12);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d18UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444e58;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444e58;
  x[8] = (uint32_t)(0ULL);
  goto L_4450dc;
L_444e58:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444e7c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_444e7c;
  x[8] = (uint32_t)(0x1ULL);
  goto L_4450dc;
L_444e7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445074;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445074;
  x[8] = (uint32_t)(0x2ULL);
  goto L_4450dc;
L_444ea0:;
  x[0] = 0ULL;
L_444ea4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb8UL)), 8); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  x[8] = x[23] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (10))), &t, 1); }
  x[8] = x[11] + (x[12] << 4);
  x[11] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (144))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (x[11] << 4);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (136))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[8] << 0))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 1); }
L_444f10:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4452a8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  x[9] = x[23] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 2); }
  goto L_4452a8;
L_444f40:;
  x[0] = 0ULL;
L_444f44:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb8UL)), 8); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(0x30ULL);
  x[8] = x[10] + x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (40))), &t, 1); }
  x[8] = x[13] + (x[14] << 4);
  x[13] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (144))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[13] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  x[11] = x[11] + (x[13] << 4);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[11] + (136))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[11] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 1); }
L_444fc4:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4452a8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4465a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field23RealTexturePaletteSetupEv
  goto L_445064;
L_444fdc:;
  x[0] = 0ULL;
L_444fe0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c00UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb8UL)), 8); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1ULL);
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (8))), &t, 1); }
  x[8] = x[12] + (x[13] << 4);
  x[12] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (144))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[12] = (uint64_t)t; }
  x[8] = x[8] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  x[10] = x[10] + (x[12] << 4);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (136))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 1); }
L_445054:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4452a8;
L_445064:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  goto L_4452a8;
L_445074:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445098;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445098;
  x[8] = (uint32_t)(0x3ULL);
  goto L_4450dc;
L_445098:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4450bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (34))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4450bc;
  x[8] = (uint32_t)(0x4ULL);
  goto L_4450dc;
L_4450bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445234;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (42))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445234;
  x[8] = (uint32_t)(0x5ULL);
L_4450dc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_445234;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 6);
  x[12] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8]);
  if (!fc) goto L_445210;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902cb0UL)), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902cc0UL)), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902cd0UL)), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[16] = (u128)t; }
  x[13] = (uint32_t)((uint32_t)x[12] & 0x7ffffe0ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[7] = lift_vsplat(e, 4); }
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[2] = ((u128)0x1000000010ULL << 64) | 0x1000000010ULL;
  v[3] = ((u128)0x100000001ULL << 64) | 0x100000001ULL;
  x[11] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[13]);
  v[1] = (v[1] & ~((u128)0xffULL << 0)) | ((u128)((uint64_t)((uint32_t)x[14]) & 0xffULL) << 0);
  v[4] = lift_vi(0, v[7], v[4], 32, 4);
  v[5] = lift_vi(0, v[7], v[5], 32, 4);
  v[6] = lift_vi(0, v[7], v[6], 32, 4);
  v[7] = lift_vi(0, v[7], v[16], 32, 4);
  v[16] = ((u128)0x2000000020ULL << 64) | 0x2000000020ULL;
  x[14] = (uint32_t)((uint32_t)x[13]);
  x[15] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
L_445160:;
  v[22] = lift_vi(8, v[3], v[7], 32, 4);
  v[24] = lift_vi(8, v[3], v[5], 32, 4);
  v[17] = lift_vi(0, v[5], v[2], 32, 4);
  v[19] = lift_vi(0, v[7], v[2], 32, 4);
  v[21] = lift_vi(8, v[3], v[6], 32, 4);
  v[23] = lift_vi(8, v[3], v[4], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[24] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[24] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[22] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[22] = r; }
  v[18] = lift_vi(0, v[4], v[2], 32, 4);
  v[20] = lift_vi(0, v[6], v[2], 32, 4);
  v[19] = lift_vi(8, v[3], v[19], 32, 4);
  v[17] = lift_vi(8, v[3], v[17], 32, 4);
  { u128 r = (v[24] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[23] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[24] = r; }
  { u128 r = (v[22] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[21] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[22] = r; }
  v[20] = lift_vi(8, v[3], v[20], 32, 4);
  v[18] = lift_vi(8, v[3], v[18], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[17] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[19] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[19] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[22] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[21] = r; }
  { u128 r = (v[21] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[24] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[21] = r; }
  { u128 r = (v[17] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[18] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[17] = r; }
  { u128 r = (v[19] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[20] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[19] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[19] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[18] = r; }
  { u128 r = (v[18] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[17] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[18] = r; }
  v[7] = lift_vi(0, v[7], v[16], 32, 4);
  v[6] = lift_vi(0, v[6], v[16], 32, 4);
  v[5] = lift_vi(0, v[5], v[16], 32, 4);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[14] = (uint32_t)x[14];
  v[1] = (v[1] | v[21]);
  v[0] = (v[0] | v[18]);
  v[4] = lift_vi(0, v[4], v[16], 32, 4);
  if (!fz) goto L_445160;
  v[0] = (v[0] | v[1]);
  { u128 t = (v[0] >> 64) | (v[0] << 64); v[1] = t; }
  v[0] = (v[0] | v[1]);
  { u128 t = (v[0] >> 32) | (v[0] << 96); v[1] = t; }
  v[0] = (v[0] | v[1]);
  { u128 t = (v[0] >> 16) | (v[0] << 112); v[1] = t; }
  v[0] = (v[0] | v[1]);
  { uint64_t e = (uint64_t)(v[0] >> 8) & 0xffULL; u128 r = 0; for (int k = 0; k < 16; ++k) r |= (u128)e << (8 * k); v[1] = r; }
  v[0] = (v[0] | v[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint64_t)(v[0] >> 0) & 0xffULL);
  if (fz) goto L_445230;
L_445210:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)(0x1ULL);
L_44521c:;
  x[12] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[11] & 31));
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[12]);
  if (!fz) goto L_44521c;
L_445230:;
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)(x[9]), &t, 1); }
L_445234:;
  x[0] = x[19];
  free((void *)x[0]);
  goto L_4452a8;
L_445240:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
L_445248:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (360))), 4); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e09e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib19Lib_CRISoundManager11getInstanceEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (364))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa7ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD15checkFileRealSEEii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0488UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  x[2] = x[9] + (x[8] << 3);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f775cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CPKManager_loadFileID
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4452a8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac51f0UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x86a0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[9] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (x[8] << 2))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
L_4452a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4452d8;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_4452d8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4446f8(0x4446f8UL, (void *)&asm_4446f8);
