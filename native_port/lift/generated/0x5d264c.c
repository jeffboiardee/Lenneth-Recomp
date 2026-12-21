#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap12SysGrpDispExEPmPKNS_6OBJECTEi @ 0x4d264c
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

static lift_x01 asm_4d264c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (80))), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  x[20] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[1] = sp + (48);
  x[2] = (uint32_t)(0ULL);
  x[8] = x[8] + x[9];
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[25] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(0x7cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (39))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (12))), &t, 2); }
  x[9] = x[10] | 0x3ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[25] + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[25] + (104))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[25]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x7eULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_4d270c;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (76))), &t, 4); }
  goto L_4d272c;
L_4d270c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (56))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (76))), &t, 4); }
L_4d272c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4848UL)), 8); x[27] = (uint64_t)t; }
  x[10] = (uint32_t)(0x40ULL);
  x[8] = x[27] + (x[26] << 6);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (12))), &t, 2); }
  x[10] = (uint32_t)(0x42500000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8cada0UL)), 8); v[1] = (u128)t; }
  x[10] = (uint32_t)(0xffULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[25] + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[25] + (112))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (96))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (39))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (98))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (77))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); v[3] = (u128)t; }
  x[8] = x[8] + (28);
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint64_t e = (uint32_t)((uint32_t)x[9]); v[2] = lift_vsplat(e, 2); }
  v[1] = (v[2] & v[1]) & (u128)0xffffffffffffffffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 1); x[8] = (uint64_t)t; }
  v[4] = lift_vi(3, v[1], 0, 32, 2);
  v[1] = lift_vf(2, v[0], v[3], 2);
  v[5] = v[4];
  v[2] = lift_vf1(4, v[0], 2);
  v[3] = lift_vf1(4, v[1], 2);
  v[5] = ((v[5] & v[1]) | (~v[5] & v[3])) & (u128)0xffffffffffffffffULL;
  v[4] = ((v[4] & v[0]) | (~v[4] & v[2])) & (u128)0xffffffffffffffffULL;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4d2824;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (52))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (58))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (54))), 2); x[12] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[2] = ((u128)0x0ULL << 64) | 0x100000001000ULL;
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[12] << 32);
  v[2] = lift_vi(1, v[2], v[0], 32, 2);
  v[1] = lift_vi(2, v[2], v[1], 32, 2);
  v[0] = lift_vf1(0, v[0], 2);
  x[9] = (uint32_t)(0x39800000ULL);
  v[3] = lift_vf(1, v[4], v[0], 2);
  v[0] = lift_vf(1, v[5], v[0], 2);
  v[1] = lift_vf1(0, v[1], 2);
  { uint64_t e = (uint32_t)((uint32_t)x[9]); v[2] = lift_vsplat(e, 2); }
  v[3] = lift_vf(2, v[3], v[1], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  v[4] = lift_vf(1, v[3], v[2], 2);
  v[5] = lift_vf(1, v[0], v[2], 2);
L_4d2824:;
  { u128 a_ = v[4], b_ = v[5], r_ = 0; { u128 s_ = 0 ? b_ : a_; r_ |= (((s_ >> (32 * 0)) & (u128)0xffffffffULL)) << (32 * 0); } { u128 s_ = 1 ? b_ : a_; r_ |= (((s_ >> (32 * 0)) & (u128)0xffffffffULL)) << (32 * 1); } v[1] = r_; }  // zip1
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_4d2840;
  v[0] = v[4];
  { u128 e_ = (v[5] >> 32) & (u128)0xffffffffULL; v[0] = (v[0] & ~((u128)0xffffffffULL << 0)) | (e_ << 0); }  // mov
  { u128 e_ = (v[1] >> 0) & (u128)0xffffffffffffffffULL; v[0] = (v[0] & ~((u128)0xffffffffffffffffULL << 64)) | (e_ << 64); }  // mov
  x[8] = (uint32_t)(0x44ULL);
  goto L_4d2940;
L_4d2840:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (66))), 2); x[0] = (uint32_t)(int32_t)t; }
  v[8] = (u128)(uint32_t)(v[5] >> (32 * 1));
  v[9] = (u128)(uint32_t)(v[4] >> (32 * 1));
  { u128 t = (u128)(v[4]); memcpy((void *)((sp) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)((sp) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (32))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (66))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (62))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 2); x[8] = (uint32_t)(int32_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp) + 16), 16); v[17] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[6] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[2] = lift_vf1(0, v[2], 2);
  { uint64_t e = (uint64_t)(v[2] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 2; ++k) r |= (u128)e << (32 * k); v[5] = r; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { u128 a_ = v[17], b_ = v[4], r_ = 0; { u128 s_ = 0 ? b_ : a_; r_ |= (((s_ >> (32 * 1)) & (u128)0xffffffffULL)) << (32 * 0); } { u128 s_ = 1 ? b_ : a_; r_ |= (((s_ >> (32 * 1)) & (u128)0xffffffffULL)) << (32 * 1); } v[1] = r_; }  // zip2
  v[5] = lift_vf(3, v[6], v[5], 2);
  { uint64_t e = (uint64_t)(v[2] >> 32) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 2; ++k) r |= (u128)e << (32 * k); v[6] = r; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[0] << 32);
  v[1] = lift_vf(3, v[1], v[6], 2);
  v[6] = (u128)(uint32_t)(v[2] >> (32 * 1));
  v[0] = lift_vf1(0, v[0], 2);
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[2])));
  v[7] = lift_fbits((lift_f32(v[9]) - lift_f32(v[6])));
  v[6] = lift_fbits((lift_f32(v[8]) - lift_f32(v[6])));
  v[17] = lift_fbits((lift_f32(v[17]) - lift_f32(v[2])));
  v[4] = lift_vf(1, v[0], lift_vsplat((uint32_t)(v[4] >> (32 * 0)), 2), 2);
  v[7] = lift_vf(1, v[0], lift_vsplat((uint32_t)(v[7] >> (32 * 0)), 2), 2);
  v[17] = lift_vf(1, v[0], lift_vsplat((uint32_t)(v[17] >> (32 * 0)), 2), 2);
  v[6] = lift_vf(1, v[0], lift_vsplat((uint32_t)(v[6] >> (32 * 0)), 2), 2);
  { u128 a_ = v[0], b_ = v[0], r_ = 0; { u128 s_ = 0 ? b_ : a_; r_ |= (((s_ >> (32 * 0)) & (u128)0xffffffffULL)) << (32 * 0); } { u128 s_ = 1 ? b_ : a_; r_ |= (((s_ >> (32 * 0)) & (u128)0xffffffffULL)) << (32 * 1); } { u128 s_ = 0 ? b_ : a_; r_ |= (((s_ >> (32 * 1)) & (u128)0xffffffffULL)) << (32 * 2); } { u128 s_ = 1 ? b_ : a_; r_ |= (((s_ >> (32 * 1)) & (u128)0xffffffffULL)) << (32 * 3); } v[0] = r_; }  // zip1
  { u128 t = (v[0] >> 64) | (v[0] << 64); v[0] = t; }
  { u128 e_ = (v[5] >> 0) & (u128)0xffffffffffffffffULL; v[5] = (v[5] & ~((u128)0xffffffffffffffffULL << 64)) | (e_ << 64); }  // mov
  { u128 e_ = (v[1] >> 0) & (u128)0xffffffffffffffffULL; v[1] = (v[1] & ~((u128)0xffffffffffffffffULL << 64)) | (e_ << 64); }  // mov
  v[16] = lift_vf(3, v[4], v[7], 2);
  v[4] = lift_vf(2, v[4], v[7], 2);
  v[5] = lift_vf(1, v[5], v[0], 4);
  v[0] = lift_vf(1, v[1], v[0], 4);
  x[10] = (uint32_t)(0x39800000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 2); x[9] = (uint64_t)t; }
  { u128 e_ = (v[4] >> 32) & (u128)0xffffffffULL; v[16] = (v[16] & ~((u128)0xffffffffULL << 32)) | (e_ << 32); }  // mov
  v[4] = lift_vf(2, v[5], v[0], 4);
  v[0] = lift_vf(3, v[5], v[0], 4);
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[3] = lift_vsplat(e, 2); }
  v[1] = lift_vf(3, v[17], v[6], 2);
  v[6] = lift_vf(2, v[17], v[6], 2);
  { u128 t = (v[0] >> 64) | (v[4] << 64); v[0] = t; }
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[7] = lift_vsplat(e, 4); }
  { u128 a_ = v[2], b_ = v[2], r_ = 0; { u128 s_ = 0 ? b_ : a_; r_ |= (((s_ >> (32 * 0)) & (u128)0xffffffffULL)) << (32 * 0); } { u128 s_ = 1 ? b_ : a_; r_ |= (((s_ >> (32 * 0)) & (u128)0xffffffffULL)) << (32 * 1); } { u128 s_ = 0 ? b_ : a_; r_ |= (((s_ >> (32 * 1)) & (u128)0xffffffffULL)) << (32 * 2); } { u128 s_ = 1 ? b_ : a_; r_ |= (((s_ >> (32 * 1)) & (u128)0xffffffffULL)) << (32 * 3); } v[17] = r_; }  // zip1
  { u128 e_ = (v[6] >> 32) & (u128)0xffffffffULL; v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | (e_ << 32); }  // mov
  v[5] = lift_vf(1, v[16], v[3], 2);
  { u128 t = (v[0] >> 64) | (v[0] << 64); v[0] = t; }
  { u128 t = (v[17] >> 64) | (v[17] << 64); v[17] = t; }
  v[1] = lift_vf(1, v[1], v[3], 2);
  v[3] = lift_vf(2, v[5], v[2], 2);
  v[0] = lift_vf(1, v[0], v[7], 4);
  v[5] = lift_vf(2, v[1], v[2], 2);
  v[0] = lift_vf(2, v[0], v[17], 4);
  x[8] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  v[4] = v[3];
