#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field17PauseProcessDebugEb @ 0x4a09d8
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

static lift_x01 asm_4a09d8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x7ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1290))), 2); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac54b8UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] | 0x800ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)((fz) ? 1ULL : 0ULL);
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_4a0a68;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2fe0UL)), 8); x[13] = (uint64_t)t; }
  x[20] = x[0];
  if ((((uint32_t)x[12] >> 12) & 1) != 0) goto L_4a0af0;
  x[14] = (uint32_t)(0ULL);
  if ((((uint32_t)x[12] >> 14) & 1) != 0) goto L_4a0b08;
  goto L_4a0b20;
L_4a0a68:;
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a0a78;
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 1); }
L_4a0a78:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a90UL)), 8); x[24] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[12]);
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a0aa4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[13] + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[24]), &t, 4); }
L_4a0aa4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3560UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28c0UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4cd8UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fc0UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c60UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2040UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0xcULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a0c18;
  if ((((uint32_t)x[12] >> 13) & 1) != 0) goto L_4a0c8c;
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_4a0ca4;
L_4a0ae8:;
  if ((((uint32_t)x[12] >> 12) & 1) != 0) goto L_4a0cbc;
  goto L_4a1188;
L_4a0af0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[14] + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[13]), &t, 4); }
  x[14] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[12] >> 14) & 1) == 0) goto L_4a0b20;
L_4a0b08:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[14] = (uint32_t)x[14];
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[13]), &t, 4); }
  x[14] = (uint32_t)(0x1ULL);
L_4a0b20:;
  if ((uint32_t)x[14] == 0) goto L_4a0b54;
  if ((((uint32_t)x[21] >> 0) & 1) != 0) goto L_4a0b54;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a1670;
  x[10] = 0x4a0b4cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9051a8UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9051a8UL);
  switch (x[10]) { case 0x4a0b4cULL: goto L_4a0b4c; case 0x4a0df0ULL: goto L_4a0df0; case 0x4a0e18ULL: goto L_4a0e18; case 0x4a0e34ULL: goto L_4a0e34; case 0x4a14fcULL: goto L_4a14fc; case 0x4a15a8ULL: goto L_4a15a8; case 0x4a1670ULL: goto L_4a1670; default: abort(); }  // jump table
L_4a0b4c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a2b74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16DebugFlagDataOutEv
  goto L_4a1670;
L_4a0b54:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_4a0d04;
  x[8] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (2))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[13]), &t, 4); }
L_4a0b68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3cf8UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4a0b84;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_4a0e44;
  if ((((uint32_t)x[12] >> 3) & 1) != 0) goto L_4a14ac;
L_4a0b84:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4a0b94;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_4a1670;
L_4a0b94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0380UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_4a0be4;
  x[19] = x[0];
L_4a0ba8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa6d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD6IsReadEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4a0ba8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffff7bdULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_4a0be4:;
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc4e000UL);
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_4a0e64;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x7dULL);
  x[11] = (uint32_t)(0x42480000ULL);
  x[12] = (uint32_t)(0x431c0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1284))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (344))), &t, 4); }
  v[0] = (u128)(uint64_t)((uint32_t)x[12]);
  goto L_4a0e9c;
L_4a0c18:;
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a0d58;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[15] = (uint32_t)((uint32_t)x[14] & (uint64_t)(uint32_t)((uint32_t)x[12] >> 13));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[14] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[14] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[16]);
  if ((((uint32_t)x[15] >> 0) & 1) != 0) goto L_4a0c50;
  if ((uint32_t)x[14] == 0) goto L_4a0c58;
L_4a0c50:;
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[20]), &t, 4); }
L_4a0c58:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[14] = (uint32_t)((uint32_t)x[14] & (uint64_t)(uint32_t)((uint32_t)x[12] >> 12));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[12] = (uint32_t)((uint32_t)x[15] & (uint64_t)(uint32_t)((uint32_t)x[12] >> 14));
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_4a0c80;
  if ((((uint32_t)x[12] >> 0) & 1) == 0) goto L_4a11fc;
L_4a0c80:;
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[19]), &t, 4); }
  goto L_4a11fc;
L_4a0c8c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (16));
  x[13] = (uint32_t)((uint32_t)x[13] & 0x300ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffULL) | (((uint32_t)x[14] >> 0) & 0xffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[21]), &t, 4); }
  if ((((uint32_t)x[12] >> 31) & 1) == 0) goto L_4a0ae8;
