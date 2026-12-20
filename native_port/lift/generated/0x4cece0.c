#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN11FontManager12LABEL_OBJECT17funcAddFontBufferEifffiRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEPN7cocos2d4NodeE @ 0x3cece0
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

static lift_x01 asm_3cece0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 1;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  if (x[8] == 0) goto L_3cf04c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (101))), 1); x[8] = (uint64_t)t; }
  x[21] = x[4];
  x[22] = x[3];
  x[20] = (uint32_t)((uint32_t)x[2]);
  v[8] = v[2];
  v[9] = v[1];
  v[10] = v[0];
  x[23] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  if ((uint32_t)x[8] == 0) goto L_3ced9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (109))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3cee14;
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (44))), &t, 4); }
  x[24] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24] + (72)), 8); x[25] = (uint64_t)t; }
  x[24] = x[24] + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (37))), &t, 1); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3ced7c;
  goto L_3cedb0;
L_3ced70:;
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_3cedb0;
L_3ced7c:;
  x[9] = x[8] + (-328);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  x[20] = x[8] + (-336);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3ced70;
  x[8] = x[8] + (-312);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_3ced70;
L_3ced9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[1] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cf074UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11FontManager12LABEL_OBJECT18getEmptyFontBufferEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (104))), &t, 4); }
  goto L_3cef74;
L_3cedb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[19] + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3cee1c;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[25] + (316);
  x[9] = x[25] + (336);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (332))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[25]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (128))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (192))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (256))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (256))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[25] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3cee2c;
  goto L_3ceee0;
L_3cee14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[1] = (uint64_t)t; }
  goto L_3ceef4;
L_3cee1c:;
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d0370UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIN11FontManager17LOCKED_STRING_SETENS_9allocatorIS2_EEE24__emplace_back_slow_pathIJEEEvDpOT_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3ceee0;
L_3cee2c:;
  x[26] = 0xc0c0c0c0c0c0c0c0ULL;
  x[25] = 0ULL;
  x[26] = (x[26] & ~0xffffULL) | 0xc0c1ULL;
  x[27] = (uint32_t)(0xaaULL);
  x[28] = (uint32_t)(0x18ULL);
  x[20] = (uint32_t)(0x3ULL);
  x[21] = (uint32_t)(0xffffffffc47a0000ULL);
  v[11] = (u128)(uint64_t)(0x3f800000ULL);
  x[23] = (uint32_t)(0xffULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x94e73bUL);
L_3cee58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[9] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  v[1] = v[0];
  x[10] = x[25] + x[8];
  x[10] = (uint64_t)(((unsigned __int128)(uint64_t)x[10] * (uint64_t)x[26]) >> 64);
  x[10] = x[10] >> 7;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 3))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] - x[10] * x[27];
  x[8] = x[25] + x[8];
  v[2] = v[11];
  x[22] = x[9] + x[8] * x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  v[3] = v[11];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ab378UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel14setParamStringEffffjjbjbjPKcNS_16S_FONT_DRAW_TYPEEN15FontCharManager9FONT_TYPEE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac88cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel10setVisibleEb
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[22] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3cee58;
L_3ceee0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (104))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[23] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
L_3ceef4:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cf074UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11FontManager12LABEL_OBJECT18getEmptyFontBufferEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (104))), &t, 4); }
  x[0] = x[24] + (-328);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3cef1c;
  x[8] = x[8] >> 1;
  if (x[8] != 0) goto L_3cef30;
  goto L_3cef28;
L_3cef1c:;
  x[8] = x[24] + (-320);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3cef30;
L_3cef28:;
  x[8] = x[24] + (-336);
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)((x[8]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[8]) + 4), &t, 4); }
L_3cef30:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[22] + (8))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[22] + (8))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = x[8] >> 1;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (!fz) ? (uint64_t)x[9] : (uint64_t)(x[22] + 1);
  x[2] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (-4))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3cef74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[9] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 2);
  x[8] = x[8] + (-304);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-4))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (-4))), &t, 4); }
L_3cef74:;
  x[24] = x[19];
  { int32_t t = 0; memcpy(&t, (const void *)(x[24] + (104)), 4); x[9] = (uint64_t)(int64_t)t; }
  x[24] = x[24] + (104);
  x[8] = 0xc0c0c0c0c0c0c0c0ULL;
  x[8] = (x[8] & ~0xffffULL) | 0xc0c1ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (-72))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (-96))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (20))) + 0), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (20))) + 4), 4); x[5] = (uint64_t)t; }
  x[9] = x[13] + x[9];
  x[8] = (uint64_t)(((unsigned __int128)(uint64_t)x[9] * (uint64_t)x[8]) >> 64);
  x[8] = x[8] >> 7;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[8] << 3))), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (12))) + 0), 4); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (12))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 4); x[4] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaaULL);
  x[11] = (uint32_t)(0x18ULL);
  x[8] = x[9] - x[8] * x[10];
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[0] = x[15] + x[8] * x[11];
  x[3] = (!fz) ? (uint64_t)x[14] : (uint64_t)(x[22] + 1);
  x[1] = (uint32_t)((uint32_t)x[23]);
  v[0] = v[10];
  v[1] = v[9];
  v[2] = v[8];
  x[2] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ce100UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4])); x[0] = r_.a; x[1] = r_.b; }  // _ZN11FontManager10LABEL_DATA7addFontEifffiPKcjiijjffPN7cocos2d4NodeE
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[24] + (-48))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[24] + (-48))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3cf004;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[8] + (4);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (56))), &t, 8); }
  goto L_3cf010;
L_3cf004:;
  x[0] = x[19] + (48);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ecd8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIiNS_9allocatorIiEEE21__push_back_slow_pathIRKiEEvOT_
L_3cf010:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[10] = (uint64_t)t; }
  x[11] = 0xc0c0c0c0c0c0c0c0ULL;
  x[11] = (x[11] & ~0xffffULL) | 0xc0c1ULL;
  x[8] = x[9] + x[8];
  x[9] = (uint64_t)(((unsigned __int128)(uint64_t)x[8] * (uint64_t)x[11]) >> 64);
  x[9] = x[9] >> 7;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xaaULL);
  x[12] = (uint32_t)(0x18ULL);
  x[8] = x[8] - x[9] * x[11];
  x[8] = x[10] + x[8] * x[12];
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (17))), &t, 1); }
L_3cf04c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[10] = (u128)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3cece0(0x3cece0UL, (void *)&asm_3cece0);
