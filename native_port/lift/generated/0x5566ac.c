#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13CFieldMessage23MessageMain_MESP_NORMALEv @ 0x4566ac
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

static lift_x01 asm_4566ac(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (144))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5138UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3bf0UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 21) & 1) != 0) goto L_4567ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1300))), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_456738;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1288))), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_456748;
L_456738:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1290))), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_45759c;
L_456748:;
  x[9] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 4); }
  if ((((uint32_t)x[8] >> 27) & 1) == 0) goto L_45679c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  x[8] = x[28] + (x[8] << 4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (9))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_45679c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x467930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15InitVoiceStatusEi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xf7ffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_45679c:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x467930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15InitVoiceStatusEi
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x467930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15InitVoiceStatusEi
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x467930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15InitVoiceStatusEi
  x[0] = (uint32_t)(0x3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x467930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15InitVoiceStatusEi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x804ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000000ULL);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xfbffffffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[19]), &t, 4); }
  if (fz) goto L_4567f4;
  x[9] = (uint32_t)(0xf7fbULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xebff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10000000ULL);
  goto L_4567f0;
L_4567ec:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffff7fffULL);
L_4567f0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_4567f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2882))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2882))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_45681c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_45681c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2872))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45683c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2882))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_456874;
  goto L_45687c;
L_45683c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_456858;
  if ((uint32_t)x[8] != 0) goto L_456860;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2872))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2882))), &t, 1); }
  goto L_45687c;
L_456858:;
  x[8] = (uint32_t)(0x8ULL);
  goto L_456868;
L_456860:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_45687c;
L_456868:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2882))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_45687c;
L_456874:;
  x[25] = (uint32_t)(0ULL);
  goto L_456884;
L_45687c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2882))), &t, 1); }
  x[25] = (uint32_t)(0x1ULL);
L_456884:;
  x[20] = x[19] + (2656);
  x[0] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (140))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fbc34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess13getPrevFontChEv
  x[9] = x[19] + (2894);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (56))), &t, 8); }
  x[9] = x[19] + (2892);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (16))), &t, 8); }
  x[9] = x[19] + (2922);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (80))), &t, 8); }
  x[9] = x[19] + (2918);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (72))), &t, 8); }
  x[9] = x[19] + (2914);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
  x[9] = x[19] + (2910);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  x[9] = x[19] + (2906);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  x[9] = x[19] + (2902);
  x[8] = sp + (112);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (24))), &t, 8); }
  x[9] = x[19] + (2898);
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  x[9] = x[19] + (92);
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  v[10] = (u128)(uint64_t)(0x41200000ULL);
  v[11] = (u128)(uint64_t)(0x41c00000ULL);
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (88))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (88))) + 8), &t, 8); }
  if ((((uint32_t)x[25] >> 0) & 1) != 0) goto L_456928;
  goto L_45755c;
L_456904:;
  x[0] = x[20];
  x[1] = x[24];
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess10setCurPrevEPKhS1_
L_456914:;
  x[25] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x6ULL);
L_45691c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45755c;
L_456924:;
  if ((((uint32_t)x[25] >> 0) & 1) == 0) goto L_45755c;
L_456928:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2664))), 8); x[23] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  if ((uint32_t)x[0] == 0) goto L_457504;
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[0] >> 24);
  if ((uint32_t)x[8] == 0) goto L_45697c;
  x[9] = (uint32_t)(0x4000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xff000000ULL);
  x[8] = (uint32_t)((uint32_t)x[22] | 0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4569ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[3] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x457f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage35MessageMain_MESP_NORMAL_setNextLineEbjPKh
  x[21] = (uint32_t)(0ULL);
  goto L_456914;
L_45697c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2846))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2838))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456904;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_456904;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc3000000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x437f0000ULL);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  x[3] = sp + (140);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x3fc1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])));  // _ZN13MessageAccess11getChWidthFEjfffjPf (float result)
  v[8] = v[0];
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456ea8;
L_4569cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2883))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_456ea8;
  x[25] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_4569ec:;
  x[8] = (uint32_t)(0xbffeULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[8]);
  x[25] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x6ULL);
  if ((fc && !fz)) goto L_45691c;
  x[10] = 0x45691cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x903a14UL) + (x[9] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x903a14UL);
  switch (x[10]) { case 0x45691cULL: goto L_45691c; case 0x456a20ULL: goto L_456a20; case 0x456a3cULL: goto L_456a3c; case 0x456a6cULL: goto L_456a6c; case 0x456b08ULL: goto L_456b08; case 0x456b40ULL: goto L_456b40; case 0x456b68ULL: goto L_456b68; case 0x456c34ULL: goto L_456c34; case 0x456c78ULL: goto L_456c78; case 0x456ca4ULL: goto L_456ca4; case 0x456cd0ULL: goto L_456cd0; case 0x456cf8ULL: goto L_456cf8; case 0x456d18ULL: goto L_456d18; case 0x456d48ULL: goto L_456d48; default: abort(); }  // jump table
