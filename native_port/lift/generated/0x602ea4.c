#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Draw_DamageStringsPv @ 0x502ea4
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

static lift_x01 asm_502ea4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (96))), 1); x[22] = (uint64_t)t; }
  x[19] = x[0];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (310))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f90UL)), 8); x[27] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  if (x[0] == 0) goto L_503394;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (306))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (308))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1996))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] >> 10));
  x[21] = (uint32_t)((uint32_t)x[12] - ((uint32_t)x[8] >> 2));
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (6478))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[10] | 0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f80fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture10setTPageIdEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  x[20] = x[9] + (1216);
  if ((uint32_t)x[22] == 0) goto L_5031d8;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4e00UL)), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  x[28] = x[19] + (72);
  x[21] = (uint32_t)(0xaULL);
  v[8] = (u128)(uint64_t)(0x3e000000ULL);
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 4); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0x912a56UL);
  goto L_502ff4;
L_502f70:;
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[3]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  v[3] = lift_fbits((float)((uint32_t)x[9]));
L_502f80:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 2);
  x[12] = (uint32_t)((uint32_t)x[12] << 2);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  x[10] = (uint32_t)((uint32_t)x[10] + (-512));
  v[1] = lift_fbits((lift_f32(v[9]) - lift_f32(v[1])));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[2] = x[8] + (1384);
  v[7] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[5] = (uint32_t)(0xffULL);
  x[1] = x[20];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (86))), &t, 1); }
L_502fdc:;
  x[8] = x[23] + x[25] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 1); x[8] = (uint64_t)t; }
L_502fe4:;
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[22] = (uint64_t)r; }
  x[28] = x[28] + (1);
  if (fz) goto L_5031bc;
L_502ff4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-24))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_503028;
  x[8] = 0x503010ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (x[10] << 2);
  switch (x[8]) { case 0x503010ULL: goto L_503010; case 0x503030ULL: goto L_503030; case 0x503050ULL: goto L_503050; case 0x50306cULL: goto L_50306c; case 0x503090ULL: goto L_503090; case 0x5030b0ULL: goto L_5030b0; default: abort(); }  // jump table
L_503010:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  if (fz) goto L_5030f8;
  x[9] = (uint32_t)(0ULL);
L_503028:;
  x[8] = (uint32_t)(0xbULL);
  goto L_503110;
L_503030:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  if (!fz) goto L_5030cc;
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-24))), &t, 1); }
  goto L_5030d0;
L_503050:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0xbULL);
  goto L_503114;
L_50306c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
  if (fz) goto L_503100;
  x[8] = (uint32_t)(0xbULL);
  x[10] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x3ULL);
  goto L_503114;
L_503090:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[28]), &t, 1); }
  if (!fz) goto L_5030dc;
  x[9] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-24))), &t, 1); }
  goto L_5030e0;
L_5030b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x5ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  x[8] = (uint32_t)(0xbULL);
  goto L_503114;
L_5030cc:;
  x[9] = (uint32_t)(0x1ULL);
L_5030d0:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_503110;
L_5030dc:;
  x[9] = (uint32_t)(0x4ULL);
L_5030e0:;
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint8_t)(uint32_t)x[10] << 1));
  x[11] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (11));
  x[10] = (uint32_t)((uint32_t)x[11] - ((uint64_t)(uint8_t)(uint32_t)x[10] << 3));
  goto L_503114;
L_5030f8:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_503104;
L_503100:;
  x[9] = (uint32_t)(0x4ULL);
L_503104:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[28]), &t, 1); }
  x[8] = (uint32_t)(0xbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-24))), &t, 1); }
L_503110:;
  x[10] = (uint32_t)(0x80ULL);
L_503114:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-48))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-32));
  x[25] = x[11] & 0xffULL;
  x[11] = x[25] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_5031b4;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_502fdc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (97))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (99))), 1); x[16] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[17] = x[23] + x[25] * x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (1))), 1); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[13]);
  x[16] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[16]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] << 1);
  x[14] = (uint32_t)((uint32_t)x[14] & 0xff00ULL);
  x[16] = (uint32_t)((uint32_t)x[16] >> 7);
  x[0] = (uint32_t)(0xbULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffULL) | (((uint32_t)x[13] >> 7) & 0xffULL));
  x[15] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[17] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[26] << 0));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xff0000ULL) | (((uint32_t)x[16] << 16) & 0xff0000ULL));
  v[2] = lift_fbits((float)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[4] = (uint32_t)((uint32_t)x[14] | 0x2000000ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  if ((fn != fv)) goto L_502f70;
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 3);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  goto L_502f80;
L_5031b4:;
  x[8] = (uint32_t)(0x6ULL);
  goto L_502fe4;
L_5031bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  goto L_5031e4;
L_5031d8:;
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[26]);
L_5031e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[21] << 16);
  x[9] = (uint32_t)((uint32_t)x[9] + (-6));
  x[15] = (uint32_t)((uint32_t)x[11] + (393216));
  x[11] = (uint32_t)((uint32_t)x[11] + (-851968));
  x[16] = x[12] + (32);
  x[13] = (uint32_t)(0x32000000ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[12] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[12] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[14] = (uint32_t)(0x8080ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (6));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x800000ULL);
  x[16] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[9] = x[9] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[12] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[12] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[12] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[12] + (24))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[15]);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[12] = (x[12] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[11] = (uint64_t)t; }
  x[12] = x[11] + (32);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[11] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[11] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[11] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[11] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[11] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[11] + (24))) + 4), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[21] = (uint64_t)t; }
  x[9] = x[21] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[20]), &t, 8); }
  if (!fz) goto L_503378;
  if ((uint32_t)x[22] == 0) goto L_503378;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5032fc;
  x[9] = 0ULL;
  x[8] = (uint32_t)(0ULL);
  goto L_503348;
L_5032fc:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910970UL)), 16); v[0] = (u128)t; }
  x[9] = x[22] & 0xf0ULL;
  x[10] = x[19] + (48);
  x[8] = (uint32_t)((uint32_t)x[9]);
  v[1] = ((u128)0x303030303030303ULL << 64) | 0x303030303030303ULL;
  v[2] = ((u128)0x808080808080808ULL << 64) | 0x808080808080808ULL;
  v[3] = ((u128)0x1010101010101010ULL << 64) | 0x1010101010101010ULL;
  x[11] = x[9];
L_503320:;
  { u128 a_ = v[0], r_ = 0; for (int i = 0; i < 16; ++i) { uint64_t e = (uint64_t)(a_ >> (8 * i)) & 0xffULL; uint64_t o = e << 1; r_ |= (u128)(o & 0xffULL) << (8 * i); } v[4] = r_; }  // shl
  v[4] = lift_vi(0, v[4], v[2], 8, 16);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[10] + (24))), &t, 16); }
  x[10] = x[10] + (16);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  v[0] = lift_vi(0, v[0], v[3], 8, 16);
  if (!fz) goto L_503320;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_503378;
L_503348:;
  x[10] = x[9] + x[19];
  x[9] = x[22] - x[9];
  x[10] = x[10] + (48);
  x[11] = (uint32_t)(0x3ULL);
L_503358:;
  x[12] = (uint32_t)((uint32_t)x[8] << 1);
  x[12] = (uint32_t)((uint32_t)x[12] + (8));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (24))), &t, 1); }
  x[10] = x[10] + (1);
  if (!fz) goto L_503358;
L_503378:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_503394;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_503394:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_502ea4(0x502ea4UL, (void *)&asm_502ea4);
