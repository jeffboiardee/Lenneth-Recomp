#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN22CommonDialogWindowBaseC2EPN7cocos2d4NodeEffffji @ 0x3b8db4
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

static lift_x01 asm_3b8db4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = x[0];
  x[10] = x[0];
  v[10] = v[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = (uint32_t)(0x100ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[0]), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9] + (120)), &t, 8); }
  x[9] = x[9] + (120);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10] + (80)), &t, 8); }
  x[10] = x[10] + (80);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (72))), &t, 2); }
  x[8] = (uint32_t)(0xffULL);
  x[19] = x[0];
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  x[9] = x[0] + (376);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (116))), &t, 4); }
  x[0] = x[0] + (136);
  x[22] = (uint32_t)((uint32_t)x[3]);
  x[21] = (uint32_t)((uint32_t)x[2]);
  v[8] = v[3];
  v[9] = v[2];
  v[11] = v[1];
  x[20] = x[1];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (88))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (112))), &t, 2); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[19] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (128))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (168);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (144))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (152))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (200);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (184))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (184))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (232);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (208))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (216))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (216))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (264);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (240))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (248))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (248))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (296);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (272))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (280))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (280))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (328);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (304))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (312))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (312))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (360);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (336))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (344))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (344))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = x[19] + (392);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (368))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (376))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[19] + (376))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732244UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Ev
  x[0] = (uint32_t)(0x2c0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (400))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[19] + (408))), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (16))), &t, 8); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6fe070UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4NodeC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (68))), &t, 4); }
  x[1] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[0] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ee8UL)), 8); x[21] = (uint64_t)t; }
  x[8] = x[9] << 5;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[22]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b8f54;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3b8f54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[0] = sp + (16);
  x[9] = (x[9] & ~0xffffffffffffffe0ULL) | ((x[8] << 5) & 0xffffffffffffffe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (32))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b8fa8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 8); x[1] = (uint64_t)t; }
L_3b8fa8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  x[0] = sp + (16);
  x[9] = (x[9] & ~0xffffffffffffffe0ULL) | ((x[8] << 5) & 0xffffffffffffffe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (64))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b8ff8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (64))), 8); x[1] = (uint64_t)t; }
L_3b8ff8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[0] = sp + (16);
  x[9] = (x[9] & ~0xffffffffffffffe0ULL) | ((x[8] << 5) & 0xffffffffffffffe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (96))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b9048;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (96))), 8); x[1] = (uint64_t)t; }
L_3b9048:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac57d0UL)), 8); x[21] = (uint64_t)t; }
  x[0] = sp + (16);
  x[8] = x[8] << 5;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (128))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b909c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (128))), 8); x[1] = (uint64_t)t; }
L_3b909c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[0] = sp + (16);
  x[9] = (x[9] & ~0xffffffffffffffe0ULL) | ((x[8] << 5) & 0xffffffffffffffe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b90ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (160))), 8); x[1] = (uint64_t)t; }
L_3b90ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[0] = sp + (16);
  x[9] = (x[9] & ~0xffffffffffffffe0ULL) | ((x[8] << 5) & 0xffffffffffffffe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (192))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b913c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 8); x[1] = (uint64_t)t; }
L_3b913c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  x[0] = sp + (16);
  x[9] = (x[9] & ~0xffffffffffffffe0ULL) | ((x[8] << 5) & 0xffffffffffffffe0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (224))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b918c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (224))), 8); x[1] = (uint64_t)t; }
L_3b918c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[24] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3b92b8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73b614UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director11getInstanceEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73d55cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d8Director15getTextureCacheEv
  x[21] = x[0];
  x[0] = sp + (16);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5618UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[1] = sp + (16);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x788e9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d12TextureCache8addImageERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b91ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3b91ec:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e8a88UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x42c80000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = sp + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  v[3] = v[2];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Effff
  x[1] = sp + (16);
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7145bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite17createWithTextureEPNS_9Texture2DERKNS_4RectEb
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1336))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[1] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x785264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d9Texture2D16setTexParametersERKNS0_10_TexParamsE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (24))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = sp + (16);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e5631UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[24] + (8))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b929c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3b929c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3b9344;
L_3b92b8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714974UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createEv
  x[8] = (uint32_t)(0x42c80000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[24]), &t, 8); }
  x[0] = sp + (16);
  v[1] = v[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73224cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeC1Eff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (16);
  x[0] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (336))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = sp + (16);
  x[1] = (uint32_t)(0xf7ULL);
  x[2] = (uint32_t)(0xeeULL);
  x[3] = (uint32_t)(0xe3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x75fde8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color3BC1Ehhh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (16);
  x[0] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1200))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3b9344:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (24))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (56))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (64))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (88))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (96))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (120))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (128))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (152))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (160))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (184))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (216))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (224))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (248))), &t, 1); }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x380ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b668cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11ScissorNodeC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  x[1] = x[20];
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b6840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11ScissorNode19setTargetOffsetNodeEPN7cocos2d4NodeE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[8] = (uint32_t)(0xc000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x44330000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[11])));
  { double a = lift_f32(v[8]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = (u128)(uint64_t)(0x40000000ULL);
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(((x[19] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[19] + (32))) + 4), &t, 4); }
  v[0] = lift_fbits((fn) ? lift_f32(v[1]) : lift_f32(v[8]));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[19]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((x[19] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[19] + (48))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3b94b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[10] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_3b94b0:;
  abort();
  goto L_3b94e8;
L_3b94e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b94fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
L_3b94f8:;
  lift_delete((void *)x[0]);
L_3b94fc:;
  x[0] = x[19];
  abort();
  x[19] = x[0];
  x[0] = x[22];
  goto L_3b94f8;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CommonDialogWindowBase_CommonDialogWindowBase(CommonDialogWindowBase *self,Node *param_1,float param_2,float param_3,float param_4, float param_5,uint param_6,int param_7)
{
  asm_3b8db4((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)param_6, (uint64_t)param_7, 0, 0, 0, 0, lift_f64(lift_fbits(param_2)), lift_f64(lift_fbits(param_3)), lift_f64(lift_fbits(param_4)), lift_f64(lift_fbits(param_5)), 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3b8db4(0x3b8db4UL, (void *)&asm_3b8db4);