L_456a20:;
  x[8] = (uint32_t)(0x2ULL);
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (14))), &t, 1); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456a3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 15) & 1) != 0) goto L_456fd8;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xc000000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_457100;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0ULL);
  x[8] = x[8] + (-3);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456a6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] + (2);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  if ((((uint32_t)x[10] >> 7) & 1) != 0) goto L_4572c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1516))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4572c4;
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x452e88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10faceReadOKEv
  x[25] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0x6ULL);
  if ((uint32_t)x[22] == 0) goto L_45691c;
  if ((uint32_t)x[0] != 0) goto L_45691c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_4572c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_457244;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2918))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457254;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2914))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457264;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2910))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4573fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2906))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_45740c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2902))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457414;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2898))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_45741c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[12] = (uint64_t)t; }
  x[8] = 0ULL;
  x[11] = 0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_457420;
  goto L_4574d0;
L_456b08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[27] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  x[23] = x[27] + (1);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  x[0] = x[23];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  x[0] = (uint64_t)(strchr((const char *)x[0], (int)x[1]));  // libc
  if (x[0] == 0) goto L_457004;
  x[24] = x[0];
  x[22] = x[28];
  x[0] = x[20];
  x[1] = x[24];
  goto L_45703c;
L_456b40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 1); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456b68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[23] = (uint64_t)t; }
  x[9] = x[9] + (2);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  if ((((uint32_t)x[8] >> 21) & 1) != 0) goto L_456bac;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1300))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_456bac;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_456bc8;
L_456bac:;
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_456bc8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1516))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_456bc8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x452e88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10faceReadOKEv
  if ((uint32_t)x[0] == 0) goto L_4572d8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
L_456bc8:;
  x[9] = (uint32_t)(0x804ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_456be8;
  x[9] = (uint32_t)(0xf7fbULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_456be8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2922))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_456ffc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2918))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_4570f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2914))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_457228;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2910))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_45723c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2906))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_45724c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2902))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_45725c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2898))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_45726c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_457404;
L_456c2c:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffdffffULL);
  goto L_457234;
L_456c34:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2816))), 4); v[1] = (u128)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[8] = x[8] & 0x3fULL;
  x[8] = x[19] + (x[8] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (624))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  x[8] = (uint32_t)(0x6ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (2816))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456c78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2882))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2872))), &t, 1); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456ca4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (2879))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b352cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager12setFontColorEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2879))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b349cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager19convFontShadowColorEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (2776))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3828UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager14setShadowColorEj
  goto L_4572c4;
L_456cd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[9] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (89))), &t, 1); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456cf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (2);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x467c0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SetupReadVoiceDataEi
  goto L_4572c4;
L_456d18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (2);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (2656))), &t, 8); }
  x[8] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2780))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456d48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2696))), 4); x[11] = (uint64_t)t; }
  x[10] = 0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[9] = x[9] + (x[25] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 4); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  goto L_456d84;
L_456d78:;
  x[10] = x[10] + (16);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x200ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_456db8;
L_456d84:;
  x[11] = x[9] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (508))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456d78;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2842))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (512))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456d78;
  x[11] = x[9] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (516))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456d78;
  goto L_456e0c;
L_456db8:;
  x[10] = 0ULL;
  goto L_456dcc;
L_456dc0:;
  x[10] = x[10] + (16);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x200ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_456e0c;
L_456dcc:;
  x[11] = x[9] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (504))), 4); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_456dc0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (508))), 4); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_456dc0;
  x[11] = x[9] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (512))), 4); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_456dc0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (516))), 4); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_456dc0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2842))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[9] + (504))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[9] + (508))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (512))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (516))), &t, 4); }
L_456e0c:;
  x[27] = x[19] + (x[25] << 5);
  x[0] = x[27] + (91);
  x[1] = 0xffffffffffffffffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[19] + (90))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x459288UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_459288
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (91))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (122))), &t, 1); }
  x[27] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] == 0) goto L_456e78;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)(0xffffffffc3000000ULL);
  x[26] = (uint32_t)(0x437f0000ULL);
  x[25] = x[9] + (x[25] << 5);
