#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN11CDecompress11DecodeLZRunEPKhPhi @ 0x3ff468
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

static lift_x01 asm_3ff468(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp + (-16)), &t, 8); }
  sp = sp + (-16);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3ffc8c;
  x[9] = (uint32_t)(0ULL);
  x[8] = x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0);
  x[11] = (uint32_t)(0x1ULL);
  x[12] = (uint32_t)(0x2ULL);
  x[13] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[10] = (uint64_t)&LIFT_DATA_AT(0x901eecUL);
  if (!fz) goto L_3ff4bc;
  goto L_3ff4cc;
L_3ff49c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  x[16] = x[1];
L_3ff4a8:;
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[14];
  if (fc) goto L_3ffc8c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  if (fz) goto L_3ff4cc;
L_3ff4bc:;
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[14] = x[0] + (1);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3ff49c;
  goto L_3ff4dc;
L_3ff4cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[9] = (uint64_t)t; }
  x[0] = x[0] + (1);
  x[11] = (uint32_t)(0x8ULL);
  x[14] = x[0] + (1);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3ff49c;
L_3ff4dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[15] << 8);
  x[2] = (uint32_t)((uint32_t)x[15] >> 4);
  x[3] = x[16] & 0xf00ULL;
  x[16] = (uint32_t)((uint32_t)x[2] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[3] | x[17];
  if ((fc && !fz)) goto L_3ff544;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3ff558;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3ff56c;
  x[14] = 0x3ff520ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[2] << 1))), 2); x[16] = (uint64_t)t; }
  x[14] = x[14] + (x[16] << 2);
  switch (x[14]) { case 0x3ff520ULL: goto L_3ff520; case 0x3ff74cULL: goto L_3ff74c; case 0x3ff778ULL: goto L_3ff778; case 0x3ff7acULL: goto L_3ff7ac; case 0x3ff7e8ULL: goto L_3ff7e8; case 0x3ff82cULL: goto L_3ff82c; case 0x3ff878ULL: goto L_3ff878; case 0x3ff8ccULL: goto L_3ff8cc; case 0x3ff928ULL: goto L_3ff928; case 0x3ff98cULL: goto L_3ff98c; case 0x3ff9f8ULL: goto L_3ff9f8; case 0x3ffa6cULL: goto L_3ffa6c; case 0x3ffae8ULL: goto L_3ffae8; case 0x3ffb6cULL: goto L_3ffb6c; case 0x3ffbf8ULL: goto L_3ffbf8; default: abort(); }  // jump table
L_3ff520:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (3);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (2))), &t, 1); }
  goto L_3ff740;
L_3ff544:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3ff574;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[17] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (19));
  goto L_3ff580;
L_3ff558:;
  x[14] = -x[15];
L_3ff55c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[14] << 0))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[16] = (uint32_t)x[16];
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  if (!fz) goto L_3ff55c;
L_3ff56c:;
  x[16] = x[1];
  goto L_3ff740;
L_3ff574:;
  x[14] = (uint32_t)((uint32_t)x[3] >> 8);
  x[15] = (uint32_t)((uint32_t)x[14] + (3));
  x[14] = x[0];
L_3ff580:;
  x[0] = (uint32_t)((uint32_t)x[17]);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xff00ULL) | (((uint32_t)x[17] << 8) & 0xff00ULL));
  { uint64_t q = (uint64_t)((uint32_t)x[0] & 0xffffULL) * 0x1000100010001ULL; v[0] = ((u128)q << 64) | q; }
  if ((((uint32_t)x[1] >> 0) & 1) != 0) goto L_3ff5bc;
  x[2] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[12]));
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  x[16] = (uint32_t)((uint32_t)x[16] >> 1);
  x[4] = (uint32_t)((uint32_t)x[16] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3ff5fc;
  x[3] = (uint32_t)(0ULL);
  x[16] = x[1];
  goto L_3ff634;
L_3ff5bc:;
  x[2] = x[1];
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[2]), &t, 1); }
  x[2] = x[2] + (1);
  if ((((uint32_t)x[15] >> 0) & 1) != 0) goto L_3ff658;
  x[4] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[13]));
  x[3] = (uint32_t)((uint32_t)x[3] + (-2));
  x[3] = (uint32_t)((uint32_t)x[3] >> 1);
  x[16] = (uint32_t)((uint32_t)x[15] + (-3));
  x[6] = (uint32_t)((uint32_t)x[3] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[16] & 0xfffffffeULL);
  if ((fc && !fz)) goto L_3ff67c;
  x[5] = (uint32_t)(0x1ULL);
  x[16] = x[2];
  goto L_3ff6bc;
L_3ff5fc:;
  x[5] = x[4] & 0xfffffff0ULL;
  x[3] = (uint32_t)((uint32_t)x[5] << 1);
  x[16] = x[1] + (x[5] << 1);
  x[6] = x[1] + (16);
  x[7] = x[5];
