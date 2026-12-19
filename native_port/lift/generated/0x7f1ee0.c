#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d5Label5resetEv @ 0x6f1ee0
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

static lift_x01 asm_6f1ee0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (904))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f1f18;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f474UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref7releaseEv
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (904))), &t, 8); }
L_6f1f18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (912))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f1f28;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f474UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref7releaseEv
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (912))), &t, 8); }
L_6f1f28:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x700d6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node28removeAllChildrenWithCleanupEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (976))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f1f44;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f474UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref7releaseEv
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (976))), &t, 8); }
L_6f1f44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1576))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_6f1f8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1568))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_6f1f64;
L_6f1f54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[20] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  x[0] = x[20];
  if (x[20] != 0) goto L_6f1f54;
L_6f1f64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1560))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1568))), &t, 8); }
  if (x[8] == 0) goto L_6f1f88;
  x[9] = 0ULL;
L_6f1f74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1552))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[10] + (x[9] << 3))), &t, 8); }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f1f74;
L_6f1f88:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1576))), &t, 8); }
L_6f1f8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (928))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (936))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f1fb4;
L_6f1f9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[20] = x[20] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f474UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref7releaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (936))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f1f9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (928))), 8); x[20] = (uint64_t)t; }
L_6f1fb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (952))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (920))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (936))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (960))), &t, 8); }
  if (x[0] == 0) goto L_6f1fd0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7c39bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d14FontAtlasCache16releaseFontAtlasEPNS_9FontAtlasE
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (920))), &t, 8); }
L_6f1fd0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (720))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (1124))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (724))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (776))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (1000))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_6f2010;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (730))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (728))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f2024;
L_6f2000:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (768))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (760))), &t, 8); }
  goto L_6f2028;
L_6f2010:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (736))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f2000;
L_6f2024:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (752))), &t, 2); }
L_6f2028:;
  x[0] = sp + (8);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (32))), &t, 8); }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_6f2060;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (8))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  goto L_6f20c8;
L_6f2060:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[20] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_6f229c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[21] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_6f2090;
  x[9] = sp + (32);
  x[8] = (uint32_t)((uint32_t)x[20] << 1);
  x[22] = x[9] | 0x1ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 1); }
  if (x[20] != 0) goto L_6f20b0;
  goto L_6f20c0;
L_6f2090:;
  x[8] = x[20] + (16);
  x[23] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[23];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[23] | 0x1ULL;
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (48))), &t, 8); }
L_6f20b0:;
  x[0] = x[22];
  x[1] = x[21];
  x[2] = x[20];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_6f20c0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (x[20] << 0))), &t, 1); }
L_6f20c8:;
  x[20] = sp + (32);
  x[9] = (uint32_t)(0x41400000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (72))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (76))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_6f20e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f20e8:;
  x[0] = x[19] + (808);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_6f2118;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (32))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = sp + (32);
  x[11] = x[11] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = x[8] >> 1;
  x[1] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[9]);
  x[2] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_6f2118:;
  x[8] = x[20] + (24);
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (12))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[1] = (u128)t; }
  x[8] = x[19] + (844);
  x[0] = x[19] + (784);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[19] + (832))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (864))), &t, 4); }
  x[2] = 0ULL;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
  x[0] = x[19] + (872);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (868))), &t, 1); }
  x[2] = (uint32_t)(0x9ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x941648UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1016))), 8); x[0] = (uint64_t)t; }
  x[20] = x[19] + (1004);
  x[8] = (uint32_t)(0x41400000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (896))), &t, 4); }
  if (x[0] == 0) goto L_6f217c;
  lift_delete((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1016))), &t, 8); }
L_6f217c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (1012))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1024))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4560UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[19] + (1028);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b88UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[19] + (1128);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1144))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55a8UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[0] = (u128)t; }
  x[8] = x[19] + (1148);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1200))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3bb8UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (1528))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (1532))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (1496))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ee0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047c8UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1544))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1608))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (1536))), &t, 8); }
  x[8] = x[19] + (1620);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[20] + (608))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1632))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_6f2248;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (624))), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (1632))), &t, 8); }
L_6f2248:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1640))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (416))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (32))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f2270;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_6f2270:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6f2298;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_6f2298:;
  abort();
L_6f229c:;
  x[0] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_6f22cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  goto L_6f22c8;
L_6f22c8:;
  lift_delete((void *)x[0]);
L_6f22cc:;
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_6f1ee0(0x6f1ee0UL, (void *)&asm_6f1ee0);
