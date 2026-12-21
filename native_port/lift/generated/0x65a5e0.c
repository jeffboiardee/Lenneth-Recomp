#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x55a5e0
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

static lift_x01 asm_55a5e0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (56);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (56))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (229))), 1); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55a664;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55a64c;
  if ((uint32_t)x[8] != 0) goto L_55a690;
  x[1] = (uint32_t)(0x14ULL);
  goto L_55abf4;
L_55a64c:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55ac0c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55abb4;
  x[1] = (uint32_t)(0x15ULL);
  goto L_55abc4;
L_55a664:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55a6a4;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  if ((((uint32_t)x[20] >> 0) & 1) != 0) goto L_55abf0;
L_55a67c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (56))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55ac0c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (235))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_55ac0c;
  goto L_55abf0;
L_55a690:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55ac0c;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_55ac0c;
L_55a6a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (229))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55abec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55abec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[22] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55abdc;
  x[10] = (uint64_t)&LIFT_DATA_AT(0x915120UL) + (x[27] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[24] << 1))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)(0xa0ULL);
  x[23] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  x[8] = x[10] + (x[10] << 1);
  x[21] = x[0];
  { uint64_t t = (uint64_t)(0x55b160ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (54))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (56))), &t, 2); }
  x[1] = x[8] << 4;
  x[0] = (uint32_t)(0x1ULL);
  x[9] = 0x55b160ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[21] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[21] + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[21] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[21] + (52))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (80);
  x[1] = (uint32_t)(0x65ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (80);
  x[1] = (uint32_t)(0x6cULL);
  x[8] = x[8] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[21] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  x[1] = x[29] + (-92);
  x[2] = x[29] + (-96);
  x[0] = x[19];
  x[8] = x[8] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[21] + (40))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[20] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (256))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-96))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-96))) + 4), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1996))), 1); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (32))), &t, 4); }
  x[20] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[20]);
  x[9] = (uint32_t)(0xcULL);
  x[12] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[14] << 2));
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 4);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[13]));
  x[11] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[20]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 7));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 8); x[25] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (40))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-96))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[28] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (58))), &t, 2); }
  if (!fz) goto L_55a868;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[3] = sp + (76);
  x[4] = sp + (72);
  x[5] = sp + (60);
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[1] = (uint64_t)t; }
  x[3] = sp + (68);
  x[4] = sp + (64);
  x[5] = sp + (60);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[29] + (-96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[29] + (-96))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  x[8] = (uint32_t)((uint32_t)x[0] << 16);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint64_t)((int32_t)(uint32_t)x[8] >> 15));
  x[8] = (uint32_t)((uint32_t)x[8] + (2048));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
L_55a868:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (56))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55abdc;
  x[9] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[28]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91511aUL) + (x[27] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[8] = (uint64_t)t; }
  x[10] = x[24];
  x[22] = (uint32_t)((uint32_t)x[9] << 8);
  x[9] = x[10] & 0x1ULL;
  x[10] = (uint32_t)(0x1eULL);
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[8] * (uint32_t)x[10]);
  x[11] = (uint32_t)(0xeULL);
  x[10] = (uint32_t)((uint32_t)x[22] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[24] = 0ULL;
  x[23] = (uint32_t)((uint32_t)x[20] << 8);
  x[13] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (24))) + 4), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915138UL) + x[9] * x[11];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (52))), &t, 4); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0x915138UL);
  goto L_55a900;
L_55a8e0:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (44))), &t, 2); }
L_55a8e4:;
  x[13] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[25] + (20))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (56))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[24] = x[24] + (1);
  x[25] = x[25] + (48);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_55abdc;
L_55a900:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (24))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (26))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (21))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (54))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55a950;
  x[8] = 0ULL;
  x[9] = (uint32_t)(0x8ULL);
