#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field9CQSetDataEP8CHARDATA @ 0x4a79a8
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

static lift_x01 asm_4a79a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-16)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-16)) + 8), &t, 8); }
  sp = sp + (-16);
  x[29] = sp;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (201))), 1); x[8] = (uint64_t)t; }
  x[9] = x[0] + (x[8] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9]) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x37ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a7a18;
  x[11] = 0x4a79dcULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90ea30UL) + (x[8] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x90ea30UL);
  switch (x[11]) { case 0x4a79dcULL: goto L_4a79dc; case 0x4a79ecULL: goto L_4a79ec; case 0x4a79fcULL: goto L_4a79fc; case 0x4a7a18ULL: goto L_4a7a18; case 0x4a7a88ULL: goto L_4a7a88; case 0x4a7a90ULL: goto L_4a7a90; case 0x4a7a98ULL: goto L_4a7a98; case 0x4a7aa4ULL: goto L_4a7aa4; default: abort(); }  // jump table
L_4a79dc:;
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (152))), &t, 4); }
  goto L_4a7ab4;
L_4a79ec:;
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (156))), &t, 4); }
  goto L_4a7ab4;
L_4a79fc:;
  x[8] = (uint32_t)(((uint32_t)x[9] & 0xffffULL) << 8);
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffff00ULL);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[0] + (152))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[0] + (152))) + 4), &t, 4); }
  goto L_4a7ab4;
L_4a7a18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (199))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4a7ac4;
  x[10] = (uint32_t)((uint32_t)x[8] + (-4));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  if ((fc && !fz)) goto L_4a7ab8;
  x[12] = 0x4a7a48ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90ea68UL) + (x[10] << 0))), 1); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x90ea68UL);
  switch (x[12]) { case 0x4a7a48ULL: goto L_4a7a48; case 0x4a7a88ULL: goto L_4a7a88; case 0x4a7ab8ULL: goto L_4a7ab8; case 0x4a7af4ULL: goto L_4a7af4; case 0x4a7afcULL: goto L_4a7afc; case 0x4a7b04ULL: goto L_4a7b04; case 0x4a7b0cULL: goto L_4a7b0c; case 0x4a7b14ULL: goto L_4a7b14; case 0x4a7b1cULL: goto L_4a7b1c; default: abort(); }  // jump table
L_4a7a48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d90UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4a7b24;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c00UL)), 8); x[11] = (uint64_t)t; }
  x[10] = 0ULL;
L_4a7a64:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a7b28;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (16);
  if (!fc) goto L_4a7a64;
  goto L_4a7b28;
L_4a7a88:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (232))), &t, 4); }
  goto L_4a7ab4;
L_4a7a90:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (198))), &t, 1); }
  goto L_4a7ab4;
L_4a7a98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (202))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xc0ULL);
  goto L_4a7aac;
L_4a7aa4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (202))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
L_4a7aac:;
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (202))), &t, 1); }
L_4a7ab4:;
  x[8] = (uint32_t)(0x1ULL);
