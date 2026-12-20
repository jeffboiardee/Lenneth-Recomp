#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7GodCamp13BraveWorkLoadEv @ 0x4bc6d0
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

static lift_x01 asm_4bc6d0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3238ULL);
  x[25] = x[26] + x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b3b04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10GetChapterEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[19] = (uint32_t)(0x120ULL);
  x[21] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (20))), &t, 4); }
  goto L_4bc738;
L_4bc728:;
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (236);
  if (fz) goto L_4bd764;
L_4bc738:;
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b3c84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp16ChgGodCampCharNoEi
  if ((uint32_t)x[0] == 0) goto L_4bc728;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (217))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bc728;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x316cULL);
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[8] = x[26] + x[8];
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  x[28] = x[9] + (-1);
  x[19] = x[26] + x[28] * x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (7168))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x408004UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15GetHeroAptitudeP9PARTYDATA
  x[8] = (uint32_t)(0x1d14ULL);
  x[27] = x[19] + x[8];
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (7432))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)(x[27]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (218))), 1); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[8] == 0) goto L_4bc7d0;
  x[9] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_4bc7d4;
L_4bc7d0:;
  x[8] = (uint32_t)(0x1ULL);
L_4bc7d4:;
  x[23] = (uint32_t)(0x120ULL);
  x[9] = x[26] + x[28] * x[23];
  x[10] = (uint32_t)(0x1d16ULL);
  x[14] = x[9] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[14]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (218))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bc9e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1c00ULL);
  x[9] = x[19] + x[9];
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[9] = (uint32_t)(0x1d08ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[24] = x[19] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7488UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15GetNeedAptitudeEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[22] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4bc830;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (2))), &t, 1); }
L_4bc830:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  x[19] = x[26] + x[28] * x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (7438))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (7434))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (20))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bcab0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (22))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc86c;
L_4bc864:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc86c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc87c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc87c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (26))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc88c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc88c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (28))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc89c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc89c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (30))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc8ac;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc8ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc8bc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc8bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (34))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc8cc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc8cc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1d0eULL);
  x[19] = x[19] + x[8];
  if ((uint32_t)x[0] == 0) goto L_4bc8e4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc8e4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4bc8f4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc478UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetItemValueEi
  x[22] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
L_4bc8f4:;
  x[23] = (uint32_t)(0x120ULL);
  x[9] = x[26] + x[28] * x[23];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (7436))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (24))), &t, 8); }
  x[10] = (uint32_t)(0x3224ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (7436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b3b04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10GetChapterEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4bd668;
  x[9] = 0x4bc960ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90fd1bUL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x90fd1bUL);
  switch (x[9]) { case 0x4bc960ULL: goto L_4bc960; case 0x4bcad8ULL: goto L_4bcad8; case 0x4bcb70ULL: goto L_4bcb70; case 0x4bcc0cULL: goto L_4bcc0c; case 0x4bcc30ULL: goto L_4bcc30; case 0x4bcc54ULL: goto L_4bcc54; case 0x4bccc4ULL: goto L_4bccc4; default: abort(); }  // jump table
L_4bc960:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b749cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetCharClassEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  x[13] = (uint32_t)(0x321cULL);
  if ((uint32_t)x[0] != 0) goto L_4bc9a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (6))), &t, 2); }
L_4bc9a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (129))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4bcd74;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 1);
  goto L_4bcd78;
L_4bc9e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4068UL)), 8); x[8] = (uint64_t)t; }
  x[11] = x[26] + x[28] * x[23];
  x[12] = (uint32_t)(0x1d15ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + (x[28] << 2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[9] = (uint64_t)t; }
  x[8] = x[11] + x[12];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (7442))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (212))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xd2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (7438))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (7434))), &t, 2); }
  if ((fz || fn != fv)) goto L_4bca40;
  x[10] = (uint32_t)(0xaULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4bca54;
L_4bca38:;
  x[9] = (uint32_t)((uint32_t)x[10] + (297));
  goto L_4bca5c;
L_4bca40:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bcac0;
  x[10] = (uint32_t)(0xbULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
L_4bca54:;
  if ((!fc || fz)) goto L_4bd710;
  x[9] = (uint32_t)((uint32_t)x[10] + (306));
L_4bca5c:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  x[8] = x[26] + x[28] * x[23];
  x[10] = (uint32_t)(0x1d18ULL);
  x[8] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4bd710;
  x[11] = x[26] + x[28] * x[23];
  x[10] = x[11] + (x[10] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (7176))), &t, 2); }
  x[9] = (uint32_t)(0x1c0aULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (x[9] << 0))), &t, 4); }
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (7182))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4bd744;
  goto L_4bd718;
L_4bcab0:;
  x[22] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (22))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_4bc864;
  goto L_4bc86c;
