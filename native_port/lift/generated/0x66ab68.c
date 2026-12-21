#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15Draw_GlayAtkObjPv @ 0x56ab68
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

static lift_x01 asm_56ab68(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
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
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[28] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_56abac;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (38))), &t, 2); }
  goto L_56afb8;
L_56abac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[28] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[28] + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[23] = (uint64_t)t; }
  x[11] = x[9];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[23]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_56afb0;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d00UL)), 8); x[13] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 3);
  x[14] = (uint32_t)(0xcccdULL);
  x[12] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[22] = x[9] + (168);
  x[20] = x[11];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (32))), &t, 8); }
  goto L_56ac34;
L_56ac18:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (180))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[11]);
L_56ac20:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[20] = x[20] + (192);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_56afa8;
L_56ac34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (184))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_56ac20;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (180))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn == fv)) goto L_56ac18;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
  if ((((uint32_t)x[9] >> 6) & 1) != 0) goto L_56ace0;
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_56ad24;
  x[24] = (uint32_t)(0x80ULL);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_56ad18;
L_56ac64:;
  if ((((uint32_t)x[9] >> 5) & 1) == 0) goto L_56aca8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (182))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x21ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_56aca8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (170))), 2); x[21] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (184))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[0] >> 4) & 0xfULL);
  x[9] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)(0xffffffffffffffd0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[0] >> 4) & 0xfULL));
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (176))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffffffdfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (184))), &t, 1); }
L_56aca8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (174))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (168))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (170))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (168))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xd00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (170))), &t, 2); }
  if ((fz || fn != fv)) goto L_56ad58;
  x[8] = (uint32_t)(0xd00ULL);
  goto L_56ad64;
L_56ace0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (185))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (185))), &t, 1); }
  if (!fz) goto L_56acfc;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffbfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (184))), &t, 1); }
L_56acfc:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[14]);
  x[8] = x[8] >> 36;
  x[10] = (uint32_t)(0x80ULL);
  x[24] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_56ac64;
L_56ad18:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 2); x[1] = (uint64_t)t; }
  goto L_56adc0;
L_56ad24:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (186))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (186))), &t, 1); }
  if (fz) goto L_56af8c;
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[10] = (uint32_t)(0x8889ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[24] = x[8] >> 36;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_56ac64;
  goto L_56ad18;
L_56ad58:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xd01ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_56ad68;
  x[8] = (uint32_t)(0xf300ULL);
L_56ad64:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (168))), &t, 2); }
L_56ad68:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x700ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_56ad78;
  x[9] = (uint32_t)(0x700ULL);
  goto L_56ad84;
L_56ad78:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x701ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_56ad88;
  x[9] = (uint32_t)(0xf900ULL);
L_56ad84:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (170))), &t, 2); }
L_56ad88:;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 2); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 23);
  x[12] = (uint32_t)((uint32_t)x[12] >> 23);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint8_t)(uint32_t)x[10] << 0));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(uint8_t)(uint32_t)x[12] << 0));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[1] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (72))), &t, 2); }
L_56adc0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (52);
  x[4] = sp + (48);
  x[5] = sp + (44);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (188))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56af40;
L_56addc:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_56ade0:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (188))), &t, 1); }
L_56ade4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (168))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (170))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[26] = (uint32_t)((uint32_t)x[8]);
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (136))), &t, 2); }
  x[0] = x[20] + (8);
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (421))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[3] = (uint64_t)t; }
  x[24] = x[9] + (20);
  x[25] = (uint32_t)((uint32_t)x[8] + (1028));
  x[0] = x[22];
  x[4] = (uint32_t)((uint32_t)x[25]);
  x[5] = x[24];
  x[7] = (uint32_t)((uint32_t)x[26]);
  x[19] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (156))), 2); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x5aULL);
  x[23] = x[22];
L_56ae60:;
  x[22] = x[20];
  x[20] = x[20] + x[21];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (-30))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 2); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[27] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[9] = (uint32_t)(0x101ULL);
  x[8] = x[8] >> 35;
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[3] = sp + (52);
  x[4] = sp + (48);
  x[5] = sp + (44);
  x[26] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[0] = x[23];
  x[4] = (uint32_t)((uint32_t)x[25]);
  x[5] = x[24];
  x[7] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (-32))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 2); x[8] = (uint64_t)t; }
  x[21] = x[21] + (-2);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (-30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x46ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (66))), &t, 2); }
  x[20] = x[22];
  x[27] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[9]);
  if (!fz) goto L_56ae60;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (182))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[25] = (uint64_t)t; }
  x[22] = x[23];
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (182))), &t, 2); }
  if (!fz) goto L_56af24;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (184))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (184))), &t, 1); }
L_56af24:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 4), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d00UL)), 8); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)(0xcccdULL);
  x[23] = x[19];
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0xcccc0000ULL);
  goto L_56ac20;
L_56af40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (187))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_56addc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x915890UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_56ade4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (184))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (187))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (184))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (187))), &t, 1); }
  x[8] = (uint32_t)(0x8ULL);
  goto L_56ade0;
L_56af8c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_56af9c;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[13]), &t, 4); }
L_56af9c:;
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (184))), &t, 1); }
  goto L_56ac20;
L_56afa8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56afb8;
L_56afb0:;
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_56afb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56afe8;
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
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_56afe8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_56ab68(0x56ab68UL, (void *)&asm_56ab68);