L_4a0ca4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (240));
  x[13] = (uint32_t)((uint32_t)x[13] & 0x300ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffULL) | (((uint32_t)x[14] >> 0) & 0xffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[21]), &t, 4); }
  if ((((uint32_t)x[12] >> 12) & 1) == 0) goto L_4a1188;
L_4a0cbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[23]), &t, 4); }
  if (fz) goto L_4a0dc8;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a1188;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[13] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0x300ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[14] = (uint64_t)r; }
  if (fz) goto L_4a1180;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x300ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a1188;
  x[14] = (uint32_t)(0x1ffULL);
  x[13] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[21]), &t, 4); }
  if ((((uint32_t)x[12] >> 14) & 1) != 0) goto L_4a118c;
  goto L_4a11fc;
L_4a0d04:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a1670;
  x[15] = 0x4a0d28ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9051b6UL) + (x[13] << 1))), 2); x[16] = (uint64_t)t; }
  x[15] = x[15] + (x[16] << 2);
  x[14] = (uint64_t)&LIFT_DATA_AT(0x9051b6UL);
  switch (x[15]) { case 0x4a0d28ULL: goto L_4a0d28; case 0x4a0f9cULL: goto L_4a0f9c; case 0x4a0ff8ULL: goto L_4a0ff8; case 0x4a101cULL: goto L_4a101c; case 0x4a1034ULL: goto L_4a1034; case 0x4a113cULL: goto L_4a113c; case 0x4a1670ULL: goto L_4a1670; default: abort(); }  // jump table
L_4a0d28:;
  if ((((uint32_t)x[12] >> 15) & 1) != 0) goto L_4a14cc;
  if ((((uint32_t)x[12] >> 13) & 1) == 0) goto L_4a0b68;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3cf8UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  goto L_4a14f8;
L_4a0d58:;
  if ((((uint32_t)x[12] >> 13) & 1) == 0) goto L_4a0da8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (64));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[13]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[26]), &t, 4); }
  if ((((uint32_t)x[12] >> 31) & 1) == 0) goto L_4a0dac;
L_4a0d74:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)(0x3c0ULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-64));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[26]), &t, 4); }
  if ((((uint32_t)x[12] >> 12) & 1) == 0) goto L_4a0db0;
L_4a0d90:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (256));
  x[13] = (uint32_t)((uint32_t)x[13] & 0x1ffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[25]), &t, 4); }
  if ((((uint32_t)x[12] >> 14) & 1) == 0) goto L_4a11fc;
  goto L_4a0db4;
L_4a0da8:;
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_4a0d74;
L_4a0dac:;
  if ((((uint32_t)x[12] >> 12) & 1) != 0) goto L_4a0d90;
L_4a0db0:;
  if ((((uint32_t)x[12] >> 14) & 1) == 0) goto L_4a11fc;
L_4a0db4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (256));
  x[12] = (uint32_t)((uint32_t)x[12] & 0x1ffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[25]), &t, 4); }
  goto L_4a11fc;
L_4a0dc8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[13] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0x300ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4a1188;
  x[15] = (uint32_t)(0x300ULL);
  x[14] = (uint32_t)(0x1ffULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffULL) | (((uint32_t)x[13] >> 0) & 0xffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(x[21]), &t, 4); }
  if ((((uint32_t)x[12] >> 14) & 1) != 0) goto L_4a118c;
  goto L_4a11fc;
L_4a0df0:;
  x[0] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4e65cUL)), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[8] + (50));
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc4e000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45646cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16DebugMessageMakeEiPKc
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (1628))), &t, 2); }
  goto L_4a1670;
L_4a0e18:;
  x[0] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  goto L_4a165c;
L_4a0e34:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (4))), &t, 4); }
  x[1] = (uint32_t)(0xbULL);
  x[0] = x[20];
  goto L_4a1668;
L_4a0e44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  if (!fn) goto L_4a14fc;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  goto L_4a14f8;
L_4a0e64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1284))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1616))), 8); x[10] = (uint64_t)t; }
  x[9] = x[10] + (x[9] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (344))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