L_4bcac0:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xaaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bccac;
  x[10] = (uint32_t)(0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bcad8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b749cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetCharClassEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  x[13] = (uint32_t)(0x321cULL);
  if (!fz) goto L_4bcb1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (6))), &t, 2); }
L_4bcb1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (131))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4bcb5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[9] = (uint64_t)t; }
L_4bcb5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (132))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  if ((uint32_t)x[9] != 0) goto L_4bcdc4;
  goto L_4bd5d8;
L_4bcb70:;
  x[27] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0xd9ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[13] = x[19];
  x[22] = (uint32_t)((uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4bcdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0x321cULL);
  x[19] = (uint32_t)((uint32_t)x[9] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (148))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4bcde8;
L_4bcbd4:;
  x[8] = (uint32_t)((uint32_t)x[22] & 0x1ULL);
  if ((uint32_t)x[9] == 0) goto L_4bce04;
L_4bcbdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[9] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (3));
  x[11] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (6))), &t, 2); }
  goto L_4bce08;
L_4bcc0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcd28;
  x[24] = x[19];
  x[8] = 0ULL;
  x[22] = (uint32_t)(0x321cULL);
  goto L_4bd0f8;
L_4bcc30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcd44;
  x[8] = 0ULL;
  x[24] = (uint32_t)(0x321cULL);
  goto L_4bd1e0;
L_4bcc54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (147))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4bcc70;
  x[1] = (uint32_t)(0xdcULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
L_4bcc70:;
  x[24] = x[19];
  x[22] = (uint32_t)(0x321cULL);
  if ((uint32_t)x[8] == 0) goto L_4bce64;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[8] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (3));
  x[10] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (6))), &t, 2); }
  goto L_4bce68;
L_4bccac:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x96ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bcd5c;
  x[10] = (uint32_t)(0xdULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bccc4:;
  x[27] = x[19];
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[19] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b3b04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10GetChapterEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7488UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15GetNeedAptitudeEi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x5ULL);
  x[19] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (137))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4bcf10;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0x321cULL);
  x[22] = (uint32_t)((uint32_t)x[9] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  goto L_4bcf18;
L_4bcd28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (41))), 1); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0x321cULL);
  x[24] = x[19];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcf44;
  x[8] = (uint32_t)(0x1ULL);
  goto L_4bd0f8;
L_4bcd44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (41))), 1); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0x321cULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcf58;
  x[8] = (uint32_t)(0x1ULL);
  goto L_4bd1e0;
L_4bcd5c:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x82ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bcf6c;
  x[10] = (uint32_t)(0xeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bcd74:;
  x[11] = (uint32_t)(0ULL);
L_4bcd78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (134))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  if ((uint32_t)x[10] == 0) goto L_4bcdb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
L_4bcdb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (133))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  if ((uint32_t)x[9] == 0) goto L_4bd5d8;
L_4bcdc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] + x[13];
  goto L_4bd2f4;
L_4bcdd8:;
  x[19] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x321cULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (148))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4bcbd4;
L_4bcde8:;
  x[1] = (uint32_t)(0xdbULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[22] & 0x1ULL);
  if ((uint32_t)x[9] != 0) goto L_4bcbdc;
L_4bce04:;
  x[22] = (uint32_t)(0ULL);
L_4bce08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[0] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] | (uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (130))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4bce24;
  x[1] = (uint32_t)(0xddULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
L_4bce24:;
  x[8] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[19]);
  if ((uint32_t)x[9] == 0) goto L_4bce58;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (6))), &t, 2); }
L_4bce58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  x[19] = x[27];
  goto L_4bd5d8;
L_4bce64:;
  x[19] = (uint32_t)(0ULL);
L_4bce68:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b749cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetCharClassEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  if (!fz) goto L_4bcea8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (6))), &t, 2); }
L_4bcea8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (141))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4bceec;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[9] = (uint64_t)t; }
L_4bceec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (145))), 1); x[9] = (uint64_t)t; }
  x[19] = x[24];
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  if ((uint32_t)x[9] == 0) goto L_4bd5d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] + x[22];
  goto L_4bd2f4;
L_4bcf10:;
  x[22] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x321cULL);
L_4bcf18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcf30;
  x[9] = 0ULL;
  goto L_4bd478;
L_4bcf30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (41))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcf84;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4bd478;
L_4bcf44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (42))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcf98;
  x[8] = (uint32_t)(0x2ULL);
  goto L_4bd0f8;
L_4bcf58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (42))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcfac;
  x[8] = (uint32_t)(0x2ULL);
  goto L_4bd1e0;
L_4bcf6c:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bcfc0;
  x[10] = (uint32_t)(0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bcf84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (42))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcfd8;
  x[9] = (uint32_t)(0x2ULL);
  goto L_4bd478;
