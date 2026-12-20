#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap8DispChPeEv @ 0x4cd970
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

static lift_x01 asm_4cd970(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cf1d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10GetChapterEv
  if ((uint32_t)x[0] == 0) goto L_4cdce8;
  x[8] = (uint32_t)(0x40a8ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (x[8] << 0))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (511));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4cdce8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[11] = (uint32_t)(0x38a8ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 22) & 0x1ffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfe00ULL);
  x[21] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 57));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[10] + x[11];
  if (!fz) goto L_4cdbd0;
  x[8] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xd20000ULL);
  x[1] = sp + (12);
  x[2] = (uint32_t)(0x2dULL);
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d25d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SysGrpDisp2EPmPKN8xpLibgte7DVECTOREi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (50));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cf1d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10GetChapterEv
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = sp + (16);
  x[22] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ce414UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4ce414
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (80))), &t, 16); }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[0] = lift_vshift(v[0], 0, 32, 2, 12);  // shl
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (128))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (52))), &t, 8); }
  goto L_4cda6c;
L_4cda60:;
  x[8] = (uint32_t)((uint32_t)x[8] + (36864));
  x[22] = x[22] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
L_4cda6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cda60;
  if ((uint32_t)x[2] == 0) goto L_4cda90;
  x[1] = sp + (48);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d22f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10SysGrpDispEPmPKNS_6OBJECTEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  goto L_4cda60;
L_4cda90:;
  x[8] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xde0000ULL);
  x[1] = sp + (12);
  x[2] = (uint32_t)(0x2eULL);
  x[0] = x[19];
  x[22] = sp + (16);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d25d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SysGrpDisp2EPmPKN8xpLibgte7DVECTOREi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (50));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cf1f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap9GetPeriodEv
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ce414UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4ce414
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (80))), &t, 16); }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[0] = lift_vshift(v[0], 0, 32, 2, 12);  // shl
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (128))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (52))), &t, 8); }
  goto L_4cdb0c;
L_4cdb00:;
  x[8] = (uint32_t)((uint32_t)x[8] + (36864));
  x[22] = x[22] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
L_4cdb0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cdb00;
  if ((uint32_t)x[2] == 0) goto L_4cdb30;
  x[1] = sp + (48);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d22f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10SysGrpDispEPmPKNS_6OBJECTEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  goto L_4cdb00;
L_4cdb30:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[1] = sp + (12);
  x[2] = (uint32_t)(0x2fULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  x[22] = sp + (16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d25d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SysGrpDisp2EPmPKN8xpLibgte7DVECTOREi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cf220UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12GetPeriodMaxEv
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ce414UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4ce414
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (80))), &t, 16); }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[0] = lift_vshift(v[0], 0, 32, 2, 12);  // shl
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (128))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (52))), &t, 8); }
  goto L_4cdbac;
L_4cdba0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (36864));
  x[22] = x[22] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
L_4cdbac:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cdba0;
  if ((uint32_t)x[2] == 0) goto L_4cdbd0;
  x[1] = sp + (48);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d22f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10SysGrpDispEPmPKNS_6OBJECTEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  goto L_4cdba0;
L_4cdbd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)((uint32_t)x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)(0xeaULL);
  x[13] = (uint32_t)(0x6ULL);
  x[16] = (uint32_t)(0x64ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[21]);
  x[11] = (uint32_t)((uint32_t)x[11] ^ 0xffffff80ULL);
  x[14] = x[14] + x[15];
  x[15] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[14] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (17))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (22))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[12] = (uint64_t)t; }
  x[15] = x[14];
  x[15] = (x[15] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  x[12] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[14]), &t, 8); }
  x[12] = (uint32_t)(0xdeULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[19]), &t, 8); }
  x[15] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[14] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (41))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (46))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (34))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (35))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  x[12] = x[14];
  x[11] = (uint32_t)(0x1ULL);
  x[13] = x[10] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[12] + (24)), &t, 8); }
  x[12] = x[12] + (24);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35e8UL)), 8); x[13] = (uint64_t)t; }
  x[15] = x[12];
  x[15] = (x[15] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[14] + (48)), &t, 8); }
  x[14] = x[14] + (48);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x310ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & 0x1ULL) << 4);
  x[10] = (uint32_t)((uint32_t)x[10] ^ (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  x[11] = x[10] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[14]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[9] = x[12] - x[9];
  x[9] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
L_4cdce8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4cdd0c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_4cdd0c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4cd970(0x4cd970UL, (void *)&asm_4cd970);