L_4a0e9c:;
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (348))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1478))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1518UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1616))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1616))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabffd8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff70UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00d0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0060UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d80UL)), 8); x[12] = (uint64_t)t; }
  x[0] = (uint32_t)(0x7ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[12]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager10releaseCFMEj
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4e658UL)), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4a0f30;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
L_4a0f30:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4511c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12BaseDataFreev
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x464100UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18BattleDataAreaFreeEb
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4478c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14FreeLinkHeaderEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4512c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16GetHeroineFileNoi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (1280))), &t, 2); }
  x[8] = x[8] + (88);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (96))), &t, 4); }
  x[0] = x[8];
  x[9] = x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4bc0UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x443a50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13InitFieldDataEv
  x[19] = (uint32_t)(0x2ULL);
  goto L_4a1678;
L_4a0f9c:;
  if ((((uint32_t)x[12] >> 15) & 1) != 0) goto L_4a1538;
  if ((((uint32_t)x[12] >> 13) & 1) != 0) goto L_4a15fc;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_4a161c;
  if ((((uint32_t)x[12] >> 3) & 1) != 0) goto L_4a16ac;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a1670;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d50UL)), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (8));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint64_t)(((int64_t)((uint64_t)x[10] << 32)) >> 35);
  x[8] = x[8] & 0x7ULL;
  x[8] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[8] & 31));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] ^ (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a2b74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16DebugFlagDataOutEv
  goto L_4a1670;
L_4a0ff8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[21] = (uint64_t)t; }
  goto L_4a1a14;
L_4a1004:;
  if ((((uint32_t)x[12] >> 15) & 1) != 0) goto L_4a1554;
  if ((((uint32_t)x[12] >> 13) & 1) != 0) goto L_4a1614;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_4a163c;
  if ((((uint32_t)x[12] >> 3) & 1) == 0) goto L_4a1670;
  x[9] = (uint32_t)(0xaULL);
  goto L_4a1640;
L_4a101c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a1670;
  x[8] = (uint32_t)((uint32_t)x[10] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 1); }
  goto L_4a1670;
L_4a1034:;
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_4a1078;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4e65cUL)), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x9ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4e65cUL)), &t, 2); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc4e000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (1628))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[8] + (50));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45646cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16DebugMessageMakeEiPKc
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
L_4a1078:;
  if ((((uint32_t)x[8] >> 13) & 1) == 0) goto L_4a10b8;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4e65cUL)), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x7ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4e65cUL)), &t, 2); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc4e000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (1628))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[8] + (50));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45646cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16DebugMessageMakeEiPKc
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
L_4a10b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a1670;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4e65cUL)), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a1670;
  x[10] = 0x4a1100ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9051c4UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9051c4UL);
  switch (x[10]) { case 0x4a1100ULL: goto L_4a1100; case 0x4a16d4ULL: goto L_4a16d4; case 0x4a1710ULL: goto L_4a1710; case 0x4a1800ULL: goto L_4a1800; case 0x4a1840ULL: goto L_4a1840; case 0x4a1934ULL: goto L_4a1934; case 0x4a1954ULL: goto L_4a1954; case 0x4a1990ULL: goto L_4a1990; case 0x4a19b4ULL: goto L_4a19b4; case 0x4a19e0ULL: goto L_4a19e0; default: abort(); }  // jump table
L_4a1100:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4458UL)), 8); x[24] = (uint64_t)t; }
  x[21] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0x2ULL);
L_4a1110:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 1); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe3b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z7SetItemiiib
  x[23] = x[23] + (3);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x72eULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  if (!fz) goto L_4a1110;
  goto L_4a1670;
L_4a113c:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4a15cc;
  x[8] = (uint32_t)(0ULL);
  if ((((uint32_t)x[12] >> 13) & 1) == 0) goto L_4a1170;
L_4a114c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d8UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x19dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
L_4a1170:;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_4a155c;
  if ((((uint32_t)x[12] >> 3) & 1) != 0) goto L_4a1588;
L_4a1178:;
  if ((uint32_t)x[8] != 0) goto L_4a15a8;
  goto L_4a1670;
L_4a1180:;
  x[13] = (uint32_t)(0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[23]), &t, 4); }
L_4a1188:;
  if ((((uint32_t)x[12] >> 14) & 1) == 0) goto L_4a11fc;
L_4a118c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[23]), &t, 4); }
  if (fz) goto L_4a11d0;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a11fc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[12] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0x300ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[13] = (uint64_t)r; }
  if (fz) goto L_4a11e8;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x300ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a11fc;
  x[13] = (uint32_t)(0xf0ULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[21]), &t, 4); }
  goto L_4a11fc;
