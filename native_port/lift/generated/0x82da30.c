#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d6GLView18handleTouchesBeginEiPlPfS2_ @ 0x72da30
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

static lift_x01 asm_72da30(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-240);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  x[29] = sp + (224);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  x[0] = sp + (72);
  x[20] = x[3];
  x[21] = x[2];
  x[24] = (uint32_t)((uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  x[19] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74da14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d10EventTouchC1Ev
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_72dd5c;
  x[8] = x[19] + (40);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4720UL)), 8); x[8] = (uint64_t)t; }
  x[27] = 0ULL;
  x[28] = (uint32_t)((uint32_t)x[24]);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc872d8UL);
  goto L_72dacc;
L_72dab4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
L_72dac0:;
  x[27] = x[27] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72dd5c;
L_72dacc:;
  x[9] = x[27] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (x[9] << 0))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[27] << 3))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc872d8UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 4); v[0] = (u128)t; }
  if (x[8] == 0) goto L_72db20;
  x[9] = x[19];
L_72daf4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[9] = ((fn != fv)) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_72daf4;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72db20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_72dac0;
L_72db20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc87360UL)), 4); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_72db38;
  x[23] = (uint32_t)(0ULL);
  goto L_72dbdc;
L_72db38:;
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_72db44;
  x[23] = (uint32_t)(0x1ULL);
  goto L_72dbdc;
L_72db44:;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_72db50;
  x[23] = (uint32_t)(0x2ULL);
  goto L_72dbdc;
L_72db50:;
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_72db5c;
  x[23] = (uint32_t)(0x3ULL);
  goto L_72dbdc;
L_72db5c:;
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_72db68;
  x[23] = (uint32_t)(0x4ULL);
  goto L_72dbdc;
L_72db68:;
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_72db74;
  x[23] = (uint32_t)(0x5ULL);
  goto L_72dbdc;
L_72db74:;
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_72db80;
  x[23] = (uint32_t)(0x6ULL);
  goto L_72dbdc;
L_72db80:;
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_72db8c;
  x[23] = (uint32_t)(0x7ULL);
  goto L_72dbdc;
L_72db8c:;
  if ((((uint32_t)x[8] >> 8) & 1) != 0) goto L_72db98;
  x[23] = (uint32_t)(0x8ULL);
  goto L_72dbdc;
L_72db98:;
  if ((((uint32_t)x[8] >> 9) & 1) != 0) goto L_72dba4;
  x[23] = (uint32_t)(0x9ULL);
  goto L_72dbdc;
L_72dba4:;
  if ((((uint32_t)x[8] >> 10) & 1) != 0) goto L_72dbb0;
  x[23] = (uint32_t)(0xaULL);
  goto L_72dbdc;
L_72dbb0:;
  if ((((uint32_t)x[8] >> 11) & 1) != 0) goto L_72dbbc;
  x[23] = (uint32_t)(0xbULL);
  goto L_72dbdc;
L_72dbbc:;
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_72dbc8;
  x[23] = (uint32_t)(0xcULL);
  goto L_72dbdc;
L_72dbc8:;
  if ((((uint32_t)x[8] >> 13) & 1) != 0) goto L_72dbd4;
  x[23] = (uint32_t)(0xdULL);
  goto L_72dbdc;
L_72dbd4:;
  if ((((uint32_t)x[8] >> 14) & 1) != 0) goto L_72dac0;
  x[23] = (uint32_t)(0xeULL);
L_72dbdc:;
  x[9] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[23] & 31));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc87360UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac58f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x38ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc87000UL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  if (x[0] == 0) goto L_72dc2c;
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f440UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3RefC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (12))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (16))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[25]), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25] + (36))), &t, 16); }
L_72dc2c:;
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (32))) + 16), 16); v[2] = (u128)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc872e8UL) + ((uint64_t)(uint32_t)(uint32_t)x[23] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (64))), &t, 8); }
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[0] >> (32 * 0)) << 32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (28))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (72))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 1); x[9] = (uint64_t)t; }
  v[0] = lift_vf(3, v[2], v[0], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[25] + (12))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[25] + (36))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[25] + (28))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[25] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[25] + (44))) + 4), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_72dcb8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[26] = (uint64_t)t; }
  if (x[26] == 0) goto L_72dcd4;
L_72dc78:;
  x[25] = x[19];
L_72dc7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_72dc9c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_72dd34;
  x[25] = x[26];
  x[26] = x[8];
  goto L_72dc7c;
L_72dc9c:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_72dcdc;
  x[25] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25] + (8)), 8); x[8] = (uint64_t)t; }
  x[25] = x[25] + (8);
  if (x[8] == 0) goto L_72dcdc;
  x[26] = x[8];
  goto L_72dc7c;
L_72dcb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (28))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (16))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[25] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[25] + (36))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_72dc78;
L_72dcd4:;
  x[26] = x[19];
  x[25] = x[19];
L_72dcdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_72dd40;
L_72dce4:;
  x[0] = (uint32_t)(0x30ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[1] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[1]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[1] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[25]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc872d0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc87000UL);
  if (x[8] == 0) goto L_72dd1c;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (720))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[1] = (uint64_t)t; }
L_72dd1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30d2ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (8))), &t, 8); }
  goto L_72dd40;
L_72dd34:;
  x[25] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_72dce4;
L_72dd40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_72dab4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x72e5a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN7cocos2d5TouchENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
  goto L_72dac0;
L_72dd5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_72dd80;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (104))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73b614UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director11getInstanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (176))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x743154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d15EventDispatcher13dispatchEventEPNS_5EventE
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
L_72dd80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50d0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  if (x[0] == 0) goto L_72dd9c;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_delete((void *)x[0]);
L_72dd9c:;
  x[0] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73fdc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d5EventD2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_72ddd8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (240);
  return lift_x01{x[0], x[1]};
L_72ddd8:;
  abort();
  goto L_72dde4;
L_72dde4:;
  x[19] = x[0];
  goto L_72de00;
L_72de00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50d0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  if (x[0] == 0) goto L_72de20;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_delete((void *)x[0]);
L_72de20:;
  x[0] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73fdc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d5EventD2Ev
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall cocos2d_GLView_handleTouchesBegin(GLView *self,int param_1,long *param_2,float *param_3,float *param_4)
{
  asm_72da30((uint64_t)(uintptr_t)self, (uint64_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)(uintptr_t)param_3, (uint64_t)(uintptr_t)param_4, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_72da30(0x72da30UL, (void *)&asm_72da30);