L_55a920:;
  x[10] = x[25] + x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[10]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[10]) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = x[25] + x[8];
  x[8] = x[8] + (1);
  x[9] = x[9] + (4);
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (8))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (20))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (54))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55a920;
L_55a950:;
  if ((uint32_t)x[27] == 0) goto L_55a9b8;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55aa20;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55aaa4;
  x[11] = (uint32_t)((uint32_t)x[24] << 1);
  x[10] = (uint32_t)((uint32_t)x[24] & 0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (22))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[24] << 8);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (21))), &t, 1); }
  x[10] = x[11] & 0xf00ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 1))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[10] = x[10] * x[11];
  x[11] = x[10] >> 63;
  x[10] = x[10] >> 35;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[11] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  goto L_55aac4;
L_55a9b8:;
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[25] + (22))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[25] + (25))), &t, 1); }
  if (x[24] == 0) goto L_55aab4;
  x[8] = x[24] << 2;
  x[28] = x[8] + (-4);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915154UL) + x[28];
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915164UL) + x[28];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (52))), &t, 4); }
  goto L_55aac4;
L_55aa20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[25] + (22))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[24] & 0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (25))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[12] = (uint32_t)(-(uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11] * (uint32_t)x[8]);
  x[8] = (uint32_t)(0x7fffULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (4095));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 15));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  if (x[24] != 0) goto L_55aac0;
  goto L_55aabc;
L_55aaa4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[28] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  goto L_55aac4;
L_55aab4:;
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
L_55aabc:;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[25] + (21))), &t, 1); }
L_55aac0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[28] = (uint64_t)t; }
L_55aac4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[10]);
  x[28] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[20] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[28] * (uint32_t)x[28]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20] * (uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 6);
  x[8] = (uint32_t)((uint32_t)x[10] >> 6);
  x[10] = (uint32_t)((uint32_t)x[11] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (4))), &t, 2); }
  if (!fz) goto L_55ab48;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (2))), &t, 2); }
L_55ab48:;
  if ((((uint32_t)x[24] >> 0) & 1) != 0) goto L_55a8e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x160ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (36))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (256));
  x[0] = (uint32_t)(0x1a0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (40))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (320));
  x[0] = (uint32_t)(0xfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (42))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (55));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (46))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (58))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (58))), &t, 2); }
  goto L_55a8e4;
L_55abb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915114UL) + (x[8] << 1))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915114UL);
L_55abc4:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_55ac04;
L_55abdc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(sp), 4); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2210))), &t, 1); }
L_55abec:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55a67c;
L_55abf0:;
  x[1] = (uint32_t)(0x17ULL);
L_55abf4:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
L_55ac04:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_55ac0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55ac3c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_55ac3c:;
  abort();
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[1] = 0ULL;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_55b12c;
  x[10] = 0x55aca4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9150daUL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9150daUL);
  switch (x[10]) { case 0x55aca4ULL: goto L_55aca4; case 0x55ae00ULL: goto L_55ae00; case 0x55ae1cULL: goto L_55ae1c; case 0x55ae70ULL: goto L_55ae70; case 0x55ae78ULL: goto L_55ae78; case 0x55af84ULL: goto L_55af84; case 0x55afbcULL: goto L_55afbc; case 0x55b094ULL: goto L_55b094; case 0x55b0e4ULL: goto L_55b0e4; case 0x55b0f0ULL: goto L_55b0f0; case 0x55b104ULL: goto L_55b104; case 0x55b12cULL: goto L_55b12c; default: abort(); }  // jump table
L_55aca4:;
  x[8] = (uint32_t)((uint32_t)x[20] & (uint32_t)x[0]);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_55b06c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52918UL)), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2048))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[22] = (uint64_t)t; }
  x[10] = (uint32_t)(0x140ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] << 5);
  x[8] = (uint32_t)(0xfULL);
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] >> 12));
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (432))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0x7ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[20] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (432))), &t, 2); }
  if (x[20] == 0) goto L_55ad74;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55ad58;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
L_55ad58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_55ad74:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55adec;
  x[9] = (uint32_t)(0x80ULL);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(0x55bdacULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xa8ULL);
  x[8] = 0x55bdacULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x1007ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[8] = (uint32_t)(0x315ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x90000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 4); }
  x[8] = (uint32_t)(0xd890ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[8] = (uint32_t)(0x1fULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (72))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (96))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (120))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (144))), &t, 1); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_55adec:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5291cUL)), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2004))), &t, 1); }
  goto L_55b064;