L_4a7ab8:;
  x[0] = (uint32_t)((uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (16);
  return lift_x01{x[0], x[1]};
L_4a7ac4:;
  x[10] = (uint32_t)((uint32_t)x[8] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  if ((fc && !fz)) goto L_4a7ab8;
  x[12] = 0x4a7ab8ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90ea88UL) + (x[10] << 1))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x90ea88UL);
  switch (x[12]) { case 0x4a7ab8ULL: goto L_4a7ab8; case 0x4a7aecULL: goto L_4a7aec; case 0x4a7b58ULL: goto L_4a7b58; case 0x4a7b98ULL: goto L_4a7b98; case 0x4a7ba0ULL: goto L_4a7ba0; case 0x4a7c08ULL: goto L_4a7c08; case 0x4a7c28ULL: goto L_4a7c28; case 0x4a7c40ULL: goto L_4a7c40; case 0x4a7c50ULL: goto L_4a7c50; case 0x4a7c58ULL: goto L_4a7c58; case 0x4a7c70ULL: goto L_4a7c70; case 0x4a7c78ULL: goto L_4a7c78; case 0x4a7c8cULL: goto L_4a7c8c; case 0x4a7c9cULL: goto L_4a7c9c; case 0x4a7cb4ULL: goto L_4a7cb4; case 0x4a7d00ULL: goto L_4a7d00; case 0x4a7d08ULL: goto L_4a7d08; case 0x4a7d10ULL: goto L_4a7d10; case 0x4a7d28ULL: goto L_4a7d28; case 0x4a7d40ULL: goto L_4a7d40; case 0x4a7d7cULL: goto L_4a7d7c; case 0x4a7d94ULL: goto L_4a7d94; case 0x4a7d9cULL: goto L_4a7d9c; case 0x4a7db4ULL: goto L_4a7db4; case 0x4a7dfcULL: goto L_4a7dfc; case 0x4a7e18ULL: goto L_4a7e18; case 0x4a7e34ULL: goto L_4a7e34; case 0x4a7e4cULL: goto L_4a7e4c; case 0x4a7e64ULL: goto L_4a7e64; case 0x4a7e84ULL: goto L_4a7e84; case 0x4a7e9cULL: goto L_4a7e9c; case 0x4a7eb4ULL: goto L_4a7eb4; case 0x4a7eccULL: goto L_4a7ecc; case 0x4a7ee4ULL: goto L_4a7ee4; case 0x4a7efcULL: goto L_4a7efc; case 0x4a7f10ULL: goto L_4a7f10; case 0x4a7f28ULL: goto L_4a7f28; case 0x4a7f40ULL: goto L_4a7f40; case 0x4a7f58ULL: goto L_4a7f58; case 0x4a7f60ULL: goto L_4a7f60; case 0x4a7f78ULL: goto L_4a7f78; default: abort(); }  // jump table
L_4a7aec:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (180))), &t, 4); }
  goto L_4a7ab4;
L_4a7af4:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (240))), &t, 4); }
  goto L_4a7ab4;
L_4a7afc:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7b04:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7b0c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (216))), &t, 2); }
  goto L_4a7ab4;
L_4a7b14:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (218))), &t, 2); }
  goto L_4a7ab4;
L_4a7b1c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (220))), &t, 2); }
  goto L_4a7ab4;
L_4a7b24:;
  x[10] = (uint32_t)(0ULL);
L_4a7b28:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a7b38;
L_4a7b30:;
  x[8] = (uint32_t)(0ULL);
  goto L_4a7ab8;
L_4a7b38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c00UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10]);
  x[10] = x[10] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (192))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (208))), &t, 8); }
  goto L_4a7ab4;
L_4a7b58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24a0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4a7fa4;
  x[11] = 0ULL;
  x[12] = x[8] + (8);
L_4a7b78:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a7fa8;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (16);
  if (!fc) goto L_4a7b78;
  goto L_4a7fa8;
L_4a7b98:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (197))), &t, 1); }
  goto L_4a7ab4;
L_4a7ba0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (259))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_4a7ab4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (216))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4a7ab4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[10] = (uint64_t)t; }
  x[11] = x[9] & 0xffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4a7ab4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(~(uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4a7bdc;
  if ((((uint32_t)x[10] >> 12) & 1) == 0) goto L_4a7ab4;
L_4a7bdc:;
  x[11] = x[8] + (x[11] << 3);
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[12] = (uint32_t)(0xefffULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xd7ff0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[12]);
  x[8] = x[8] + x[11];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (208)), &t, 8); }
  x[0] = x[0] + (208);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (36))), &t, 4); }
  goto L_4a7ab4;
L_4a7c08:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (202))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a7ab4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x1ULL) | (((uint32_t)x[9] >> 0) & 0x1ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7c28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x2ULL) | (((uint32_t)x[9] << 1) & 0x2ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_4a7ab4;
  x[9] = (uint32_t)(0xfffffffffffff7f7ULL);
  goto L_4a8000;
L_4a7c40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x4ULL) | (((uint32_t)x[9] << 2) & 0x4ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7c50:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (262))), &t, 1); }
  goto L_4a7ab4;
L_4a7c58:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (265))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] >> 8);
  x[9] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (266))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (267))), &t, 1); }
  goto L_4a7ab4;
L_4a7c70:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (256))), &t, 2); }
  goto L_4a7ab4;
L_4a7c78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_4a7f90;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffbfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7c8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4a7ab4;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (81))), &t, 1); }
  goto L_4a7ab4;
L_4a7c9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x8000ULL) | (((uint32_t)x[9] << 15) & 0x8000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7cb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4a7ab4;
  x[10] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (81))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_4a802c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (152))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[9] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (82))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (82))), &t, 1); }
  goto L_4a7ab4;
