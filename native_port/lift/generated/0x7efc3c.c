#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d8DrawNode15drawSolidCircleERKNS_4Vec2EffjffRKNS_7Color4FE @ 0x6efc3c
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

static lift_x01 asm_6efc3c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-496);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (448))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (448))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (464))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (464))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (480))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (480))) + 8), &t, 8); }
  x[29] = sp + (480);
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (240))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-224))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (208))), &t, 8); }
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[24] = x[1];
  x[27] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac58f0UL)), 8); x[1] = (uint64_t)t; }
  x[25] = x[27] << 3;
  x[23] = x[0];
  x[0] = x[25] + (8);
  x[20] = x[3];
  x[22] = (uint32_t)((uint32_t)x[2]);
  x[0] = (uint64_t)lift_new(x[0]);
  if (x[0] == 0) goto L_6eff1c;
  x[28] = x[0];
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[28]), &t, 8); }
  x[28] = x[28] + (8);
  if ((uint32_t)x[22] == 0) goto L_6efee0;
  x[8] = (uint32_t)(0xfdbULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x40c90000ULL);
  v[0] = lift_fbits((float)((uint32_t)x[22]));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[0] = x[28];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[25];
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (192))), &t, 16); }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24]) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24]) + 4), 4); v[2] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((sp + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (160))) + 16), &t, 16); }
  if ((fc && !fz)) goto L_6efcf8;
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-224))), 16); v[5] = (u128)t; }
  x[24] = 0ULL;
  goto L_6efe7c;
L_6efcf8:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (192))), 16); v[0] = (u128)t; }
  x[24] = x[27] & 0xfffffffcULL;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (144))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-224))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[25] = x[29] + (-132);
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (208))), 16); v[0] = (u128)t; }
  x[20] = x[28];
  x[28] = x[29] + (-136);
  x[19] = x[29] + (-124);
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (112))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  x[21] = x[29] + (-128);
  x[26] = x[29] + (-116);
  x[23] = x[29] + (-120);
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (96))), &t, 16); }
  { uint64_t e = (uint64_t)(v[1] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (80))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[0] = (u128)t; }
  x[22] = x[24];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(sp), &t, 8); }
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  { uint64_t e = (uint64_t)(v[2] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[0] = (u128)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
L_6efd80:;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-208))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-208))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (144))), 16); v[1] = (u128)t; }
  x[0] = x[29] + (-140);
  x[1] = x[29] + (-144);
  v[0] = lift_vf1(1, v[0], 4);
  v[0] = lift_vf(1, v[1], v[0], 4);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (128))), 16); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[1], 4);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-192))), &t, 16); }
  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 4); v[0] = (u128)t; }
  x[0] = x[29] + (-132);
  x[1] = x[29] + (-136);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-176))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 16); v[0] = (u128)t; }
  v[0] = (u128)(uint32_t)(v[0] >> (32 * 1));
  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 16); v[0] = (u128)t; }
  x[0] = x[29] + (-124);
  x[1] = x[29] + (-128);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-176))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 16); v[0] = (u128)t; }
  v[0] = (u128)(uint32_t)(v[0] >> (32 * 2));
  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 16); v[0] = (u128)t; }
  x[0] = x[29] + (-116);
  x[1] = x[29] + (-120);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 64)) | ((u128)t << 64); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-176))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-192))), 16); v[0] = (u128)t; }
  v[0] = (u128)(uint32_t)(v[0] >> (32 * 3));
  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-140))), 4); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-176))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (96))) + 16), 16); v[3] = (u128)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[22] = (uint64_t)r; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); v[1] = (v[1] & ~((((u128)1 << 32) - 1) << 96)) | ((u128)t << 96); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 64)) | ((u128)t << 64); }
  v[1] = lift_vf(1, v[1], v[3], 4);
  v[1] = lift_vf(1, v[1], v[2], 4);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (80))), 16); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 96)) | ((u128)t << 96); }
  v[1] = lift_vf(2, v[1], v[2], 4);
  v[0] = lift_vf(1, v[0], v[3], 4);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[3] = (u128)t; }
  v[0] = lift_vf(1, v[0], v[3], 4);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (48))), 16); v[3] = (u128)t; }
  v[2] = lift_vf(2, v[0], v[3], 4);
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-208))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(v[1] >> 0); memcpy((void *)((x[20]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(v[2] >> 0); memcpy((void *)((x[20]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 32); memcpy((void *)((x[20]) + 8), &t, 4); }
  { uint32_t t = (uint32_t)(v[2] >> 32); memcpy((void *)((x[20]) + 12), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 64); memcpy((void *)((x[20]) + 16), &t, 4); }
  { uint32_t t = (uint32_t)(v[2] >> 64); memcpy((void *)((x[20]) + 20), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 96); memcpy((void *)((x[20]) + 24), &t, 4); }
  { uint32_t t = (uint32_t)(v[2] >> 96); memcpy((void *)((x[20]) + 28), &t, 4); }
  x[20] = x[20] + (32);
  v[1] = ((u128)0x400000004ULL << 64) | 0x400000004ULL;
  v[0] = lift_vi(0, v[0], v[1], 32, 4);
  if (!fz) goto L_6efd80;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[23] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-224))), 16); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[28] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6efee0;
L_6efe7c:;
  x[8] = x[26] + (x[24] << 3);
  x[19] = x[8] + (12);
L_6efe84:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (192))), 16); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((uint32_t)x[24]));
  x[0] = x[29] + (-148);
  x[1] = x[29] + (-152);
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (208))) + 16), 16); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-152))) + 4), 4); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (160))) + 16), 16); v[7] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[29] + (-224))), 16); v[5] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[6])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  x[24] = x[24] + (1);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[7])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[19] + (-4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[19] + (-4))) + 4), &t, 4); }
  x[19] = x[19] + (8);
  if (!fz) goto L_6efe84;
L_6efee0:;
  x[0] = x[29] + (-112);
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  v[2] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x760344UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4FC1Effff
  v[0] = (u128)(uint64_t)(0ULL);
  x[4] = x[29] + (-112);
  x[0] = x[23];
  x[1] = x[28];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6ef644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8DrawNode11drawPolygonEPKNS_4Vec2EiRKNS_7Color4FEfS6_
  x[0] = x[26];
  lift_delete((void *)x[0]);
L_6eff1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6eff4c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (480))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (464))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (448))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (496);
  return lift_x01{x[0], x[1]};
L_6eff4c:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall cocos2d_DrawNode_drawSolidCircle(DrawNode *self,Vec2 *param_1,float param_2,float param_3,uint param_4,float param_5, float param_6,Color4F *param_7)
{
  asm_6efc3c((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)param_4, (uint64_t)(uintptr_t)param_7, 0, 0, 0, 0, lift_f64(lift_fbits(param_2)), lift_f64(lift_fbits(param_3)), lift_f64(lift_fbits(param_5)), lift_f64(lift_fbits(param_6)), 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_6efc3c(0x6efc3cUL, (void *)&asm_6efc3c);