L_55ae00:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  x[1] = (uint32_t)(0x17ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0x7ULL);
  goto L_55b068;
L_55ae1c:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xbeULL);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (252))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0xaULL);
  goto L_55afa8;
L_55ae70:;
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_55afa4;
  goto L_55b06c;
L_55ae78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52918UL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1024));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0x78ULL);
  x[13] = (uint32_t)(0xffffffffffffffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[1] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 12));
  x[10] = x[9] & 0xfffULL;
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (-36));
  x[9] = (uint32_t)((uint32_t)x[9] + (4059));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffff000ULL);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x800ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] << 4);
  x[11] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  x[2] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[19] + (258))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52918UL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (316))), &t, 2); }
  { int32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5291cUL)), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[10] = x[9] * x[10];
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 34);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[11] = (uint32_t)(0xaULL);
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10] * (uint32_t)x[11]);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[10] != 0) goto L_55af34;
  x[0] = (uint32_t)(0x4aULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2332))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2328))), 4); x[8] = (uint64_t)t; }
L_55af34:;
  x[10] = (uint32_t)(0xffffffffffffefdbULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (2332))), &t, 4); }
  if ((!fz && fn == fv)) goto L_55b06c;
  x[1] = (uint32_t)(0x9ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint64_t)t; }
  x[10] = x[19] + (282);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_55b064;
L_55af84:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_55b06c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (6688))), &t, 8); }
L_55afa4:;
  x[1] = (uint32_t)(0xbULL);
L_55afa8:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_55b064;
L_55afbc:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  x[1] = (uint32_t)(0x33ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55b05c;
  x[8] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (48))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (56))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x55c1a0ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  x[0] = sp + (8);
  x[1] = (uint32_t)(0x6aULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[9] = 0x55c1a0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (8);
  x[1] = (uint32_t)(0x6bULL);
  x[8] = x[8] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (32))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x840ULL);
  x[8] = x[8] + (20);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (40))), &t, 8); }
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x14ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
L_55b04c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (x[8] << 0))), &t, 1); }
  x[8] = x[8] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x854ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55b04c;
L_55b05c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2210))), &t, 1); }
L_55b064:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_55b068:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_55b06c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55b15c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_55b094:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_55b0ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_55b0ac:;
  x[1] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  goto L_55b06c;
L_55b0e4:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  x[8] = (uint32_t)(0x8ULL);
  goto L_55b068;
L_55b0f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_55b06c;
  x[8] = (uint32_t)(0x9ULL);
  goto L_55b068;
L_55b104:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  x[1] = (uint32_t)(0x28ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0x15ULL);
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_55b06c;
L_55b12c:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_55b06c;
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2004))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_55b06c;
L_55b15c:;
  abort();
  sp = sp + (-288);
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  x[29] = sp + (272);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[20] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (32))), 16); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (50))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (96))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55b910;
  x[8] = (uint32_t)((uint32_t)x[9] + (1028));
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[21] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  x[28] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[22] = (uint32_t)((uint32_t)x[9] + (4));
  x[27] = (uint32_t)(0x1a13ULL);
  v[8] = ((u128)0x0ULL << 64) | 0x600000006ULL;
  v[9] = ((u128)0x0ULL << 64) | 0x300000003ULL;
  x[8] = x[8] << 1;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  goto L_55b22c;
L_55b20c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (27))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55b418;
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
L_55b218:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[25] = x[25] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_55b904;
L_55b22c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (22))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_55b2d8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[27] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_55b218;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (22))), &t, 2); }
  if (!fz) goto L_55b218;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (21))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55b2d8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x70ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); v[10] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55b2d8;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x55b970ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  x[1] = (uint32_t)(0x67ULL);
  v[10] = lift_vshift(v[10], 2, 32, 2, 8);  // sshr
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26] + (24)), &t, 8); }
  x[26] = x[26] + (24);
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((x[26] + (32))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x70ULL);
  x[0] = (uint32_t)(0xffffffffffffff70ULL);
  x[1] = (uint32_t)(0x90ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (46))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (320));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (44))), &t, 2); }
