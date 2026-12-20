#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13LineLightProcEP10ACTIONDATA @ 0x49583c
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

static lift_x01 asm_49583c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[25] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[8] = (uint64_t)t; }
  x[26] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_495934;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (30))), 2); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0xcccdULL);
  x[19] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[10] = (uint32_t)(0x2000ULL);
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[21] = (uint32_t)(0x140ULL);
  x[22] = (uint32_t)(0xff60ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (44))), &t, 2); }
  goto L_4958bc;
L_4958ac:;
  x[19] = x[19] + (6);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x48ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (54))), &t, 2); }
  if (fz) goto L_495900;
L_4958bc:;
  x[23] = x[25] + x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (57))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 4); x[24] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[20]);
  x[8] = x[8] >> 40;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (52))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (35))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  if ((((uint32_t)x[9] >> 6) & 1) != 0) goto L_4958ac;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  goto L_4958ac;
L_495900:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x25ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffffffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 24) & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[1] >> 16);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (40))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (50))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (46))), &t, 2); }
L_495934:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 2); x[4] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((0x4ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_495948;
  x[4] = (uint32_t)((uint32_t)x[4] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[25] + (48))), &t, 2); }
L_495948:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7fULL);
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4959c8;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (44))), &t, 2); }
  if (fz) goto L_495a00;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = (uint32_t)(0x80ULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 1);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 16));
  x[12] = (uint32_t)((uint32_t)x[9] + (-64));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  goto L_4959cc;
L_4959c8:;
  x[19] = (uint32_t)(0x80ULL);
L_4959cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (35))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 4); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_495a50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_495a30;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_495a50;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43c580UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field20vpPspFieldIsDrawOtagEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_495e38;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (8))), &t, 1); }
  goto L_495a50;
L_495a00:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[25]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); v[10] = (u128)t; }
  sp = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  return lift_x01{x[0], x[1]};
L_495a30:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43c580UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field20vpPspFieldIsDrawOtagEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_495a50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff9ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (8))), &t, 1); }
  goto L_495e38;
L_495a50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[20] >> 8) & 0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (20))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (20))) + 4), 4); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[19]);
  x[8] = (uint32_t)((uint32_t)x[20] & 0xffULL);
  x[10] = (uint32_t)(((uint32_t)x[20] >> 16) & 0xffULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[12] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[9] & 0xffffff00ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (1284))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[19]);
  x[19] = (uint32_t)((uint32_t)x[8] >> 8);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[12] + (-320));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x308ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  x[0] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
  x[24] = (uint32_t)((uint32_t)x[10] >> 8);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 16));
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 16));
  v[10] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[22]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (28))), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[10]) + lift_f32(v[1])));
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[21]));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  v[10] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[22]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = x[9] & 0xffULL;
  x[8] = x[8] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 4);
  x[9] = x[9] >> 8;
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (40))), &t, 8); }
  x[25] = x[8] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] | (uint32_t)x[19]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[24] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  x[10] = (uint32_t)(0x3aULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = x[25] << 3;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  x[21] = x[0];
  x[27] = 0ULL;
  x[20] = x[8];
L_495b80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  x[28] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[8] + x[27];
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[28] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[26]);
  x[9] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (28))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[26]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] >> 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] - ((uint32_t)x[11] >> 1));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (38))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[13] - ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[10] >> 1));
  x[8] = (uint32_t)((uint32_t)x[12] - ((uint32_t)x[8] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[11] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[23] + x[8] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[8] = x[23] + x[8] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[22]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[20] << 0))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[19] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (38))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[26]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[26]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[9] = (uint64_t)t; }
  x[27] = x[27] + (6);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x48ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[23] + x[8] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = x[23] + x[9] * x[24];
  x[9] = x[9] + x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[8] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[22]), &t, 8); }
  if (!fz) goto L_495b80;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (40)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (40);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x200ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (50))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x60ULL) | (((uint32_t)x[10] << 5) & 0x60ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (16);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (8))), &t, 1); }
L_495e38:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); v[10] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_49583c(0x49583cUL, (void *)&asm_49583c);