L_3ff610:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[6] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[6] + (-16))) + 16), &t, 16); }
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[7] = (uint64_t)r; }
  x[6] = x[6] + (32);
  if (!fz) goto L_3ff610;
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ff634;
  x[0] = x[1] + (x[5] << 1);
  x[0] = x[0] + (-2);
  goto L_3ff648;
L_3ff634:;
  x[3] = (uint32_t)((uint32_t)x[3] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[16]), &t, 2); }
  x[16] = x[16] + (2);
  if ((fn != fv)) goto L_3ff634;
  x[0] = x[16] + (-2);
L_3ff648:;
  x[1] = (uint32_t)((uint32_t)x[15] & 0x1ffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3ff6dc;
  goto L_3ff73c;
L_3ff658:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[16] = (uint32_t)((uint32_t)x[16] + (-2));
  x[16] = (uint32_t)((uint32_t)x[16] >> 1);
  x[16] = (uint32_t)((uint32_t)x[16] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3ff6ec;
  x[17] = (uint32_t)(0x1ULL);
  goto L_3ff728;
L_3ff67c:;
  x[7] = x[6] & 0xfffffff0ULL;
  x[5] = (uint32_t)(0x1ULL);
  x[19] = (uint32_t)((uint32_t)x[7] >> 4);
  x[16] = x[2] + (x[7] << 1);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffffffe0ULL) | (((uint32_t)x[19] << 5) & 0xffffffe0ULL));
  x[1] = x[1] + (17);
  x[19] = x[7];
L_3ff698:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (-16))) + 16), &t, 16); }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[19] = (uint64_t)r; }
  x[1] = x[1] + (32);
  if (!fz) goto L_3ff698;
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ff6bc;
  x[0] = x[2] + (x[7] << 1);
  x[0] = x[0] + (-2);
  goto L_3ff6d0;
L_3ff6bc:;
  x[5] = (uint32_t)((uint32_t)x[5] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[16]), &t, 2); }
  x[16] = x[16] + (2);
  if ((fn != fv)) goto L_3ff6bc;
  x[0] = x[16] + (-2);
L_3ff6d0:;
  x[1] = (uint32_t)((uint32_t)x[3] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3ff73c;
L_3ff6dc:;
  x[15] = x[0] + (3);
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[16]), &t, 1); }
  x[16] = x[15];
  goto L_3ff73c;
L_3ff6ec:;
  x[3] = x[16] & 0xfffffff0ULL;
  x[17] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)((uint32_t)x[3] >> 4);
  x[2] = x[2] + (x[3] << 1);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xffffffe0ULL) | (((uint32_t)x[4] << 5) & 0xffffffe0ULL));
  x[1] = x[1] + (17);
  x[4] = x[3];
L_3ff708:;
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[1] + (-16))) + 16), &t, 16); }
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  x[1] = x[1] + (32);
  if (!fz) goto L_3ff708;
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ff728;
  x[16] = x[2];
  goto L_3ff73c;
L_3ff728:;
  x[16] = x[2];
L_3ff72c:;
  x[17] = (uint32_t)((uint32_t)x[17] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[16]), &t, 2); }
  x[16] = x[16] + (2);
  if ((fn != fv)) goto L_3ff72c;
L_3ff73c:;
  x[0] = x[14];
L_3ff740:;
  x[14] = x[0] + (2);
  x[1] = x[16];
  goto L_3ff4a8;
L_3ff74c:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (4);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (3))), &t, 1); }
  goto L_3ff740;
L_3ff778:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (5);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (4))), &t, 1); }
  goto L_3ff740;
L_3ff7ac:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (6);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (5))), &t, 1); }
  goto L_3ff740;
L_3ff7e8:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (7);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (6))), &t, 1); }
  goto L_3ff740;
L_3ff82c:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (8);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (7))), &t, 1); }
  goto L_3ff740;
L_3ff878:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (9);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (8))), &t, 1); }
  goto L_3ff740;
L_3ff8cc:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (10);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (9))), &t, 1); }
  goto L_3ff740;
L_3ff928:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (11);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (10))), &t, 1); }
  goto L_3ff740;
L_3ff98c:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (12);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (11))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (11))), &t, 1); }
  goto L_3ff740;
L_3ff9f8:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (13);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (11))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (12))), &t, 1); }
  goto L_3ff740;
L_3ffa6c:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (14);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (11))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (13))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (13))), &t, 1); }
  goto L_3ff740;
L_3ffae8:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (15);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (11))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (13))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (14))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (14))), &t, 1); }
  goto L_3ff740;
L_3ffb6c:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (16);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (11))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (13))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (14))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (15))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (15))), &t, 1); }
  goto L_3ff740;
L_3ffbf8:;
  x[14] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  x[16] = x[1] + (17);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (11))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (13))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (14))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (15))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (15))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (16))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (16))), &t, 1); }
  goto L_3ff740;
L_3ffc8c:;
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (16);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined8 CDecompress_DecodeLZRun(uchar *param_1,uchar *param_2,int param_3)
{
  return (undefined8)asm_3ff468((uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3ff468(0x3ff468UL, (void *)&asm_3ff468);
