#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
extern "C" uint64_t lift_vsnprintf_va(char *, uint64_t, const char *, const void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x546558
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

static lift_x01 asm_546558(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-288);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  x[29] = sp + (272);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(((sp + (136))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(((sp + (136))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)(((sp + (152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(((sp + (152))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((sp + (168))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((sp + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((sp + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((sp + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((sp + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[6]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[7]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[9] = (uint64_t)t; }
  x[10] = sp + (136);
  x[12] = 0xffffffffffffffd8ULL;
  x[11] = x[29] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-24))), &t, 8); }
  x[9] = sp;
  x[12] = (x[12] & ~0xffff00000000ULL) | 0xff8000000000ULL;
  x[10] = x[10] + (40);
  x[9] = x[9] + (128);
  x[8] = x[29] + (-56);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((x[29] + (-56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[29] + (-56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[29] + (-40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((x[29] + (-40))) + 8), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[29] + (-96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-96))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[0] = (uint64_t)t; }
  x[4] = x[29] + (-96);
  x[2] = (uint32_t)(0x40ULL);
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x911d96UL);
  x[0] = lift_vsnprintf_va((char *)x[0], 0, (const char *)x[3], (const void *)x[4]);  // __vsprintf_chk
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_546600;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (288);
  return lift_x01{x[0], x[1]};
L_546600:;
  abort();
  sp = sp + (-384);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  x[29] = sp + (368);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_546658;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_546658:;
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (2468))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a09ULL);
  x[11] = (uint32_t)(0xbdULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0xb6ULL);
  x[14] = (uint32_t)(0x129ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
  x[12] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x63ULL);
  x[20] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[14]));
  if ((uint32_t)x[28] == 0) goto L_5466e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 1); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6560))), 8); x[11] = (uint64_t)t; }
  if ((uint32_t)x[24] == 0) goto L_5466f0;
  if (x[11] == 0) goto L_5466f0;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_546768;
  x[12] = (uint32_t)(0xffffffffffffb000ULL);
  x[13] = (uint32_t)(0x3c000ULL);
  x[14] = (uint32_t)(0x851fULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[28] * (uint32_t)x[12]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[13] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 37);
  x[21] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  if ((uint32_t)x[24] != 0) goto L_5466fc;
  goto L_546814;
L_5466e8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[12]), &t, 1); }
  goto L_546814;
L_5466f0:;
  x[21] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[12]), &t, 1); }
  if ((uint32_t)x[24] == 0) goto L_546814;
L_5466fc:;
  if (x[11] == 0) goto L_546814;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_546814;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xcULL);
  x[22] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  if (!fc) goto L_546774;
  x[10] = (uint32_t)(0xcccdULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[24] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[9] = (uint32_t)(0ULL);
  x[10] = x[10] >> 35;
  x[11] = x[8];
L_54674c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + x[12];
  if (!fc) goto L_54674c;
  x[5] = x[11] + (20);
  goto L_54677c;
L_546768:;
  x[21] = (uint32_t)(0x400ULL);
  if ((uint32_t)x[24] != 0) goto L_5466fc;
  goto L_546814;
L_546774:;
  x[5] = 0ULL;
  x[22] = (uint32_t)((uint32_t)x[22] + (-4));
L_54677c:;
  x[9] = (uint32_t)(0xcccdULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[24] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 35;
  x[10] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[9] * (uint32_t)x[10]);
  x[23] = x[23] + (1232);
  if ((uint32_t)x[9] == 0) goto L_5467b4;
  x[10] = (uint32_t)(0ULL);
L_5467a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + x[11];
  if (!fc) goto L_5467a0;
L_5467b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[8] + (20);
  if ((!fc || fz)) goto L_5467e4;
  x[6] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)((uint32_t)x[22] + (-18));
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[23];
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[5]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
L_5467e4:;
  x[6] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[5] = x[24];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[24]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
L_546814:;
  x[10] = (uint32_t)(0x1000000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[28] << 24)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(~0ULL));
  x[11] = (uint32_t)(0x1a09ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = (uint32_t)((uint32_t)x[10] >> 24);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-160))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (144))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (144))) + 16), &t, 16); }
  if ((uint32_t)x[9] != 0) goto L_546d44;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[22] = (uint64_t)t; }
  x[9] = x[16] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 4); x[17] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0bULL);
  x[13] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[14] = (uint64_t)t; }
  x[9] = x[16] + x[17];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[14] << 8);
  x[12] = x[10] >> 1;
  x[10] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[11] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  if ((uint32_t)x[12] == 0) goto L_546908;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 2); x[1] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[9] + x[1];
  x[9] = x[12] + (1);
  if (fc) goto L_546d74;
  x[15] = (uint32_t)(0x1ULL);