L_4a11d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[12] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4a11fc;
  x[12] = (uint32_t)(0x1e0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[23]), &t, 4); }
  goto L_4a11fc;
L_4a11e8:;
  x[14] = (uint32_t)(0x300ULL);
  x[13] = (uint32_t)(0x1e0ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffULL) | (((uint32_t)x[12] >> 0) & 0xffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[21]), &t, 4); }
L_4a11fc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1292))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4a1210;
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 1); }
L_4a1210:;
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_4a1324;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x90e495UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x4a2ce0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_4a2ce0
  x[27] = (uint32_t)(0x8ULL);
  x[0] = sp + (16);
  x[1] = sp + (12);
  x[2] = sp + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43bff0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field8PrintOrgEPcRsS1_
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x90e4aaUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x4a2ce0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_4a2ce0
  x[8] = (uint32_t)(0x10ULL);
  x[0] = sp + (16);
  x[1] = sp + (12);
  x[2] = sp + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43bff0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field8PrintOrgEPcRsS1_
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[4] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[0] = sp + (16);
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x90e4bfUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x4a2ce0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_4a2ce0
  x[0] = sp + (16);
  x[1] = sp + (12);
  x[2] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43bff0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field8PrintOrgEPcRsS1_
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a12e0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a12f8;
  if ((uint32_t)x[8] != 0) goto L_4a1320;
  x[8] = (uint64_t)&LIFT_DATA_AT(0x90e4d0UL);
  goto L_4a1300;
L_4a12e0:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90e4f2UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x45ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  goto L_4a1308;
L_4a12f8:;
  x[8] = (uint64_t)&LIFT_DATA_AT(0x90e4e1UL);
L_4a1300:;
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (32))), &t, 1); }
L_4a1308:;
  x[0] = sp + (16);
  x[1] = sp + (12);
  x[2] = sp + (8);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (16))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43bff0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field8PrintOrgEPcRsS1_
  goto L_4a1324;
L_4a1320:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (16))), &t, 1); }
L_4a1324:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[11] = (uint64_t)t; }
  x[17] = 0x407e000000000000ULL;
  v[2] = (u128)(uint64_t)(x[17]);
  x[8] = (uint32_t)(0x3ULL);
  x[12] = (uint32_t)(0x5ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x905190UL)), 8); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((uint32_t)x[9] & 0x3ULL) << 7);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[13] >> 6) & 0xfULL));
  x[13] = (uint32_t)((uint32_t)x[14] << 6);
  x[14] = (uint32_t)(0x8080ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x1c800000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 4); v[5] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (8))), &t, 4); }
  x[14] = (uint32_t)(0x437f0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (76))), &t, 4); }
  x[14] = (uint32_t)(0x1ffULL);
  v[4] = (u128)0x0ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (92))), &t, 2); }
  x[14] = (uint32_t)(0xffffULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (48))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (134))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (68))), &t, 8); }
  v[3] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[3] = lift_dbits((double)lift_f32(v[3]));
  x[16] = (uint32_t)(0x43800000ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x3fULL) | (((uint32_t)x[15] >> 4) & 0x3fULL));
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  v[2] = lift_dbits((lift_f64(v[3]) / lift_f64(v[2])));
  { uint64_t e = (uint32_t)((uint32_t)x[16]); v[4] = lift_vsplat(e, 2); }
  x[16] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[17] + (116))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[17] + (116))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f64(v[2])));
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[12]));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[17] + (132))), &t, 2); }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[19] = (uint32_t)(0x1ULL);
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[17]), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[17] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[17] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (88))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[17] + (102))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[17] + (94))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[17] + (110))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[17] + (124))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[17] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[17] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[17] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[17] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[17] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[17] + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[17] + (80))) + 4), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa00ULL);
  x[8] = x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[13] = x[9] + (136);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[12] + (x[8] << 0))), &t, 8); }
  goto L_4a1678;
L_4a14ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 4); }
  if ((fn == fv)) goto L_4a14f8;
  goto L_4a14fc;
L_4a14cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  if ((!fz && fn == fv)) goto L_4a14fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3cf8UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_4a14f8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
L_4a14fc:;
  x[0] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d0UL)), 8); x[23] = (uint64_t)t; }
  x[1] = (uint32_t)(0xcULL);
  x[2] = 0ULL;
  x[21] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45646cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16DebugMessageMakeEiPKc
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[8] + (100));
  goto L_4a1668;
