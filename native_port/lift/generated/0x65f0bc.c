#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon @ 0x55f0bc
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

static lift_x01 asm_55f0bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[5];
  x[21] = (uint32_t)((uint32_t)x[4]);
  x[22] = (uint32_t)((uint32_t)x[3]);
  x[23] = (uint32_t)((uint32_t)x[2]);
  x[24] = (uint32_t)((uint32_t)x[1]);
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55f47c;
  x[26] = x[0];
  x[0] = (uint32_t)(0x206ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (16))), &t, 8); }
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ad0UL)), 8); x[10] = (uint64_t)t; }
  x[14] = (uint32_t)(0x366ULL);
  x[15] = (uint32_t)(0x14ULL);
  x[9] = (uint32_t)(0x80ULL);
  x[11] = (uint32_t)(0x7ULL);
  x[12] = (uint32_t)(0x4060ULL);
  x[13] = (uint32_t)(0x20ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x3660000ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x960000ULL);
  x[16] = (uint32_t)(0x1e0000ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[26] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((x[26] + (16))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[26] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[26] + (42))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[26] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[26] + (46))), &t, 2); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[26] + (32))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[26]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[26] + (64))), &t, 2); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[26] + (66))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[21] = (uint64_t)t; }
  x[17] = sp + (48);
  x[0] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x6ULL);
  x[10] = (uint32_t)(0x9ULL);
  x[11] = sp + (88);
  x[12] = sp + (56);
  x[13] = sp + (72);
  x[27] = 0ULL;
  x[8] = (uint32_t)(0ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0xa0000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x80000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x140000ULL);
  x[25] = x[17] | 0x2ULL;
  x[28] = x[11] + (4);
  x[26] = x[12] + (4);
  x[19] = x[13] + (4);
  x[20] = sp + (36);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (36))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (32))), &t, 4); }
L_55f1d0:;
  x[0] = (uint32_t)(0x40ULL);
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = sp + (44);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0] + (192));
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[10] = sp + (52);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[27] << 0))), 2); x[10] = (uint64_t)t; }
  x[12] = sp + (40);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (x[27] << 0))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (192));
  x[14] = (uint32_t)((uint32_t)x[10] + (1024));
  x[10] = x[10] & 0xfffULL;
  x[14] = (uint32_t)((uint32_t)x[14] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[24]);
  x[11] = sp + (32);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[27] << 0))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 40)) >> 48));
  x[8] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[26] + (-4))), &t, 2); }
  x[12] = (uint32_t)(-(uint32_t)x[12]);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[26] + (-2))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[14]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (x[27] << 0))), 2); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[9]));
  x[14] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[8]));
  x[14] = (uint32_t)((uint32_t)x[12] + (4095));
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] >> 12));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-2))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (4095));
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] >> 12));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (2))), &t, 2); }
  x[8] = (uint32_t)(-((uint32_t)x[11] >> 12));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[26]), &t, 2); }
  x[13] = (uint32_t)(-(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (-4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (-2))), &t, 2); }
  x[8] = (uint32_t)(-((uint32_t)x[9] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[26] + (2))), &t, 2); }
  if (fz) goto L_55f2dc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[27] << 0))), 2); x[8] = (uint64_t)t; }
  x[27] = x[27] + (2);
  x[28] = x[28] + (8);
  x[26] = x[26] + (8);
  x[19] = x[19] + (8);
  goto L_55f1d0;
L_55f2dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[19] = (uint64_t)t; }
  x[8] = sp + (56);
  x[9] = sp + (88);
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[23] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x1eULL);
  x[25] = x[8] + (8);
  x[27] = x[9] + (8);
  x[28] = (uint32_t)(0x28ULL);
L_55f310:;
  x[12] = (uint32_t)((uint32_t)x[20] + (1024));
  x[8] = (uint32_t)((uint32_t)x[20] & 0xfffULL);
  x[9] = sp + (72);
  x[10] = x[27];
  x[11] = x[25];
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[13] = (uint32_t)(0x24ULL);
L_55f32c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (x[12] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-8))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (-8))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[16]);
  x[3] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[0]);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[15] * (uint32_t)x[17]);
  x[16] = (uint32_t)(-(uint32_t)x[16]);
  x[0] = (uint32_t)(-(uint32_t)x[0]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1] * (uint32_t)x[14]);
  x[0] = (uint32_t)((uint32_t)x[2] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[15] * (uint32_t)x[1]);
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[2]));
  x[2] = (uint32_t)((uint32_t)x[16] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[15] + (4095));
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[14] + (4095));
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[15]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[14]));
  x[17] = x[22] + x[13];
  x[0] = (uint32_t)((uint32_t)x[0] >> 12);
  x[16] = (uint32_t)((uint32_t)x[16] >> 12);
  x[15] = (uint32_t)((uint32_t)x[15] >> 12);
  x[14] = (uint32_t)((uint32_t)x[14] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((sp + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[17] + (-36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[14] = (uint64_t)t; }
  x[13] = x[13] + (8);
  x[11] = x[11] + (2);
  x[10] = x[10] + (2);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (-34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (24))), 2); x[14] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x44ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (-32))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (30))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (-4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[15] = (uint64_t)t; }
  x[9] = x[9] + (2);
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (-2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (26))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (24))), 2); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[17]), &t, 2); }
  if (!fz) goto L_55f32c;
  x[0] = (uint32_t)(0xfULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (69))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (68))), &t, 1); }
  x[0] = (uint32_t)(0x14ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (64))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (71));
  x[9] = (uint32_t)((uint32_t)x[0] + (1));
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[22] + (70))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (72))), &t, 2); }
  x[20] = (uint32_t)((uint32_t)x[20] + (585));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (66))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (71))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (74);
  if (!fz) goto L_55f310;
  x[8] = (uint32_t)(0xfb38ULL);
  x[9] = (uint32_t)(0xfffffffffcae0000ULL);
  x[10] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (52))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (56))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (60))), &t, 2); }
L_55f47c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55f4ac;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_55f4ac:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_55f0bc(0x55f0bcUL, (void *)&asm_55f0bc);