L_4bcf98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (43))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bcfec;
  x[8] = (uint32_t)(0x3ULL);
  goto L_4bd0f8;
L_4bcfac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (43))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd000;
  x[8] = (uint32_t)(0x3ULL);
  goto L_4bd1e0;
L_4bcfc0:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bd014;
  x[10] = (uint32_t)(0x10ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bcfd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (43))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd02c;
  x[9] = (uint32_t)(0x3ULL);
  goto L_4bd478;
L_4bcfec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd040;
  x[8] = (uint32_t)(0x4ULL);
  goto L_4bd0f8;
L_4bd000:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd054;
  x[8] = (uint32_t)(0x4ULL);
  goto L_4bd1e0;
L_4bd014:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x46ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bd068;
  x[10] = (uint32_t)(0x11ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bd02c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd080;
  x[9] = (uint32_t)(0x4ULL);
  goto L_4bd478;
L_4bd040:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (45))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd094;
  x[8] = (uint32_t)(0x5ULL);
  goto L_4bd0f8;
L_4bd054:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (45))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd0a8;
  x[8] = (uint32_t)(0x5ULL);
  goto L_4bd1e0;
L_4bd068:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bd0bc;
  x[10] = (uint32_t)(0x12ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bd080:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (45))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd0d4;
  x[9] = (uint32_t)(0x5ULL);
  goto L_4bd478;
L_4bd094:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (46))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd0e8;
  x[8] = (uint32_t)(0x6ULL);
  goto L_4bd0f8;
L_4bd0a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (46))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd1d0;
  x[8] = (uint32_t)(0x6ULL);
  goto L_4bd1e0;
L_4bd0bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x13ULL);
  x[10] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4bca38;
  goto L_4bca54;
L_4bd0d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (46))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd468;
  x[9] = (uint32_t)(0x6ULL);
  goto L_4bd478;
L_4bd0e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (47))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd104;
  x[8] = (uint32_t)(0x7ULL);
L_4bd0f8:;
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 1); x[19] = (uint64_t)t; }
  if ((uint32_t)x[19] != 0) goto L_4bd114;
L_4bd104:;
  x[1] = (uint32_t)(0xdeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[13] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
L_4bd114:;
  if ((uint32_t)x[19] == 0) goto L_4bd140;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (3));
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6))), &t, 2); }
L_4bd140:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd158;
  x[8] = 0ULL;
  goto L_4bd324;
L_4bd158:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (41))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd16c;
  x[8] = (uint32_t)(0x1ULL);
  goto L_4bd324;
L_4bd16c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (42))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd180;
  x[8] = (uint32_t)(0x2ULL);
  goto L_4bd324;
L_4bd180:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (43))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd194;
  x[8] = (uint32_t)(0x3ULL);
  goto L_4bd324;
L_4bd194:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd1a8;
  x[8] = (uint32_t)(0x4ULL);
  goto L_4bd324;
L_4bd1a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (45))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd1bc;
  x[8] = (uint32_t)(0x5ULL);
  goto L_4bd324;
L_4bd1bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (46))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd314;
  x[8] = (uint32_t)(0x6ULL);
  goto L_4bd324;
L_4bd1d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (47))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd1ec;
  x[8] = (uint32_t)(0x7ULL);
L_4bd1e0:;
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 1); x[19] = (uint64_t)t; }
  if ((uint32_t)x[19] != 0) goto L_4bd1f8;
L_4bd1ec:;
  x[1] = (uint32_t)(0xdfULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  x[19] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
L_4bd1f8:;
  if ((uint32_t)x[19] == 0) goto L_4bd224;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (3));
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6))), &t, 2); }
L_4bd224:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b749cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12GetCharClassEi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x5ULL);
  x[22] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  if (!fz) goto L_4bd264;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (3));
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6))), &t, 2); }
L_4bd264:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[15] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (146))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4bd2b0;
  x[8] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[19]);
  if ((uint32_t)x[9] == 0) goto L_4bd2c8;
L_4bd280:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[11] = x[10] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] << 1);
  x[9] = (uint32_t)((uint32_t)x[12] + (3));
  x[12] = (uint32_t)((uint32_t)x[13] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (6))), &t, 2); }
  goto L_4bd2cc;
L_4bd2b0:;
  x[1] = (uint32_t)(0xdaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[15] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[19]);
  if ((uint32_t)x[9] != 0) goto L_4bd280;
L_4bd2c8:;
  x[10] = (uint32_t)(0ULL);
L_4bd2cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (142))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4bd5d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] + x[24];
L_4bd2f4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (6))), &t, 2); }
  goto L_4bd5d8;
L_4bd314:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (47))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd330;
  x[8] = (uint32_t)(0x7ULL);