L_55b2d8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55b20c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[3] = sp + (112);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  x[4] = sp + (108);
  x[5] = sp + (104);
  x[8] = x[8] + (x[9] << 3);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[10]), &t, 4); }
  x[11] = x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[26] = x[8] + (152);
  x[9] = (uint32_t)((uint32_t)x[10] >> 2);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (4))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (28))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (28))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (36))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[11] >> 8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (112))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[4] = (uint64_t)t; }
  x[7] = (uint32_t)(0x7676ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x580000ULL);
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (42))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (28))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (28))) + 4), 4); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-48));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (42))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (46))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[21]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (40))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[25] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[25] + (28))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (46))), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_55b3f0;
  x[0] = (uint32_t)(0xa0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (32))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + (384));
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0x8889ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[8] = x[8] >> 36;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (42))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (112))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x188ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_55b3f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)(0x16ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)((uint32_t)x[8] >> 8);
  x[4] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
L_55b3f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (44))), &t, 2); }
  if ((!fz && fn == fv)) goto L_55b20c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (58))), &t, 2); }
  goto L_55b20c;
L_55b418:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55b4a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[26] = (uint64_t)t; }
  x[21] = 0ULL;
  x[27] = x[8] + (1120);
L_55b438:;
  x[8] = x[25] + (x[21] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[8] = (uint64_t)t; }
  x[3] = sp + (124);
  x[4] = sp + (120);
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[8] >> 8);
  x[5] = sp + (116);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (116))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (120))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (124))), 2); x[1] = (uint64_t)t; }
  x[6] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[27];
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55b438;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[21] = (uint64_t)t; }
  x[27] = (uint32_t)(0x1a13ULL);
L_55b4a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_55b218;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (8))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (8))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 4); x[26] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  if ((fc && !fz)) goto L_55b4d8;
  x[10] = (uint32_t)((uint32_t)x[9] << 16);
  x[11] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (3145728));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x1d40000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_55b4e8;
L_55b4d8:;
  x[27] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_55b89c;
  goto L_55b4f4;
L_55b4e8:;
  x[27] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_55b89c;
L_55b4f4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55b89c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[4] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[2] = (uint32_t)((uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[1]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_55b89c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915174UL) + (x[11] << 0))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91517aUL) + (x[11] << 0))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x18ULL);
  x[8] = x[20] + x[8] * x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (460))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (462))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (25))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55b88c;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_55b88c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_55b65c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915188UL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0xceULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[6] = (uint32_t)(0xaULL);
  x[7] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(0x3c0ULL);
  x[0] = x[20];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x915180UL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x915180UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[8] = (uint32_t)(0xf6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[6] = (uint32_t)(0xaULL);
  x[7] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(0x398ULL);
  x[0] = x[20];
  x[2] = x[26];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915188UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x62ULL);
  x[3] = (uint32_t)(0x58ULL);
  x[4] = (uint32_t)(0xfff1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_55b87c;
L_55b65c:;
  if ((uint32_t)x[9] != 0) goto L_55b87c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); v[10] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[26] << 40)) >> 48));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (60))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55b714;
  { uint64_t t = (uint64_t)(0x55bb40ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[10] = (uint64_t)t; }
  x[26] = x[0];
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[1] = (uint32_t)(0x66ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[26] + (24)), &t, 8); }
  x[26] = x[26] + (24);
  x[0] = x[26];
  v[10] = (v[10] & ~ ((((u128)0x0ULL) << 64) | (u128)0xff000000ffULL)) & (u128)0xffffffffffffffffULL;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((x[26] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[26] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[26] + (40))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (48))), &t, 4); }
  x[8] = 0x100ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0x7c00000000ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (52))), &t, 8); }
  x[8] = (uint32_t)(0x10001ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (60))), &t, 4); }
