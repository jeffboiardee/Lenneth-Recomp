#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_format_number @ 0x858128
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

static lift_x01 asm_858128(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  x[7] = x[0];
  x[0] = x[1] + (-1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (-1))), &t, 1); }
  if ((!fc || fz)) goto L_8581b8;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = 0xccccccccccccccccULL;
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[15] = (uint32_t)(0x0ULL);
  x[6] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x0ULL);
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[11] = x[11] + (1);
  x[14] = (uint32_t)(0x30ULL);
  x[13] = (uint32_t)(0x2eULL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x965f60UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x965f70UL);
L_858174:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8581bc;
  x[3] = 0x0ULL;
L_858180:;
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  if ((uint32_t)x[9] == 0) goto L_8581a4;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8581a4;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8581b8;
  if ((uint32_t)x[15] == 0) goto L_858258;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  x[0] = x[0] + (-1);
L_8581a4:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8581b8;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_858174;
  if (x[3] != 0) goto L_858174;
L_8581b8:;
  return lift_x01{x[0], x[1]};
L_8581bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 0))), 1); x[4] = (uint64_t)t; }
  x[5] = 0x8581ccULL;
  x[4] = x[5] + ((uint64_t)(int64_t)(int8_t)(uint32_t)x[4] << 2);
  switch (x[4]) { case 0x8581ccULL: goto L_8581cc; case 0x8581d0ULL: goto L_8581d0; case 0x8581ecULL: goto L_8581ec; case 0x8581f0ULL: goto L_8581f0; case 0x85821cULL: goto L_85821c; default: abort(); }  // jump table
L_8581cc:;
  x[6] = (uint32_t)(0x2ULL);
L_8581d0:;
  x[4] = x[3] & 0xfULL;
  x[5] = x[10] + (16);
  x[0] = x[0] + (-1);
  x[3] = x[3] >> 4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (x[4] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[0]), &t, 1); }
  goto L_858180;
L_8581ec:;
  x[6] = (uint32_t)(0x2ULL);
L_8581f0:;
  x[5] = (uint64_t)(((unsigned __int128)(uint64_t)x[3] * (uint64_t)x[11]) >> 64);
  x[8] = x[10] + (16);
  x[0] = x[0] + (-1);
  x[5] = x[5] >> 3;
  x[4] = x[5] << 3;
  x[4] = x[4] + (x[5] << 1);
  x[4] = x[3] - x[4];
  x[3] = x[5];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[4] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[0]), &t, 1); }
  goto L_858180;
L_85821c:;
  x[4] = (uint64_t)(((unsigned __int128)(uint64_t)x[3] * (uint64_t)x[11]) >> 64);
  x[4] = x[4] >> 3;
  x[5] = x[4] << 3;
  x[4] = x[5] + (x[4] << 1);
  if ((uint32_t)x[15] == 0) goto L_85826c;
  x[4] = x[3] - x[4];
L_858234:;
  x[5] = x[10] + (16);
  x[0] = x[0] + (-1);
  x[15] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (x[4] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[0]), &t, 1); }
L_858248:;
  x[3] = (uint64_t)(((unsigned __int128)(uint64_t)x[3] * (uint64_t)x[11]) >> 64);
  x[6] = (uint32_t)(0x5ULL);
  x[3] = x[3] >> 3;
  goto L_858180;
L_858258:;
  if (x[3] != 0) goto L_858278;
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  x[1] = (uint32_t)(0x5ULL);
  x[0] = x[0] + (-1);
  goto L_8581a4;
L_85826c:;
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  if (fz) goto L_858248;
  goto L_858234;
L_858278:;
  x[1] = (uint32_t)(0x5ULL);
  goto L_858174;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_png_format_number(char *param_1,long param_2,int param_3,ulong param_4) LIFT_C_LABEL("png_format_number");
void lift_c_png_format_number(char *param_1,long param_2,int param_3,ulong param_4)
{
  asm_858128((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_858128(0x858128UL, (void *)&asm_858128);