L_4d2940:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x39800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = x[27] + (x[26] << 6);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[25] + (20))), &t, 4); }
  v[3] = (u128)(uint32_t)(v[0] >> (32 * 3));
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[25] + (40))), &t, 4); }
  v[3] = (u128)(uint32_t)(v[0] >> (32 * 2));
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[25] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[25] + (80))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); v[1] = (u128)t; }
  v[3] = (u128)(uint32_t)(v[4] >> (32 * 1));
  { u128 a_ = v[4], b_ = v[5], r_ = 0; for (int i = 0; i < 2; ++i) { uint32_t xa = (uint32_t)(a_ >> (32 * i)), xb = (uint32_t)(b_ >> (32 * i)); float fa, fb; memcpy(&fa, &xa, sizeof fa); memcpy(&fb, &xb, sizeof fb); if (fa > fb) r_ |= (u128)0xffffffffULL << (32 * i); } v[4] = r_; }  // fcmgt
  v[5] = (u128)(uint32_t)(v[5] >> (32 * 1));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[2] = (u128)(uint32_t)(v[0] >> (32 * 1));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[25] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[25] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[25] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[25] + (84))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (8))) + 0), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[9] + (8))) + 8), 8); v[1] = (u128)t; }
  v[5] = (u128)(uint64_t)(0xbf800000ULL);
  x[10] = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  v[3] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)(v[4] >> (32 * 1)));
  v[1] = lift_vf(2, v[0], v[1], 2);
  v[2] = lift_fbits((!fz) ? lift_f32(v[2]) : lift_f32(v[0]));
  v[0] = (u128)(uint32_t)(v[0] >> (32 * 1));
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  v[3] = lift_vf(2, v[1], v[3], 2);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = x[25] + (72);
  v[0] = lift_fbits((!fz) ? lift_f32(v[5]) : lift_f32(v[0]));
  v[4] = ((v[4] & v[3]) | (~v[4] & v[1])) & (u128)0xffffffffffffffffULL;
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[25] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[25] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[25] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[25] + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[25] + (28))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)((x[25] + (88))), &t, 8); }
  { uint32_t t = (uint32_t)(v[4] >> 32); memcpy((void *)(x[9]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = x[25] + (120);
  x[1] = sp + (48);
  x[2] = (uint32_t)(0x1ULL);
  x[10] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[25]), &t, 8); }
  x[25] = (x[25] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[0] = x[19];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4d2a84;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_4d2a84:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4d264c(0x4d264cUL, (void *)&asm_4d264c);
