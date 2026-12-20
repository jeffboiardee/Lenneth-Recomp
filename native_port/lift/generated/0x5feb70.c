#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Draw_CutinFontPv @ 0x4feb70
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

static lift_x01 asm_4feb70(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc521d0UL)), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4feec8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_4febc0;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 2); }
  goto L_4feec8;
L_4febc0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[3] = sp + (4);
  x[4] = sp;
  x[0] = x[8];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4fedd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (61))), 1); x[10] = (uint64_t)t; }
  x[27] = (uint32_t)(0xaaabULL);
  x[28] = (uint32_t)(0xaaabULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  x[23] = 0ULL;
  x[24] = (uint32_t)(0x8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x10ULL);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[26] = (uint32_t)(0xc8ULL);
  x[8] = x[8] + (x[10] << 3);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[21] = x[8] + (128);
  x[8] = (uint32_t)((uint32_t)x[9]);
  goto L_4fed0c;
L_4fec44:;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[26]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[28]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[27]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[8] = x[8] >> 35;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)(0x3ULL);
L_4fec74:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[20]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (59))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[4] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffffff00ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int64_t)(uint32_t)x[10] >> 8));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[7] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[3] = (uint32_t)(0x400ULL);
  x[0] = x[21];
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
L_4fecf4:;
  x[23] = x[23] + (1);
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[25] + (16));
  if (fc) goto L_4fedc8;
L_4fed0c:;
  x[10] = x[19] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (42))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4fed4c;
  if ((uint32_t)x[11] != 0) goto L_4fed70;
  x[8] = x[19] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (50))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (50))), &t, 1); }
  if (!fz) goto L_4fecf4;
  x[11] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (50))), &t, 1); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (42))), &t, 1); }
  goto L_4fecf4;
L_4fed4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (50))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (50))), &t, 1); }
  if (!fz) goto L_4fed84;
  x[11] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (42))), &t, 1); }
  goto L_4fed84;
L_4fed70:;
  x[10] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4fecf4;
  x[9] = x[19] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (50))), 1); x[9] = (uint64_t)t; }
L_4fed84:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4fec44;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[8] << 7);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[27]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[27]);
  x[8] = x[9] >> 35;
  x[9] = x[10] >> 35;
  x[10] = (uint32_t)(0x81ULL);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[10] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[10]));
  goto L_4fec74;
L_4fedc8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  goto L_4fedd4;
L_4fedd0:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
L_4fedd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4feec8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4618UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (12));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (38))), &t, 2); }
  x[9] = x[19] + (42);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[19]), &t, 8); }
  if ((fn != fv)) goto L_4feeb0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4fee14;
  x[10] = 0ULL;
  goto L_4fee98;
L_4fee14:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912810UL)), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912820UL)), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912830UL)), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c7220UL)), 16); v[3] = (u128)t; }
  x[10] = x[8] & 0xfffffff8ULL;
  x[12] = (uint32_t)(0x8ULL);
  x[11] = x[19] + (50);
  v[4] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[5] = ((u128)0x0ULL << 64) | 0x101010101010101ULL;
  v[6] = ((u128)x[12] << 64) | (u128)x[12];
  x[12] = x[10];
L_4fee50:;
  { u128 r = (u128)0; for (int i = 0; i < 2; ++i) r |= (u128)((uint64_t)(v[1] >> (64 * i)) & 0xffffffffULL) << (0 + 32 * i); v[7] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 2; ++i) r |= (u128)((uint64_t)(v[3] >> (64 * i)) & 0xffffffffULL) << (0 + 32 * i); v[16] = r; }
  { u128 r = (v[7] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 2; ++i) r |= (u128)((uint64_t)(v[0] >> (64 * i)) & 0xffffffffULL) << (64 + 32 * i); v[7] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 2; ++i) r |= (u128)((uint64_t)(v[2] >> (64 * i)) & 0xffffffffULL) << (64 + 32 * i); v[16] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[16] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[16] = r; }
  { u128 r = (v[16] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[7] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[16] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[16] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[7] = r; }
  v[7] = lift_vi(0, v[7], v[5], 8, 8);
  v[1] = lift_vi(0, v[1], v[6], 64, 2);
  v[3] = lift_vi(0, v[3], v[6], 64, 2);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  v[2] = lift_vi(0, v[2], v[6], 64, 2);
  v[0] = lift_vi(0, v[0], v[6], 64, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)(((x[11] + (-8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)(((x[11] + (-8))) + 8), &t, 8); }
  x[11] = x[11] + (8);
  if (!fz) goto L_4fee50;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4feeb0;
L_4fee98:;
  x[11] = x[19] + x[10];
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (42))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (50))), &t, 1); }
  if (!fz) goto L_4fee98;
L_4feeb0:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (x[8] << 0))), &t, 1); }
  x[8] = x[19] + x[8];
  x[9] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (50))), &t, 1); }
L_4feec8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4feef8;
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
L_4feef8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4feb70(0x4feb70UL, (void *)&asm_4feb70);