L_5468a8:;
  x[16] = x[9] - x[15];
  x[15] = x[15] << 2;
  x[17] = x[29] + (-160);
  x[0] = sp + (144);
  x[17] = x[17] + x[15];
  x[0] = x[0] + x[15];
  x[15] = x[17] | 0x2ULL;
  x[17] = x[0] | 0x2ULL;
L_5468c8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[15] + (-2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[17] + (-2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[15]), &t, 2); }
  x[15] = x[15] + (4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[0] = (uint64_t)t; }
  x[11] = x[11] + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[17]), &t, 2); }
  x[17] = x[17] + (4);
  if (!fz) goto L_5468c8;
L_5468f4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-156))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (148))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-154))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (150))), 2); x[0] = (uint64_t)t; }
  goto L_54691c;
L_546908:;
  x[0] = (uint32_t)(0ULL);
  x[17] = (uint32_t)(0ULL);
  x[16] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x1ULL);
L_54691c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[3] = (uint64_t)t; }
  x[11] = x[12] << 2;
  x[1] = x[29] + (-160);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[29] + (-160))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[29] + (-158))), &t, 2); }
  x[4] = x[1] + x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[4]), 2); x[3] = (uint64_t)t; }
  x[9] = x[9] << 2;
  x[2] = sp + (144);
  x[1] = x[1] + x[9];
  x[5] = x[2] + x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (144))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (146))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)(x[1]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[5]), 2); x[3] = (uint64_t)t; }
  x[2] = x[2] + x[9];
  x[9] = (uint32_t)(0xc4ULL);
  x[11] = (uint32_t)(0xbcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)(x[2]), &t, 2); }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = x[10] >> 37;
  x[10] = (uint32_t)((uint32_t)x[19] << 16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (2))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (2))), 2); x[4] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (8585216));
  x[27] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 16));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (2))), &t, 2); }
  if (fz) goto L_5469ac;
  x[17] = (uint32_t)(0x104ULL);
  x[23] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[17] / (int32_t)(uint32_t)x[12]) : 0);
  goto L_5469b0;
L_5469ac:;
  x[23] = (uint32_t)(0x7fffffffULL);
L_5469b0:;
  x[9] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[27]);
  x[15] = (uint32_t)((uint32_t)x[16] + (-1));
  x[12] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (8))), &t, 8); }
  if ((fc && !fz)) goto L_546a38;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[13] = (uint64_t)t; }
  x[0] = (uint32_t)(0xcccdULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[10] = (uint32_t)(0x60ULL);
  x[3] = (uint32_t)((uint32_t)x[13] << 5);
  x[4] = (uint32_t)((uint32_t)x[13] << 6);
  x[3] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[4] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[4] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[3] = x[3] >> 36;
  x[2] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[3]);
  x[3] = x[4] >> 36;
  x[5] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[3]);
  x[2] = (uint32_t)(0x70ULL);
  x[3] = (x[4] >> 36) & 0xffULL;
  x[2] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[13] << 7);
  x[2] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[2] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[13] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[13] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[0] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[4] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[3] = x[2] >> 36;
  x[2] = x[13] >> 36;
  x[13] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[20] = x[0] >> 36;
  x[10] = (uint32_t)((uint32_t)x[5] & 0xffULL);
  goto L_546a6c;
L_546a38:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (283))), 1); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8fULL);
  x[2] = (uint32_t)(0x4fULL);
  x[13] = (uint32_t)(0x40ULL);
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[4] = (uint32_t)((uint32_t)x[0] << 6);
  x[10] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[10]);
  x[2] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[2]);
  x[0] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[10] >> 4);
  x[2] = (uint32_t)((uint32_t)x[2] >> 4);
  x[20] = (uint32_t)((uint32_t)x[0] >> 4);
  x[10] = (uint32_t)(0x40ULL);