L_4a1538:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d50UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x7ffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  goto L_4a16c8;
L_4a1554:;
  x[9] = (uint32_t)(0xffULL);
  goto L_4a1640;
L_4a155c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d8UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x19dULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-10));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[12] >> 3) & 1) == 0) goto L_4a1178;
L_4a1588:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d8UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (10));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x19dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
L_4a15a8:;
  x[0] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d8UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x12ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_4a1664;
L_4a15cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d8UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x19dULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[12] >> 13) & 1) == 0) goto L_4a1170;
  goto L_4a114c;
L_4a15fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d50UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7feULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  goto L_4a16c8;
L_4a1614:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4a1640;
L_4a161c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d50UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-10));
  x[9] = (uint32_t)((uint32_t)x[9] + (2038));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  goto L_4a16c8;
L_4a163c:;
  x[9] = (uint32_t)(0xf6ULL);
L_4a1640:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 1); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x7ULL);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (104))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x453e18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13FldMesManager6getCFMEj
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
L_4a165c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xeULL);
L_4a1664:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
L_4a1668:;
  x[2] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45646cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16DebugMessageMakeEiPKc
L_4a1670:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x45a2f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage15DebugMessageOutEv
L_4a1678:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a1a0c;
  x[0] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_4a16ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d50UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (10));
  x[9] = (uint32_t)((uint32_t)x[9] + (-2038));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x7ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
L_4a16c8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a2b74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16DebugFlagDataOutEv
  goto L_4a1670;
L_4a16d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4458UL)), 8); x[24] = (uint64_t)t; }
  x[21] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0x2ULL);
L_4a16e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x63ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 1); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe3b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z7SetItemiiib
  x[23] = x[23] + (3);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x72eULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  if (!fz) goto L_4a16e4;
  goto L_4a1670;
L_4a1710:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9051a0UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x1224ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa09ULL);
  x[9] = x[8] + x[9];
  x[11] = x[8] + (396);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (160))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (168))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[11]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (404))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (632))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (640))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (472))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (876))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (1104))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1112))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (944))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1348))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (1576))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1584))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (1416))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1820))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (2048))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2056))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (1888))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2292))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (2520))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2528))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (2360))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2764))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (2992))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (3000))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (2832))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (3236))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (3464))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (3472))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (3304))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (3708))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (3936))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (3944))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (3776))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (3784))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (4408))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4416))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (4880))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4888))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[9] + (472))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (480))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (5352))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (5360))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[9] + (944))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (952))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (5824))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (5832))), &t, 2); }
  goto L_4a1670;
L_4a1800:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc0bULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xe0d0000ULL);
  x[11] = (uint32_t)(0xfULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x19ULL);
  x[10] = x[10] + (160);
L_4a1820:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (8))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (4))), &t, 1); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[10] = x[10] + (236);
  if (!fz) goto L_4a1820;
  goto L_4a1670;
L_4a1840:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x905198UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x1224ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x104cULL);
  x[9] = x[8] + x[9];
  x[10] = x[8] + (396);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (168))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (160))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (404))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[10]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (640))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (632))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (876))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (472))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1112))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (1104))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1348))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (944))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1584))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (1576))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1820))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (1416))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (2056))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (2048))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (2292))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (1888))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (2528))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (2520))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (2764))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (2360))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (3000))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (2992))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (3236))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (2832))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (3472))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (3464))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (3708))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (3304))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (3944))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (3936))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (x[11] << 0))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4180))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[10] + (3776))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4416))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (4408))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4652))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4888))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (4880))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (5124))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[9] + (472))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (5360))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (5352))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (5596))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[9] + (944))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (5832))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (5824))), &t, 8); }
  goto L_4a1670;
L_4a1934:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (257);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  goto L_4a1670;
L_4a1954:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x19ULL);
  x[9] = x[9] + (217);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4a1988;
L_4a1974:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[9] = x[9] + (236);
  if (fz) goto L_4a1670;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4a1974;
L_4a1988:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
  goto L_4a1974;
L_4a1990:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x9680ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x980000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (32))), &t, 4); }
  goto L_4a1670;
L_4a19b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x122eULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[8] + x[9];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  goto L_4a1670;
L_4a19e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x435fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x3b990000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)(0x86a0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x10000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (360))), &t, 4); }
  goto L_4a1670;
L_4a1a0c:;
  abort();
L_4a1a14:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  goto L_4a1004;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4a09d8(0x4a09d8UL, (void *)&asm_4a09d8);