L_55b714:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); v[10] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55b7c4;
  { uint64_t t = (uint64_t)(0x55bb40ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[10] = (uint64_t)t; }
  x[26] = x[0];
  { u128 a_ = v[0], b_ = v[9], d_ = v[10], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[10] = r_; }  // mla
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[26] + (24)), &t, 8); }
  x[26] = x[26] + (24);
  x[1] = (uint32_t)(0x66ULL);
  x[0] = x[26];
  v[10] = (v[10] & ~ ((((u128)0x0ULL) << 64) | (u128)0xff000000ffULL)) & (u128)0xffffffffffffffffULL;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((x[26] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[26] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[26] + (40))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (48))), &t, 4); }
  x[8] = 0xc8ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0x7c00000000ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (52))), &t, 8); }
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (60))), &t, 4); }
L_55b7c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); v[10] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55b874;
  { uint64_t t = (uint64_t)(0x55bb40ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[10] = (uint64_t)t; }
  x[26] = x[0];
  { u128 a_ = v[0], b_ = v[8], d_ = v[10], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[10] = r_; }  // mla
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[26] + (24)), &t, 8); }
  x[26] = x[26] + (24);
  x[1] = (uint32_t)(0x66ULL);
  x[0] = x[26];
  v[10] = (v[10] & ~ ((((u128)0x0ULL) << 64) | (u128)0xff000000ffULL)) & (u128)0xffffffffffffffffULL;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((x[26] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[26] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[26] + (40))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (48))), &t, 4); }
  x[8] = 0x90ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0x7c00000000ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (52))), &t, 8); }
  x[8] = (uint32_t)(0x7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (60))), &t, 4); }
L_55b874:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[21] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (52))), &t, 2); }
L_55b87c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5350e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_NoiseArrowP11CHAR_ACTION
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x535154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_TripleDistressP11CHAR_ACTION
L_55b88c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (792))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (24))), &t, 1); }
L_55b89c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[25] + (8))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55b8d4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (16))), &t, 4); }
L_55b8d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (26))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55b8f0;
  if ((uint32_t)x[27] == 0) goto L_55b8fc;
L_55b8e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (27))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (27))), &t, 1); }
  goto L_55b8fc;
L_55b8f0:;
  if ((uint32_t)x[27] != 0) goto L_55b8e0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_55b8e0;
L_55b8fc:;
  x[27] = (uint32_t)(0x1a13ULL);
  goto L_55b218;
L_55b904:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  goto L_55b914;
L_55b910:;
  x[24] = (uint32_t)(0ULL);
L_55b914:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55b934;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_55b934;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_55b934:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55b96c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); v[10] = (u128)t; }
  sp = sp + (288);
  return lift_x01{x[0], x[1]};
L_55b96c:;
  abort();
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[27] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (798))), 2); x[25] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[24] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (421))), 1); x[26] = (uint64_t)t; }
  x[20] = x[0];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  x[21] = x[20] + (768);
  x[22] = x[20] + (770);
  x[23] = x[20] + (772);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  x[3] = x[21];
  x[4] = x[22];
  x[5] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (56))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (56))) + 4), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (70))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x70ULL);
  x[11] = (uint32_t)(0x58ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 3));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (780))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[12] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffffff00ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 9);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff0000ULL);
  x[7] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[20] + (776))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_55baec;
  x[9] = x[24] + (x[25] << 3);
  x[24] = (uint32_t)((uint32_t)x[26] + (1028));
  x[25] = x[8] + (20);
  x[28] = (uint32_t)(0x1ULL);
  x[26] = x[9] + (152);
L_55ba80:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[0] = x[26];
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_55baec;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (776))), 4); x[7] = (uint64_t)t; }
  x[9] = (uint32_t)(0xeULL);
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x18ULL);
  x[8] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  x[25] = x[25] + x[8];
  goto L_55ba80;
L_55baec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (70))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-56));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (70))), &t, 2); }
  if ((fn != fv)) goto L_55bb20;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_55bb20:;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_55a5e0(0x55a5e0UL, (void *)&asm_55a5e0);
