#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5aace8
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

static lift_x01 asm_5aace8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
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
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[1]);
  x[1] = sp + (48);
  x[2] = sp + (44);
  x[27] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (254))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (316))), 2); x[23] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (256))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)(0x38ULL);
  x[19] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5aafb8;
  x[20] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[21] * (uint32_t)x[23]);
  x[21] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[25]);
  x[25] = (uint32_t)(0x38ULL);
  x[24] = x[0];
  x[1] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(sp), &t, 8); }
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (9))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[24] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[24] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((x[24] + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[24] + (44))), &t, 2); }
  { uint64_t t = (uint64_t)(0x5aafecULL); memcpy((void *)(x[24]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[24] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[24] + (32))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x64ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (192))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (192))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[3] = sp + (44);
  x[4] = sp + (44);
  x[0] = x[8];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (44);
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (44);
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (32))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  x[8] = (uint32_t)((uint32_t)x[28]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x130ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[27] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x50ULL);
  x[11] = (uint32_t)(0x68ULL);
  x[12] = (uint32_t)(0x58ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)(0x280ULL);
  x[14] = (uint32_t)(0x160ULL);
  x[15] = (uint32_t)(0x20ULL);
  x[16] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  x[9] = (uint32_t)(0x1eULL);
  x[22] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)(0x40ULL);
  x[11] = (uint32_t)(0x28ULL);
  x[12] = (uint32_t)(0xfffffffffffffff1ULL);
  x[24] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)(0xfffffffffffffff4ULL);
  x[28] = (uint32_t)(0ULL);
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[23] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[26] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[25]));
  x[25] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[19] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  x[20] = (uint32_t)(0x80ULL);
  goto L_5aaec4;
L_5aae88:;
  x[8] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[28] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 33;
  x[20] = (uint32_t)((uint32_t)x[8] & 0x7ffffffcULL);
L_5aae9c:;
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[27] = x[27] + (56);
  x[20] = (uint32_t)(0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5aaf94;
L_5aaec4:;
  x[0] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[27]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 3))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2c0ULL);
  x[0] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (44))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (28))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[0] = (uint32_t)((uint32_t)x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (32))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[26]);
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (36))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[0]);
  x[0] = (uint32_t)(0xfffffffffffffffaULL);
  x[1] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0xfffffffffffffffaULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (16))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (20))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (24))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (46))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (52))), &t, 4); }
  if ((uint32_t)x[8] != 0) goto L_5aae88;
  x[20] = (uint32_t)((uint32_t)x[28] & 0x7ffffffcULL);
  goto L_5aae9c;
L_5aaf94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x918b26UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[26] = (uint64_t)t; }
L_5aafb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5aafe8;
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
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_5aafe8:;
  abort();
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
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[24] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[8] == 0) goto L_5ab024;
  x[22] = (uint32_t)(0x7cULL);
  goto L_5ab02c;
L_5ab024:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (798))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[22] = x[8] + (4);
L_5ab02c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[23] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5ab1a8;
  x[9] = x[0] + (512);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (421))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (316))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[8] = x[23] + (x[22] << 3);
  x[20] = x[0];
  x[28] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0ULL);
  x[22] = x[0] + (514);
  x[23] = x[0] + (516);
  x[21] = x[21] + (52);
  x[24] = x[8] + (128);
  x[25] = (uint32_t)((uint32_t)x[9] + (8));
  goto L_5ab154;
L_5ab084:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5ab194;
  x[9] = (uint32_t)(0x78ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (520))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (-8))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (-24))) + 0), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[21] + (-24))) + 8), 8); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (-36))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (-36))) + 4), 4); x[10] = (uint64_t)t; }
  x[4] = x[22];
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-8))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[11] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11] * (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (-28))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (-36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (-36))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[8] >> 8);
  x[2] = (uint32_t)((uint32_t)x[10] >> 8);
  x[5] = x[23];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (-24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (516))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (-8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (520))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (514))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (512))), 2); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (516))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (-44))), 8); x[5] = (uint64_t)t; }
  x[0] = x[24];
  x[4] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
L_5ab140:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  x[21] = x[21] + (56);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5ab19c;
L_5ab154:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (-4))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-4))), &t, 4); }
  if ((!fz && fn == fv)) goto L_5ab140;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (-6))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (-2));
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-6))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[21]), &t, 4); }
  if ((fn != fv)) goto L_5ab084;
  x[8] = (uint32_t)((uint32_t)x[9] + (-6));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-6))), &t, 2); }
  goto L_5ab084;
L_5ab194:;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  goto L_5ab140;
L_5ab19c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  goto L_5ab1ac;
L_5ab1a8:;
  x[27] = (uint32_t)(0ULL);
L_5ab1ac:;
  x[10] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 33;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5ab1dc;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (2210))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
L_5ab1dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5ab204;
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
L_5ab204:;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (2210))), &t, 1); }
  x[0] = x[19];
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
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5aace8(0x5aace8UL, (void *)&asm_5aace8);