L_456e40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[28]);
  v[2] = (u128)(uint64_t)((uint32_t)x[26]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x3fc1fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])));  // _ZN13MessageAccess11getChWidthFEjfffjPf (float result)
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[25] = x[25] + (1);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[27]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[27] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if ((uint32_t)x[8] != 0) goto L_456e40;
L_456e78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[27]));
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5138UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3bf0UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4569cc;
L_456ea8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2883))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp + (112))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[3] = (uint64_t)t; }
  x[2] = sp + (112);
  x[1] = x[20];
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x458430UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage19MessageLineEndCheckERK13MessageAccessRfij
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2816))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_456f74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0x3fULL;
  x[8] = x[19] + (x[8] << 5);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (616))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2871))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_456f34;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456f1c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2873))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_456f34;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_456f34;
L_456f1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2879))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b336cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager22callOneTimeChnageColorEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2879))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b349cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager19convFontShadowColorEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (2776))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3828UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager14setShadowColorEj
L_456f34:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); v[0] = (u128)t; }
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x458550UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage11SetDrawFontEjf
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2816))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2872))), 1); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (2816))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_456fc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x82ULL);
  x[25] = (uint32_t)(0x1ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  goto L_456fc8;
L_456f74:;
  x[2] = (uint32_t)(0x4000ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0xff000000ULL);
  x[0] = x[19];
  x[3] = x[24];
  x[25] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x457f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage35MessageMain_MESP_NORMAL_setNextLineEbjPKh
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_456fa8;
  x[0] = x[20];
  x[1] = x[24];
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess10setCurPrevEPKhS1_
  x[25] = (uint32_t)(0ULL);
L_456fa8:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc194UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess7skipSpcEv
  x[8] = (uint32_t)(0x1ULL);
  x[22] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2883))), &t, 1); }
  goto L_456fc4;
L_456fc0:;
  x[25] = (uint32_t)(0x1ULL);
L_456fc4:;
  x[8] = (uint32_t)(0x6ULL);
L_456fc8:;
  x[21] = (uint32_t)((uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456fd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_456fe4:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 1); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_456ffc:;
  x[9] = (uint32_t)(0x7ULL);
  goto L_457270;
L_457004:;
  x[0] = x[23];
  x[22] = x[28];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2878))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x4ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[24] = x[23] + x[0];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  x[1] = (fz) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x93a3e5UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x946286UL));
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2878))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x946286UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
L_45703c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb81cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess16setCurrentPtrTopEPKh
  x[28] = x[24] - x[23];
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (112))), &t, 8); }
  if (fc) goto L_4575f0;
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x16ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_45706c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] << 1);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (112))), &t, 1); }
  goto L_457088;
L_45706c:;
  x[8] = x[28] + (16);
  x[25] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[25];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[25] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (128))), &t, 8); }
L_457088:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[22];
  if (fz) goto L_4570bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5138UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[22] = (uint64_t)t; }
  x[10] = ~x[27];
  x[9] = x[10] + x[24];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4570d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[27] = (uint64_t)t; }
  goto L_45715c;
L_4570bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5138UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[22] = (uint64_t)t; }
  goto L_45716c;
L_4570d4:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_45711c;
  x[11] = x[24] + x[0];
  x[10] = x[10] + x[11];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_45711c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[27] = (uint64_t)t; }
  goto L_45715c;
L_4570f8:;
  x[9] = (uint32_t)(0x6ULL);
  goto L_457270;
L_457100:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  x[10] = x[28] + (x[9] << 4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (9))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_457230;
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  x[25] = (uint32_t)(0x1ULL);
  goto L_456fe4;
L_45711c:;
  x[10] = x[9] & 0xffffffffffffffe0ULL;
  x[11] = x[0] + (16);
  x[23] = x[23] + x[10];
  x[0] = x[0] + x[10];
  x[12] = x[27] + (17);
  x[13] = x[10];
L_457134:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 16), 16); v[1] = (u128)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[12] = x[12] + (32);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[11] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[11] + (-16))) + 16), &t, 16); }
  x[11] = x[11] + (32);
  if (!fz) goto L_457134;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45716c;
L_45715c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[9] = (uint64_t)t; }
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (1);
  if (!fz) goto L_45715c;
L_45716c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2824))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2816))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2828))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2820))), 4); v[3] = (u128)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2876))), 1); x[8] = (uint64_t)t; }
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2864))), 2); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[10] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 3));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  x[1] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[9] = (uint32_t)(0xffffffffffffffecULL);
  v[8] = lift_fbits((lift_f32(v[0]) + lift_f32(v[10])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[13] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[12] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[8])));
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[13])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[12])));
  x[5] = (uint32_t)(0xcULL);
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa514UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager9addButtonEiPKciiii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2800))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_457214;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2796))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_457214;
  v[0] = lift_fbits((lift_f32(v[13]) + lift_f32(v[11])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2800))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[19] + (2804))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (2808))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[12] & 0xffffffffULL)); memcpy((void *)((x[19] + (2812))), &t, 4); }