L_546a6c:;
  x[17] = (uint32_t)((uint32_t)x[2] + (64));
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((sp + (44))), &t, 4); }
  x[17] = (uint32_t)((uint32_t)x[3] + (48));
  x[21] = (uint32_t)(0x7f00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((sp + (40))), &t, 4); }
  x[17] = sp + (80);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[0] = lift_vsplat(e, 2); }
  x[8] = (uint32_t)((uint32_t)x[21] + ((uint32_t)x[20] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  x[13] = 0ULL;
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  v[2] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (36))), &t, 4); }
  x[8] = x[17] + (4);
  x[17] = (uint32_t)((uint32_t)x[11]);
  x[21] = (uint32_t)((uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
L_546ab8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[17] >> 4);
  x[30] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[24] / (int32_t)(uint32_t)x[23]) : 0);
  x[25] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[30] * (uint32_t)x[23]);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (44))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (80))), &t, 4); }
  x[8] = sp + (80);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 4); x[8] = (uint64_t)t; }
  x[30] = (uint64_t)(((int64_t)((uint64_t)x[30] << 32)) >> 32) << 2;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[28] = (uint64_t)t; }
  x[26] = x[30] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (72))), &t, 4); }
  x[8] = x[29] + (-160);
  x[9] = x[8] + x[30];
  x[4] = x[30] + (8);
  x[5] = x[30] + (12);
  x[7] = x[8] + x[26];
  x[22] = x[8] + x[4];
  x[11] = x[8] + x[5];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = sp + (144);
  x[30] = x[10] + x[30];
  { int16_t t = 0; memcpy(&t, (const void *)(x[30]), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[30] + (2))), 2); x[30] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (1384))), 8); x[0] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[25] / (int32_t)(uint32_t)x[23]) : 0);
  x[26] = x[10] + x[26];
  x[4] = x[10] + x[4];
  x[25] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[25] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[5] = x[10] + x[5];
  { int16_t t = 0; memcpy(&t, (const void *)(x[7]), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[7] + (2))), 2); x[7] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (76))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[17]);
  x[17] = x[0] + (32);
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[4]), 2); x[6] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[4] + (2))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[5]), 2); x[19] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (2))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[28] + (1384))), &t, 8); }
  x[17] = (uint32_t)((uint32_t)x[15] << 16);
  x[14] = (uint32_t)((uint32_t)x[14] << 16);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[12] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[21] << 0));
  x[28] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[15]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[15] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[28] >> 8));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[4] = (u128)t; }
  x[24] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[15]);
  v[17] = (u128)(uint64_t)((uint32_t)x[10]);
  x[21] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[12] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] & 0xff00ULL);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffULL) | (((uint32_t)x[28] >> 0) & 0xffULL));
  v[7] = (u128)(uint64_t)((uint32_t)x[3]);
  x[24] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[24] >> 8));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[12] = (uint64_t)t; }
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff0000ULL) | (((uint32_t)x[24] << 16) & 0xff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (16))), &t, 4); }
  v[17] = (v[17] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[26] << 32);
  x[24] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[27]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  x[17] = (uint32_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x28ULL);
  v[6] = (u128)(uint64_t)((uint32_t)x[2]);
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[21] = lift_vsplat(e, 2); }
  v[7] = (v[7] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[22] << 32);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[8] = (uint64_t)t; }
  v[5] = (u128)(uint64_t)((uint32_t)x[1]);
  v[6] = (v[6] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[7] << 32);
  v[4] = (v[4] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[12] << 32);
  v[5] = (v[5] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[30] << 32);
  v[18] = (u128)(uint64_t)((uint32_t)x[6]);
  { uint64_t e = (uint32_t)((uint32_t)x[9]); v[20] = lift_vsplat(e, 2); }
  v[6] = lift_vi(2, v[21], v[6], 32, 2);
  v[17] = lift_vi(2, v[21], v[17], 32, 2);
  v[16] = (u128)(uint64_t)((uint32_t)x[20]);
  v[19] = (u128)(uint64_t)((uint32_t)x[19]);
  { uint64_t e = (uint32_t)((uint32_t)x[16]); v[22] = lift_vsplat(e, 2); }
  v[18] = (v[18] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[4] << 32);
  { u128 a_ = v[20], b_ = v[4], d_ = v[6], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // mla
  { u128 a_ = v[20], b_ = v[5], d_ = v[17], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[17] = r_; }  // mla
  { u128 a_ = v[22], b_ = v[7], d_ = v[6], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // mla
  { u128 a_ = v[22], b_ = v[18], d_ = v[17], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[17] = r_; }  // mla
  v[16] = (v[16] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  { uint64_t e = (uint32_t)((uint32_t)x[25]); v[5] = lift_vsplat(e, 2); }
  v[19] = (v[19] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[5] << 32);
  { u128 a_ = v[5], b_ = v[16], d_ = v[6], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // mla
  { u128 a_ = v[5], b_ = v[19], d_ = v[17], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[17] = r_; }  // mla
  v[3] = v[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[5] = lift_vshift(v[6], 2, 32, 2, 31);  // sshr
  v[7] = lift_vshift(v[17], 2, 32, 2, 31);  // sshr
  v[3] = (v[3] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[24] << 32);
  v[4] = v[0];
  { u128 a_ = v[5], d_ = v[6], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (24 >= 64 ? 0 : e >> 24); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // usra
  { u128 a_ = v[7], d_ = v[17], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (24 >= 64 ? 0 : e >> 24); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[17] = r_; }  // usra
  { u128 a_ = v[6], d_ = v[3], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 8); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[3] = r_; }  // ssra
  { u128 a_ = v[17], d_ = v[4], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 8); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[4] = r_; }  // ssra
  v[5] = lift_vshift(v[3], 0, 32, 2, 16);  // shl
  v[6] = lift_vshift(v[4], 0, 32, 2, 16);  // shl
  x[8] = x[8] | 0x3ULL;
  { u128 a_ = v[5], d_ = v[6], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 16); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[6] = r_; }  // ssra
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1224))), 8); x[8] = (uint64_t)t; }
  x[13] = x[13] + (4);
  x[2] = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL));
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x40ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1224))), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)(v[3] >> (32 * 1)));
  x[14] = (uint32_t)((uint32_t)(v[4] >> (32 * 1)));
  x[15] = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL));
  x[0] = (x[0] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[11]);
  x[21] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (1224))), &t, 8); }
  if (!fz) goto L_546ab8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_546d44;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0bULL);
  x[5] = (uint32_t)(0x8080ULL);
  x[0] = x[22] + (1232);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[27] + (-6));
  x[3] = (uint32_t)(0xbULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (20));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x540d44UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_540d44
