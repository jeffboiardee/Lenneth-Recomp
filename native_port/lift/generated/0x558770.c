#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13CFieldMessage7GetHMaxERK13MessageAccessPfS4_iiii @ 0x458770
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

static lift_x01 asm_458770(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-256);
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = sp + (48);
  x[22] = (uint32_t)((uint32_t)x[7]);
  x[24] = (uint32_t)((uint32_t)x[6]);
  x[23] = (uint32_t)((uint32_t)x[5]);
  x[27] = (uint32_t)((uint32_t)x[4]);
  x[20] = x[3];
  x[28] = x[2];
  x[19] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb5e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccessC1ERKS_
  x[8] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[24]);
  x[9] = (uint32_t)((uint32_t)x[19] << 1);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[11] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[0] = sp + (48);
  v[9] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (44))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  if ((uint32_t)x[0] == 0) goto L_458a54;
  x[8] = (uint32_t)(0ULL);
  x[26] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (32))), &t, 8); }
  x[25] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  x[24] = x[21] + (2656);
  v[12] = lift_fbits((float)((int32_t)(uint32_t)x[27]));
  x[27] = (uint32_t)(0ULL);
  x[8] = x[21] + (92);
  v[10] = (u128)(uint64_t)(0ULL);
  x[19] = (uint32_t)(0xffffffffc3000000ULL);
  x[28] = (uint32_t)(0x437f0000ULL);
  v[13] = (u128)(uint64_t)(0x41100000ULL);
  v[14] = (u128)(uint64_t)(0x41c00000ULL);
  v[15] = v[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[26] >> 24);
  if ((uint32_t)x[8] == 0) goto L_4588bc;
  goto L_45886c;
L_45884c:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[27] : (uint64_t)(0ULL + 1));
L_458854:;
  x[0] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  x[26] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[0] == 0) goto L_458a2c;
  x[8] = (uint32_t)((uint32_t)x[26] >> 24);
  if ((uint32_t)x[8] == 0) goto L_4588bc;
L_45886c:;
  x[9] = (uint32_t)(0x4001ULL);
  x[8] = (uint32_t)((uint32_t)x[26] | 0x1ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xff000000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_458a2c;
  x[8] = (uint32_t)(0xbffdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x13ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_458854;
  x[9] = 0x45884cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x903a52UL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x903a52UL);
  switch (x[9]) { case 0x45884cULL: goto L_45884c; case 0x458854ULL: goto L_458854; case 0x4588acULL: goto L_4588ac; case 0x458924ULL: goto L_458924; case 0x458934ULL: goto L_458934; case 0x4589d8ULL: goto L_4589d8; case 0x4589f8ULL: goto L_4589f8; case 0x458a0cULL: goto L_458a0c; default: abort(); }  // jump table
L_4588ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (2);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  goto L_458854;
L_4588bc:;
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[23]));
  x[0] = sp + (48);
  x[3] = sp + (44);
  v[1] = (u128)(uint64_t)((uint32_t)x[19]);
  v[2] = (u128)(uint64_t)((uint32_t)x[28]);
  x[1] = (uint32_t)((uint32_t)x[26]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x3fc1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])));  // _ZN13MessageAccess11getChWidthFEjfffjPf (float result)
  v[8] = v[0];
  x[0] = (uint32_t)(0x1ULL);
L_4588e4:;
  x[1] = sp + (48);
  x[2] = sp + (40);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[20] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x458430UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage19MessageLineEndCheckERK13MessageAccessRfij
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[9]), b = lift_f32(v[15]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[9] = lift_fbits((fn) ? lift_f32(v[15]) : lift_f32(v[9]));
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[12]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_458a2c;
  v[10] = lift_fbits((lift_f32(v[10]) + lift_f32(v[8])));
  x[25] = (uint32_t)((uint32_t)x[26]);
  goto L_458854;
L_458924:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  goto L_458854;
L_458934:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (4))), &t, 4); }
  x[1] = 0xffffffffffffffffULL;
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[26] = x[21] + (x[27] << 5);
  x[25] = x[26] + (91);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[0] = x[25];
  x[8] = x[8] + (x[27] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); x[4] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x459288UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_459288
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (91))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (122))), &t, 1); }
  x[26] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] == 0) goto L_4589c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  x[27] = x[9] + (x[27] << 5);
L_458988:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (88))), 1); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[19]);
  v[2] = (u128)(uint64_t)((uint32_t)x[28]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  x[0] = x[24];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x3fc1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])));  // _ZN13MessageAccess11getChWidthFEjfffjPf (float result)
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  x[27] = x[27] + (1);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if ((uint32_t)x[8] != 0) goto L_458988;
L_4589c0:;
  x[0] = x[25];
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[27] = (uint64_t)t; }
  x[26] = (uint32_t)(0ULL);
  goto L_4588e4;
L_4589d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0ULL);
  x[0] = (uint32_t)(0x1ULL);
  v[15] = v[14];
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  v[8] = v[13];
  goto L_4588e4;
L_4589f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[23] = (uint64_t)t; }
  goto L_458854;
L_458a0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[15] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  goto L_458854;
L_458a2c:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_458ab4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (84))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[28] = (uint64_t)t; }
  { double a = lift_f32(v[10]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_458a5c;
  v[10] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
  if (x[28] != 0) goto L_458a60;
  goto L_458a64;
L_458a54:;
  x[27] = (uint32_t)(0ULL);
  v[10] = (u128)(uint64_t)(0ULL);
L_458a5c:;
  if (x[28] == 0) goto L_458a64;
L_458a60:;
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(x[28]), &t, 4); }
L_458a64:;
  if (x[20] == 0) goto L_458a74;
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[27]));
  v[0] = lift_fbits((lift_f32(v[9]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[20]), &t, 4); }
L_458a74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_458ac4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); v[14] = (u128)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_458ab4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[28] = (uint64_t)t; }
  if (x[28] != 0) goto L_458a60;
  goto L_458a64;
L_458ac4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_458770(0x458770UL, (void *)&asm_458770);
