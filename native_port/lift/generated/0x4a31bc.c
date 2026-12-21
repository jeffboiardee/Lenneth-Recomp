#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);
// _ZN22CMenuCampAtomicConvert6ActionEv @ 0x3a31bc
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

static lift_x01 asm_3a31bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-592);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (120))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3a3200;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  x[20] = (uint32_t)((uint32_t)x[0]);
  goto L_3a3204;
L_3a3200:;
  x[20] = (uint32_t)(0xffffffffffffffffULL);
L_3a3204:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326be0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11basicActionEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3a3fd0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3a3fd0;
  x[8] = (uint32_t)((uint32_t)x[20] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a32d4;
  x[10] = 0x3a3244ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e50d4UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[21] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e50d4UL);
  switch (x[10]) { case 0x3a3244ULL: goto L_3a3244; case 0x3a32d4ULL: goto L_3a32d4; case 0x3a3388ULL: goto L_3a3388; case 0x3a33c4ULL: goto L_3a33c4; default: abort(); }  // jump table
L_3a3244:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (128))), &t, 4); }
  if (!fz) goto L_3a3fd0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3a373c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getMatPowerEv
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3a33ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3a33ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36289cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12diffMatPowerEi
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 4); x[1] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[9] = x[21] + (x[1] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-10))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(-(uint32_t)x[8]);
  x[20] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3602e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager7SetItemEiiib
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (140))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (140))) + 4), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  x[8] = x[21] + (x[1] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-10))), 1); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3602e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager7SetItemEiiib
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (162))), &t, 1); }
  goto L_3a3fd0;
L_3a32d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3a3fd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_3a32f8;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_3a32f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (120))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a3fd0;
  x[10] = 0x3a332cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e50dcUL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[27] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e50dcUL);
  switch (x[10]) { case 0x3a332cULL: goto L_3a332c; case 0x3a3748ULL: goto L_3a3748; case 0x3a3798ULL: goto L_3a3798; case 0x3a37c0ULL: goto L_3a37c0; case 0x3a3830ULL: goto L_3a3830; case 0x3a3fd0ULL: goto L_3a3fd0; default: abort(); }  // jump table
L_3a332c:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[20] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44480000ULL);
  x[11] = (uint32_t)(0x43c80000ULL);
  x[2] = (uint32_t)(0x2af8ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f30UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (120))), &t, 8); }
  goto L_3a3818;
L_3a3388:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3a3fd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getMatPowerEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[20] = (uint64_t)r; }
  x[20] = (uint32_t)x[20];
  if (fc) goto L_3a33e8;
L_3a33ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  x[8] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (128))), &t, 4); }
  goto L_3a3fd0;
L_3a33c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3a3fd0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (144))), &t, 4); }
  if ((!fz && fn == fv)) goto L_3a358c;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (144))), &t, 4); }
  goto L_3a3fd0;
L_3a33e8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (140))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[10] = (uint64_t)t; }
  x[11] = x[21] + (x[11] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (-10))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3a3730;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (148))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (144))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3a3b8c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  x[0] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (152))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (152))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[21] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[23] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x5ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3484;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a3484:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[21] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[23] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x6ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a34e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a34e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[21] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[23] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x7ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a353c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a353c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[19] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x920983UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[20] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  goto L_3a3720;
L_3a358c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8ddc00UL)), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (152))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getMatPowerEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[0] = (uint32_t)(0x2ULL);
  x[20] = (uint32_t)((!fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[21] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[23] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x5ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a361c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a361c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[21] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[23] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x6ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3678;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a3678:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[21] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[23] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x7ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a36d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a36d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[19] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x920983UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (272);
  x[1] = x[29] + (-120);
  x[20] = sp + (272);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x64ULL);
  x[2] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bcde4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog24setCustomSpriteSetStringEiiPKc
L_3a3720:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (272))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3fd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); x[0] = (uint64_t)t; }
  goto L_3a3fcc;
L_3a3730:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
L_3a373c:;
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (128))), &t, 4); }
  goto L_3a3fd0;
L_3a3748:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[20] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44480000ULL);
  x[11] = (uint32_t)(0x43c80000ULL);
  x[2] = (uint32_t)(0x2af8ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac49f8UL)), 8); x[8] = (uint64_t)t; }
  goto L_3a380c;