L_546d44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_546e78;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (384);
  return lift_x01{x[0], x[1]};
L_546d74:;
  x[15] = x[29] + (-160);
  x[0] = x[9] << 2;
  x[2] = sp + (144);
  x[3] = (uint32_t)((uint32_t)x[9] << 3);
  x[4] = x[15] | 0x4ULL;
  x[15] = x[15] + x[0];
  x[6] = x[2] + x[0];
  x[0] = x[3] + x[1];
  x[0] = x[0] + x[17];
  x[5] = x[2] | 0x4ULL;
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + x[16];
  x[2] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[0] + (-8);
  x[0] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[0]);
  x[0] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  x[15] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[20] >> 0) & 1) != 0) goto L_5468a8;
  x[0] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[3]);
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5468a8;
  x[0] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[4]);
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5468a8;
  x[17] = x[1] + x[17];
  x[0] = x[12] & 0x70ULL;
  x[1] = sp + (144);
  x[2] = x[29] + (-160);
  x[17] = x[17] + x[16];
  x[15] = x[0] | 0x1ULL;
  x[11] = x[11] + (x[0] << 3);
  x[16] = x[1] + (36);
  x[17] = x[17] + (64);
  x[1] = x[2] + (36);
  x[2] = x[0];
L_546e1c:;
  x[3] = x[17] + (-64);
  { uint64_t a_ = (uint64_t)(x[3]); u128 r_[4] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[2] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[3] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[2] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[3] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 16), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 18), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 20), 2); r_[2] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 22), 2); r_[3] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 24), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 26), 2); r_[1] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 28), 2); r_[2] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 30), 2); r_[3] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 32), 2); r_[0] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 34), 2); r_[1] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 36), 2); r_[2] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 38), 2); r_[3] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 40), 2); r_[0] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 42), 2); r_[1] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 44), 2); r_[2] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 46), 2); r_[3] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 48), 2); r_[0] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 50), 2); r_[1] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 52), 2); r_[2] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 54), 2); r_[3] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 56), 2); r_[0] |= (u128)t << 112; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 58), 2); r_[1] |= (u128)t << 112; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 60), 2); r_[2] |= (u128)t << 112; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 62), 2); r_[3] |= (u128)t << 112; }
    v[0] = r_[0]; v[1] = r_[1]; v[2] = r_[2]; v[3] = r_[3]; }
  { uint64_t a_ = (uint64_t)(x[17]); u128 r_[4] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[2] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[3] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[2] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[3] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 16), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 18), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 20), 2); r_[2] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 22), 2); r_[3] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 24), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 26), 2); r_[1] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 28), 2); r_[2] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 30), 2); r_[3] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 32), 2); r_[0] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 34), 2); r_[1] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 36), 2); r_[2] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 38), 2); r_[3] |= (u128)t << 64; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 40), 2); r_[0] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 42), 2); r_[1] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 44), 2); r_[2] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 46), 2); r_[3] |= (u128)t << 80; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 48), 2); r_[0] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 50), 2); r_[1] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 52), 2); r_[2] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 54), 2); r_[3] |= (u128)t << 96; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 56), 2); r_[0] |= (u128)t << 112; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 58), 2); r_[1] |= (u128)t << 112; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 60), 2); r_[2] |= (u128)t << 112; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 62), 2); r_[3] |= (u128)t << 112; }
    v[4] = r_[0]; v[5] = r_[1]; v[6] = r_[2]; v[7] = r_[3]; }
  x[3] = x[1] + (-32);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  v[16] = v[1];
  v[17] = v[3];
  v[1] = v[2];
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[3]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[3]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[3]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[3]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[3]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[3]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[3]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[3]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[3]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[3]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[3]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[3]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[3]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[3]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[3]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[3]) + 30), &t, 2); }
  v[0] = v[5];
  x[3] = x[16] + (-32);
  v[1] = v[7];
  v[5] = v[6];
  x[17] = x[17] + (128);
  { uint16_t t = (uint16_t)(v[4] >> 0); memcpy((void *)((x[1]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 0); memcpy((void *)((x[1]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 16); memcpy((void *)((x[1]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 16); memcpy((void *)((x[1]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 32); memcpy((void *)((x[1]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 32); memcpy((void *)((x[1]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 48); memcpy((void *)((x[1]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 48); memcpy((void *)((x[1]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 64); memcpy((void *)((x[1]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 64); memcpy((void *)((x[1]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 80); memcpy((void *)((x[1]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 80); memcpy((void *)((x[1]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 96); memcpy((void *)((x[1]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 96); memcpy((void *)((x[1]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[4] >> 112); memcpy((void *)((x[1]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[5] >> 112); memcpy((void *)((x[1]) + 30), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 0); memcpy((void *)((x[3]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 0); memcpy((void *)((x[3]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 16); memcpy((void *)((x[3]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 16); memcpy((void *)((x[3]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 32); memcpy((void *)((x[3]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 32); memcpy((void *)((x[3]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 48); memcpy((void *)((x[3]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 48); memcpy((void *)((x[3]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 64); memcpy((void *)((x[3]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 64); memcpy((void *)((x[3]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 80); memcpy((void *)((x[3]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 80); memcpy((void *)((x[3]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 96); memcpy((void *)((x[3]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 96); memcpy((void *)((x[3]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[16] >> 112); memcpy((void *)((x[3]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[17] >> 112); memcpy((void *)((x[3]) + 30), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 0); memcpy((void *)((x[16]) + 0), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 0); memcpy((void *)((x[16]) + 2), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 16); memcpy((void *)((x[16]) + 4), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 16); memcpy((void *)((x[16]) + 6), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 32); memcpy((void *)((x[16]) + 8), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 32); memcpy((void *)((x[16]) + 10), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 48); memcpy((void *)((x[16]) + 12), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 48); memcpy((void *)((x[16]) + 14), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 64); memcpy((void *)((x[16]) + 16), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 64); memcpy((void *)((x[16]) + 18), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 80); memcpy((void *)((x[16]) + 20), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 80); memcpy((void *)((x[16]) + 22), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 96); memcpy((void *)((x[16]) + 24), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 96); memcpy((void *)((x[16]) + 26), &t, 2); }
  { uint16_t t = (uint16_t)(v[0] >> 112); memcpy((void *)((x[16]) + 28), &t, 2); }
  { uint16_t t = (uint16_t)(v[1] >> 112); memcpy((void *)((x[16]) + 30), &t, 2); }
  x[16] = x[16] + (64);
  x[1] = x[1] + (64);
  if (!fz) goto L_546e1c;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5468a8;
  goto L_5468f4;
L_546e78:;
  abort();
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_546edc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_546f3c;
  if ((uint32_t)x[8] != 0) goto L_546f90;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_546f90;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549724UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13ScenarioSetupv
  x[8] = (uint32_t)(0x3ULL);
  goto L_546f8c;
L_546edc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2564))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_546f90;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffdfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10ItemUseEndi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2560))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2568))), &t, 1); }
  if ((uint32_t)x[9] != 0) goto L_546f28;
  x[9] = (uint32_t)(0x5ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2560))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (2564))), &t, 4); }
L_546f28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_546f90;
L_546f3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2516))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_546f90;
  x[21] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (2564))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (2568))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51cdccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Init_BattleScenariov
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_546f84;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_546f84:;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (2320))), &t, 1); }
L_546f8c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 1); }
L_546f90:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_546558(0x546558UL, (void *)&asm_546558);