L_457214:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4572c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_4572c4;
L_457228:;
  x[9] = (uint32_t)(0x5ULL);
  goto L_457270;
L_457230:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4000000ULL);
L_457234:;
  x[25] = (uint32_t)(0x1ULL);
  goto L_45739c;
L_45723c:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_457270;
L_457244:;
  x[8] = (uint32_t)(0x7ULL);
  goto L_457420;
L_45724c:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_457270;
L_457254:;
  x[8] = (uint32_t)(0x6ULL);
  goto L_457420;
L_45725c:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_457270;
L_457264:;
  x[8] = (uint32_t)(0x5ULL);
  goto L_457420;
L_45726c:;
  x[9] = (uint32_t)(0x1ULL);
L_457270:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2894))), 1); x[10] = (uint64_t)t; }
  x[9] = x[19] + (x[9] << 2);
  x[9] = x[9] + (2892);
  if ((((uint32_t)x[10] >> 2) & 1) == 0) goto L_457288;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_457288:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2898))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2902))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2906))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2910))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2914))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2918))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2892))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2922))), &t, 1); }
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_4572c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1516))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4572c4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x452e88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10faceReadOKEv
  if ((uint32_t)x[0] == 0) goto L_4572d8;
L_4572c4:;
  x[25] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_4572d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457344;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 17) & 1) != 0) goto L_456c2c;
  goto L_4572c4;
L_457344:;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_45737c;
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff00ULL) | (((uint32_t)x[23] << 8) & 0xff00ULL));
  x[10] = (uint32_t)(0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  if (!fz) goto L_4573b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_4573b8;
L_457374:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffeULL);
  goto L_4573bc;
L_45737c:;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_45738c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
L_45738c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffdffffULL);
L_45739c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_4573b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[22] == 0) goto L_457374;
L_4573b8:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
L_4573bc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2854))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)(0xc9ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (69));
  if (fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[25] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (2824))), &t, 4); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_4573fc:;
  x[8] = (uint32_t)(0x4ULL);
  goto L_457420;
L_457404:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  goto L_457288;
L_45740c:;
  x[8] = (uint32_t)(0x3ULL);
  goto L_457420;
L_457414:;
  x[8] = (uint32_t)(0x2ULL);
  goto L_457420;
L_45741c:;
  x[8] = (uint32_t)(0x1ULL);
L_457420:;
  x[8] = x[19] + (x[8] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2892))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4572c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_457444;
  x[11] = 0ULL;
  goto L_4574d0;
L_457444:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_457458;
  x[11] = (uint32_t)(0x1ULL);
  goto L_4574d0;
L_457458:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_45746c;
  x[11] = (uint32_t)(0x2ULL);
  goto L_4574d0;
L_45746c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_457480;
  x[11] = (uint32_t)(0x3ULL);
  goto L_4574d0;
L_457480:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_457494;
  x[11] = (uint32_t)(0x4ULL);
  goto L_4574d0;
L_457494:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_4574ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x5ULL);
  goto L_4574d0;
L_4574ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0x6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[9]);
  x[11] = (!fz) ? (uint64_t)(x[8] + 1) : (uint64_t)x[8];
  x[12] = (fz) ? (uint64_t)x[14] : (uint64_t)(x[12]);
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  if ((((uint32_t)x[13] >> 1) & 1) != 0) goto L_4574f4;
L_4574d0:;
  x[8] = (uint32_t)((uint32_t)x[10] | 0x2ULL);
  x[9] = x[19] + (x[11] << 2);
  x[25] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[9] + (2892))), &t, 2); }
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_4574f4:;
  x[25] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_456924;
  goto L_45755c;
L_457504:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2878))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_45752c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0xff000000ULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2878))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x457f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage35MessageMain_MESP_NORMAL_setNextLineEbjPKh
L_45752c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (3))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_457554;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2656))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = x[8] & 0x3fULL;
  x[8] = x[19] + (x[8] << 5);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (616))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (14))), &t, 1); }
  goto L_45755c;
L_457554:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x458170UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage10MessageEndEv
L_45755c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4575f8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); v[12] = (u128)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_45759c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1288))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4575b4;
L_4575ac:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200ULL);
  goto L_4567f0;
L_4575b4:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee89cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor6IsPushEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4567f4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4575dc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_4575dc:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase24getOpeningSkipDialogFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4567f4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  goto L_4575ac;
L_4575f0:;
  x[0] = sp + (112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_4575f8:;
  abort();
  goto L_457614;
L_457614:;
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4566ac(0x4566acUL, (void *)&asm_4566ac);
