#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15Lib_TouchButton11isTouchMoveEPN8fine_lib14Lib_MultiInputEbi @ 0x2fa8f4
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

static lift_x01 asm_2fa8f4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[2]);
  x[19] = x[0];
  x[20] = x[1];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (182))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fa960;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fa9a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1560))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fa9a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (190))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (182))), &t, 1); }
  if ((uint32_t)x[8] != 0) goto L_2fa968;
  goto L_2fa9a4;
L_2fa960:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (190))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fa9a4;
L_2fa968:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1560))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fa9a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (120);
  x[2] = x[19] + (144);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (190))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
L_2fa9a4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_2fa9dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2faa54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (191))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2fafa8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2faac4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  goto L_2faacc;
L_2fa9dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_2fa9f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2faa44;
L_2fa9f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2faa08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_2faa44;
L_2faa08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2faa1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_2faa44;
L_2faa1c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2faa30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_2faa44;
L_2faa30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fab74;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_2fab74;
L_2faa44:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2faa78;
  x[10] = (uint32_t)(0ULL);
  goto L_2faec4;
L_2faa54:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2faa8c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (191))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2fafa8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fabd4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  goto L_2fabdc;
L_2faa78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fab60;
  x[10] = (uint32_t)(0x1ULL);
  goto L_2faec4;
L_2faa8c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2faab4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2faab4:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  goto L_2fb054;
L_2faac4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[8] = (uint64_t)t; }
L_2faacc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (4);
  x[1] = sp + (8);
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_2fab0c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (176))), &t, 4); }
  if ((fn != fv)) goto L_2fafa8;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (188))), &t, 1); }
  goto L_2fafa8;
L_2fab0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (182))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_2fad98;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fad98;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fad98;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fad98;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2face0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (72);
  x[2] = x[19] + (96);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
L_2fab58:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  goto L_2fad8c;
L_2fab60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fac84;
  x[10] = (uint32_t)(0x2ULL);
  goto L_2faec4;
L_2fab74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_2fb054;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fb054;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fb050;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (72);
  x[2] = x[19] + (96);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
  goto L_2fb054;
L_2fabd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[8] = (uint64_t)t; }
L_2fabdc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (4);
  x[1] = sp;
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_2faf50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_2fae10;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fae10;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fae10;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fae10;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (181))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2fad18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (189))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2fadd4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (190))), &t, 1); }
  x[22] = x[19] + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  x[23] = x[19] + (96);
L_2fac4c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
  goto L_2fae04;
L_2fac84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fac98;
  x[10] = (uint32_t)(0x3ULL);
  goto L_2faec4;
L_2fac98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2facac;
  x[10] = (uint32_t)(0x4ULL);
  goto L_2faec4;
L_2facac:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2faccc;
  x[10] = (uint32_t)(0ULL);
  goto L_2faebc;
L_2faccc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fad04;
  x[10] = (uint32_t)(0x1ULL);
  goto L_2faebc;
L_2face0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fad38;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (181))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[22] = x[19] + (72);
  x[23] = x[19] + (96);
  if ((uint32_t)x[8] == 0) goto L_2fae70;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  goto L_2fad58;
L_2fad04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fae5c;
  x[10] = (uint32_t)(0x2ULL);
  goto L_2faebc;
L_2fad18:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (120);
  x[2] = x[19] + (144);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[5]));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  goto L_2fadf8;
L_2fad38:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (189))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fae8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (190))), &t, 1); }
  x[22] = x[19] + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  x[23] = x[19] + (96);
L_2fad58:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
L_2fad8c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_2fad98:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fadc4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fadc4:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  x[0] = (uint32_t)(0x1ULL);
  goto L_2fb054;
L_2fadd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[22] = x[19] + (72);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[23] = x[19] + (96);
  if (fz) goto L_2fb07c;
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
L_2fadf8:;
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
L_2fae04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_2fae10:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (182))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fae44;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fae44:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (188))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  goto L_2fb054;
L_2fae5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2faeac;
  x[10] = (uint32_t)(0x3ULL);
  goto L_2faebc;
L_2fae70:;
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)(0ULL);
  goto L_2faea4;
L_2fae8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (120);
  x[2] = x[19] + (144);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
L_2faea4:;
  x[5] = (uint32_t)(0ULL);
  goto L_2fab58;
L_2faeac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2faf7c;
  x[10] = (uint32_t)(0x4ULL);
L_2faebc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
L_2faec4:;
  x[11] = (uint32_t)(0x1ULL);
  x[11] = x[11] << (x[10] & 63);
  x[9] = x[9] | x[11];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (16);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_2faf50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (191))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (182))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (188))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_2fafa8;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fafa8;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fafa8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fafa8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (72);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[2] = x[19] + (96);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  if (fz) goto L_2faf88;
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  goto L_2faf94;
L_2faf50:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2faf7c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2faf7c:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  goto L_2fafe8;
L_2faf88:;
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0ULL);
L_2faf94:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_2fafa8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fafe8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 8); x[10] = (uint64_t)t; }
  x[8] = x[9] >> 6;
  x[0] = (uint32_t)(0x1ULL);
  x[9] = x[0] << (x[9] & 63);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[10]) & (uint64_t)(x[9]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_2fb054;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(x[9]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_2fafe8;
  x[0] = (uint32_t)(0x1ULL);
  goto L_2fb054;
L_2fafe8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (191))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fb050;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] == 0) goto L_2fb054;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fb054;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[20] = (uint64_t)t; }
  x[21] = x[19] + (72);
  x[22] = x[19] + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = x[21];
  x[2] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
  goto L_2fb054;
L_2fb050:;
  x[0] = (uint32_t)(0ULL);
L_2fb054:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fb084;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_2fb07c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  goto L_2fac4c;
L_2fb084:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2fa8f4(0x2fa8f4UL, (void *)&asm_2fa8f4);