L_4a7d00:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (254))), &t, 2); }
  goto L_4a7ab4;
L_4a7d08:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (200))), &t, 1); }
  goto L_4a7ab4;
L_4a7d10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a7ffc;
  x[9] = (uint32_t)(0x880000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7d28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x4ULL) | (((uint32_t)x[9] << 2) & 0x4ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7d40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (82))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a800c;
  x[9] = (uint32_t)((uint32_t)x[10] | 0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (82))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (152))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4a8024;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (262))), &t, 1); }
  goto L_4a7ab8;
L_4a7d7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x400000ULL) | (((uint32_t)x[9] << 22) & 0x400000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7d94:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (188))), &t, 4); }
  goto L_4a7ab4;
L_4a7d9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x80000000ULL) | (((uint32_t)x[9] << 31) & 0x80000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7db4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4a7ab4;
  x[10] = (uint32_t)((uint32_t)x[9] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (83))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[9] >> 4) & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (84))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[9] >> 8) & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (85))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[9] >> 12) & 0xfULL);
  x[9] = (uint32_t)((uint32_t)x[9] >> 24);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (87))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (86))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x498e88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17SetEnemyParamaterEP8CHARDATA
  goto L_4a7ab4;
L_4a7dfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4a7ab4;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (88))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (90))), &t, 2); }
  goto L_4a7ab4;
L_4a7e18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4a7ab4;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (92))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (94))), &t, 2); }
  goto L_4a7ab4;
L_4a7e34:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x20ULL) | (((uint32_t)x[9] << 5) & 0x20ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7e4c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x10000000ULL) | (((uint32_t)x[9] << 28) & 0x10000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7e64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffff6fffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x100000ULL) | (((uint32_t)x[9] << 20) & 0x100000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7e84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a8018;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffe7ffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7e9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x800000ULL) | (((uint32_t)x[9] << 23) & 0x800000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7eb4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x1000000ULL) | (((uint32_t)x[9] << 24) & 0x1000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7ecc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x200ULL) | (((uint32_t)x[9] << 9) & 0x200ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7ee4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x1000ULL) | (((uint32_t)x[9] << 12) & 0x1000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7efc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffe3fffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 14));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7f10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x10ULL) | (((uint32_t)x[9] << 4) & 0x10ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7f28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7f40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x8ULL) | (((uint32_t)x[9] << 3) & 0x8ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7f58:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (277))), &t, 1); }
  goto L_4a7ab4;
L_4a7f60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x40000ULL) | (((uint32_t)x[9] << 18) & 0x40000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a7f78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (248))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x80000ULL) | (((uint32_t)x[9] << 19) & 0x80000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (248))), &t, 4); }
  goto L_4a7ab4;
L_4a7f90:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x7fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (268))), &t, 1); }
  goto L_4a7ab4;
L_4a7fa4:;
  x[11] = (uint32_t)(0ULL);
L_4a7fa8:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a7b30;
  x[10] = (uint32_t)((uint32_t)x[11]);
  x[10] = x[10] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (216))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4a8064;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[12] = (uint64_t)t; }
  x[11] = 0ULL;
L_4a7fdc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a8060;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (48);
  if (!fc) goto L_4a7fdc;
  goto L_4a8064;
L_4a7ffc:;
  x[9] = (uint32_t)(0xffffffffff77ffffULL);
L_4a8000:;
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a800c:;
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (82))), &t, 1); }
  goto L_4a7ab4;
L_4a8018:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffdfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (244))), &t, 4); }
  goto L_4a7ab4;
L_4a8024:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (262))), &t, 1); }
  goto L_4a7ab4;
L_4a802c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (156))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[9] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (28))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (82))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (82))), &t, 1); }
  goto L_4a7ab4;
L_4a8060:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (252))), &t, 2); }
L_4a8064:;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (192))), &t, 2); }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (259))), &t, 1); }
  if (fz) goto L_4a7ab4;
  if (x[8] == 0) goto L_4a7ab4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a7ab4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (244))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xefffULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xd7ff0000ULL);
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[11]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (208)), &t, 8); }
  x[0] = x[0] + (208);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (53))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (51))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 4); }
  goto L_4a7ab4;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4a79a8(0x4a79a8UL, (void *)&asm_4a79a8);