L_3a3798:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_3a37b0;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_3a37b0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (161))), &t, 1); }
  goto L_3a3fd0;
L_3a37c0:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[20] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44480000ULL);
  x[11] = (uint32_t)(0x43c80000ULL);
  x[2] = (uint32_t)(0x2af8ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5778UL)), 8); x[8] = (uint64_t)t; }
L_3a380c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (120))), &t, 8); }
  x[2] = (uint32_t)(0x8ULL);
L_3a3818:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3be0f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog25createLittleLine1OkButtonEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  goto L_3a3fd0;
L_3a3830:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getMatPowerEv
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (140))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (140))) + 4), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  x[26] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[20] = (uint32_t)((!fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (96))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a50UL)), 8); x[8] = (uint64_t)t; }
  x[21] = sp + (272);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[0] = x[21] + (128);
  x[9] = x[8] + (64);
  x[8] = x[8] + (24);
  x[23] = x[25] + (64);
  x[20] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[8];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (400))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (288))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (272))), &t, 16); }
  x[1] = x[20];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  v[0] = (u128)(uint64_t)(x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (544))), &t, 4); }
  x[8] = x[11] + (16);
  x[9] = x[25] + (24);
  x[10] = x[25] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[8] << 64);
  x[0] = x[21] + (32);
  x[24] = sp + (272);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (272))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (536))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (400))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (288))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (112))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (296))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (392))), &t, 4); }
  x[1] = sp + (200);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3948;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a3948:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_3a395c;
L_3a3950:;
  x[0] = sp + (248);
  x[1] = sp + (224);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_3a395c:;
  x[0] = sp + (272);
  x[1] = sp + (224);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_3a3a20;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3a3950;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3a39b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[20]), &t, 16); }
  goto L_3a3a14;
L_3a39b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (232))), 8); x[21] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3a4004;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3a39e0;
  x[8] = (uint32_t)((uint32_t)x[21] << 1);
  x[24] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 1); }
  x[24] = x[24] + (1);
  if (x[21] != 0) goto L_3a3a00;
  goto L_3a3a10;
L_3a39e0:;
  x[8] = x[21] + (16);
  x[25] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[25];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[25] | 0x1ULL;
  x[24] = x[0];
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((x[20] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[20] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
L_3a3a00:;
  x[0] = x[24];
  x[1] = x[23];
  x[2] = x[21];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3a3a10:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (x[21] << 0))), &t, 1); }
L_3a3a14:;
  x[8] = x[20] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (256))), &t, 8); }
  goto L_3a395c;
L_3a3a20:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[8] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a3ab4;
  x[21] = x[8] + (-3);
  x[20] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_3a3a78;
L_3a3a50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (200))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (200))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (256))), &t, 8); }
L_3a3a70:;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  if (fc) goto L_3a3ab4;
L_3a3a78:;
  x[0] = sp + (200);
  x[1] = x[20];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3a3a50;
  x[0] = sp + (248);
  x[1] = sp + (200);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3a70;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  if (!fc) goto L_3a3a78;
L_3a3ab4:;
  x[0] = (uint32_t)(0x2f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[1] = (uint64_t)t; }
  x[23] = x[0];
  x[8] = (uint32_t)(0x44200000ULL);
  x[9] = (uint32_t)(0x43b40000ULL);
  x[10] = (uint32_t)(0x44090000ULL);
  x[11] = (uint32_t)(0x43a00000ULL);
  x[2] = (uint32_t)(0x2af8ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bbfd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogC1EPN7cocos2d4NodeEffffjbP24CommonDialogTextDispBasei
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (136))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (136))) + 4), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[19] + (120))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (108))), &t, 4); }
  if (!fc) goto L_3a3b94;
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[27] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (140))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_3a400c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[21] = x[0];
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3a3c10;
  x[28] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3a3c1c;
L_3a3b5c:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_3a3c38;
  x[11] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3a3c44;
L_3a3b74:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (88))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3a3c60;
  x[8] = x[9] + (1);
  goto L_3a3c64;
L_3a3b8c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (144))), &t, 4); }
  goto L_3a3fd0;
L_3a3b94:;
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[21] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (140))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_3a4014;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] * x[11];
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3a3c24;
  x[27] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3a3c30;
L_3a3bdc:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_3a3c4c;
  x[11] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3a3c58;