L_4bd324:;
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4bd340;
L_4bd330:;
  x[1] = (uint32_t)(0xd4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
L_4bd340:;
  if ((uint32_t)x[9] == 0) goto L_4bd36c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6))), &t, 2); }
L_4bd36c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[19]);
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (137))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4bd3b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 1);
  goto L_4bd3bc;
L_4bd3b8:;
  x[11] = (uint32_t)(0ULL);
L_4bd3bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (139))), 1); x[10] = (uint64_t)t; }
  x[19] = x[24];
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  if ((uint32_t)x[10] == 0) goto L_4bd400;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 1);
  goto L_4bd404;
L_4bd400:;
  x[11] = (uint32_t)(0ULL);
L_4bd404:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (143))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_4bd444;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 1);
  goto L_4bd448;
L_4bd444:;
  x[11] = (uint32_t)(0ULL);
L_4bd448:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (140))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_4bd5d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[11] = x[9] + x[22];
  goto L_4bd5b4;
L_4bd468:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (47))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4bd484;
  x[9] = (uint32_t)(0x7ULL);
L_4bd478:;
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4bd498;
L_4bd484:;
  x[1] = (uint32_t)(0xdfULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bc38cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14CheckEquipmentEP9PARTYDATAs
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
L_4bd498:;
  x[9] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[19]);
  x[10] = (uint32_t)((uint32_t)x[11] << 1);
  if ((uint32_t)x[11] == 0) goto L_4bd4cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
L_4bd4cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[19] = x[27];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (135))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4bd510;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
L_4bd510:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (149))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_4bd550;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 1);
  goto L_4bd554;
L_4bd550:;
  x[11] = (uint32_t)(0ULL);
L_4bd554:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (134))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_4bd594;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 1);
  goto L_4bd598;
L_4bd594:;
  x[11] = (uint32_t)(0ULL);
L_4bd598:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (138))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_4bd5d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[11] = x[9] + x[24];
L_4bd5b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] << 1);
  x[10] = (uint32_t)((uint32_t)x[12] + (3));
  x[12] = (uint32_t)((uint32_t)x[13] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (6))), &t, 2); }
  goto L_4bd5d8;
L_4bd5d4:;
  x[9] = (uint32_t)(0ULL);
L_4bd5d8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4bd668;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1d0cULL);
  x[11] = (uint32_t)(0x3224ULL);
  x[9] = x[10] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (x[11] << 0))), &t, 2); }
  x[9] = x[26] + x[28] * x[23];
  x[10] = (uint32_t)(0x1d18ULL);
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4bd668;
  x[11] = x[26] + x[28] * x[23];
  x[10] = x[11] + (x[10] << 3);
  x[11] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (7178))), &t, 2); }
  x[8] = (uint32_t)(0x20000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (7176))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (7180))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
L_4bd668:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bd684;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(0xfULL);
  x[12] = (uint32_t)(0x1d15ULL);
  goto L_4bd6c8;
L_4bd684:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x1d15ULL);
  if ((fz || fn != fv)) goto L_4bd69c;
  x[8] = (uint32_t)(0x10ULL);
  goto L_4bd6c8;
L_4bd69c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x46ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bd6ac;
  x[8] = (uint32_t)(0x11ULL);
  goto L_4bd6c8;
L_4bd6ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4bd6bc;
  x[8] = (uint32_t)(0x12ULL);
  goto L_4bd6c8;
L_4bd6bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x13ULL);
  x[8] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
L_4bd6c8:;
  x[9] = x[26] + x[28] * x[23];
  x[10] = (uint32_t)(0x1d18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[12] << 0))), &t, 1); }
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4bd710;
  x[11] = x[26] + x[28] * x[23];
  x[8] = (uint32_t)((uint32_t)x[8] + (286));
  x[10] = x[11] + (x[10] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (7176))), &t, 2); }
  x[8] = (uint32_t)(0x1c0aULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (x[8] << 0))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (7182))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
L_4bd710:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4bd744;
L_4bd718:;
  x[8] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[28] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 33;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[14]), &t, 1); }
L_4bd744:;
  x[8] = x[26] + x[28] * x[23];
  x[8] = x[8] + x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)(0x120ULL);
  if ((uint32_t)x[9] != 0) goto L_4bc728;
  x[9] = (uint32_t)(0x14ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  goto L_4bc728;
L_4bd764:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4bd798;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x321aULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-25));
  x[10] = (uint32_t)((uint32_t)x[10] + (-25));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 2); }
L_4bd798:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4bd7cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x321aULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (5));
  x[10] = (uint32_t)((uint32_t)x[10] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 2); }
L_4bd7cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4bc6d0(0x4bc6d0UL, (void *)&asm_4bc6d0);