L_3a3bf4:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (96))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3a3ddc;
  x[8] = x[9] + (1);
  goto L_3a3de0;
L_3a3c10:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[28] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a3b5c;
L_3a3c1c:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3a3c24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a3bdc;
L_3a3c30:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3a3c38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a3b74;
L_3a3c44:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3a3c4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3a3bf4;
L_3a3c58:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3a3c60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[8] = (uint64_t)t; }
L_3a3c64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (200);
  x[1] = x[29] + (-120);
  x[25] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[3] = (uint64_t)t; }
  x[10] = x[25] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[26] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (76))), &t, 4); }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (176);
  x[1] = x[29] + (-120);
  x[25] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[3] = (uint64_t)t; }
  x[10] = x[25] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[20] = x[28];
  x[24] = x[21];
  x[21] = x[27];
  x[27] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (152);
  x[1] = x[29] + (-120);
  x[25] = sp + (152);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[9] = (uint64_t)t; }
  x[10] = x[25] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[25] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[3] = (uint64_t)t; }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x920983UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (128);
  x[1] = x[29] + (-120);
  x[28] = sp + (128);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (128))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[9] = (uint64_t)t; }
  x[10] = x[28] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[6] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (56))), &t, 4); }
  x[9] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[3] = x[21];
  x[4] = x[24];
  x[5] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c6e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog13createAtomWinEiiPKcS1_S1_S1_S1_S1_S1_S1_S1_iiii
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (128))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3edc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3ee4;
L_3a3db8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3eec;
L_3a3dc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3a3ef4;
  goto L_3a3efc;
L_3a3ddc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[8] = (uint64_t)t; }
L_3a3de0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (200);
  x[1] = x[29] + (-120);
  x[25] = sp + (200);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); x[3] = (uint64_t)t; }
  x[10] = x[25] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[25] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (176);
  x[1] = x[29] + (-120);
  x[28] = sp + (176);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (192))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[3] = (uint64_t)t; }
  x[10] = x[28] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[28] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[0] = x[29] + (-120);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3a4284
  x[0] = sp + (152);
  x[1] = x[29] + (-120);
  x[26] = sp + (152);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[9] = (uint64_t)t; }
  x[10] = x[26] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (56))), &t, 4); }
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (48))), &t, 4); }
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[6] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[3] = x[21];
  x[4] = x[20];
  x[5] = x[27];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x8e7b10UL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e7b10UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3c6e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog13createAtomWinEiiPKcS1_S1_S1_S1_S1_S1_S1_S1_iiii
L_3a3edc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (152))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3a3db8;
L_3a3ee4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (176))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3a3dc8;
L_3a3eec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (200))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3efc;
L_3a3ef4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a3efc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog4openEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (360))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (272))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (400))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (296))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_3a3f4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (376))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a3f4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (296))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a3f7c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a3f7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_3a3fd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3a3fc4;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3a3fb0;
L_3a3f9c:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_3a3fbc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3a3f9c;
L_3a3fb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_3a3f9c;
L_3a3fbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[0] = (uint64_t)t; }
  goto L_3a3fc8;
L_3a3fc4:;
  x[0] = x[19];
L_3a3fc8:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (256))), &t, 8); }
L_3a3fcc:;
  lift_delete((void *)x[0]);
L_3a3fd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3a4000;
  sp = sp + (592);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_3a4000:;
  abort();
L_3a4004:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_3a400c:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3a4014:;
  x[0] = sp + (248);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
  goto L_3a4184;
L_3a411c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3a422c;
  goto L_3a4270;
L_3a4184:;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (256))), &t, 8); }
  goto L_3a41b0;
L_3a41b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (360))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (272))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (400))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (296))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_3a41f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (376))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3a41f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (296))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[0] = (uint64_t)t; }
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3a411c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_3a4270;
L_3a422c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3a4278;
  x[21] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3a4258;
L_3a4244:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[21];
  if (fz) goto L_3a4264;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3a4244;
L_3a4258:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_3a4244;
L_3a4264:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (248))), 8); x[0] = (uint64_t)t; }
L_3a4268:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (256))), &t, 8); }
  lift_delete((void *)x[0]);
L_3a4270:;
  x[0] = x[19];
  abort();
L_3a4278:;
  x[0] = x[20];
  goto L_3a4268;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3a31bc(0x3a31bcUL, (void *)&asm_3a31bc);
