#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19PVRTDecompressPVRTCPKviiPvb @ 0x7689b8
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

static lift_x01 asm_7689b8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 8), &t, 8); }
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  sp = sp + (-1552);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((sp + (216))), &t, 8); }
  x[10] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x8ULL);
  x[21] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[29] + (-160))), &t, 8); }
  x[10] = (uint32_t)(((uint32_t)x[21]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[21]) : 0);
  x[11] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[2] + (3));
  x[3] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[2]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  x[19] = (uint32_t)((uint32_t)x[4]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[4] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (28))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1520))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1504))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1488))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1472))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1456))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1440))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1424))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1408))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1392))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1376))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1360))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1344))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1328))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1312))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1296))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1280))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1264))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1248))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1232))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1152))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1136))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1088))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1072))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1056))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (1040))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (1008))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (1008))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (976))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (976))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (944))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (944))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (912))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (912))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (880))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (880))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (848))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (848))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (816))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (816))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (784))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (784))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (752))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (752))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (720))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (720))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (688))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (688))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (656))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (656))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (624))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (624))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (592))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (592))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (560))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (560))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (528))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (528))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (512))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((sp + (20))) + 4), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (448))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (448))) + 16), &t, 16); }
  if ((fn != fv)) goto L_7694e4;
  x[10] = (uint32_t)((uint32_t)x[21] >> 1);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (196))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[10] = (uint64_t)t; }
  x[22] = sp + (320);
  x[11] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b10UL)), 8); v[0] = (u128)t; }
  x[12] = x[22] + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (192))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (160))), &t, 8); }
  x[12] = x[22] + (64);
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b40UL)), 16); v[3] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (188))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[4] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b20UL)), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b28UL)), 8); v[2] = (u128)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (152))), &t, 8); }
  x[12] = x[22] + (96);
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b50UL)), 16); v[4] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b30UL)), 8); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b18UL)), 8); v[6] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x945b08UL)), 8); v[7] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[19] & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[10]);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (144))), &t, 8); }
  x[12] = x[22] + (16);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (184))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (176))), &t, 8); }
  x[10] = (uint32_t)(0x3ULL);
  x[11] = (uint32_t)(0x7ULL);
  x[5] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[3]));
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (136))), &t, 8); }
  x[12] = x[22] + (48);
  { uint32_t r = (uint32_t)((uint32_t)x[19]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[25] = sp + (512);
  x[24] = sp + (1024);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (128))), &t, 8); }
  x[12] = x[22] + (80);
  x[10] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  v[11] = lift_vi(1, 0, v[0], 32, 2);
  v[0] = lift_vi(1, 0, v[3], 32, 4);
  x[27] = x[21] << 2;
  v[8] = ((u128)0x0ULL << 64) | 0x1e0000001eULL;
  v[10] = ((u128)0x0ULL << 64) | 0x1f0000001fULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (120))), &t, 8); }
  x[12] = x[22] + (112);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (108))), &t, 4); }
  x[10] = x[25] + (16);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (104))), &t, 4); }
  x[8] = x[24] + (16);
  v[12] = lift_vi(1, 0, v[1], 32, 2);
  v[13] = lift_vi(1, 0, v[2], 32, 2);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  v[0] = lift_vi(1, 0, v[4], 32, 4);
  v[14] = lift_vi(1, 0, v[5], 32, 2);
  v[15] = lift_vi(1, 0, v[6], 32, 2);
  v[9] = lift_vi(1, 0, v[7], 32, 2);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (252))), &t, 4); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (88))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (88))) + 8), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((sp + (200))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((sp + (200))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (208))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((sp + (172))), &t, 4); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (280))), &t, 8); }
  x[15] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  x[17] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x945000UL);
  goto L_768c5c;
L_768c44:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (252))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (252))), &t, 4); }
  if (fz) goto L_7694e4;
L_768c5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_768c44;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (252))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[12] = (uint64_t)t; }
  x[26] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[13] >> 1);
  x[9] = (uint32_t)((uint32_t)x[13] + (-2));
  x[10] = (uint32_t)((uint32_t)x[13] & 0x3ULL);
  x[11] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[12]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x4ULL) | (((uint32_t)x[8] << 2) & 0x4ULL));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((uint32_t)x[11] + (3));
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x4ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[10] + (-1));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (240))), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[1] + (1));
  x[2] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (236))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (228))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((sp + (228))) + 4), &t, 4); }
  goto L_768d90;
L_768cd0:;
  x[8] = x[24] + (x[13] << 6);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b70UL) + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
L_768cec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (304))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (288))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (308))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (292))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (312))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (296))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] << 3));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (228))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[10] << 3));
  x[12] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[15] << 3));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (216))), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (316))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (300))), 4); x[16] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[26]);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] >> 3);
  x[13] = x[11] | 0x1ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (x[11] << 0))), &t, 1); }
  x[8] = x[11] | 0x2ULL;
  x[10] = (uint32_t)((uint32_t)x[10] >> 3);
  x[12] = (uint32_t)((uint32_t)x[12] >> 3);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[14]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[15] + (x[13] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (x[8] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[14] << 3));
  x[26] = x[26] + (1);
  x[9] = (uint32_t)((uint32_t)x[9] >> 3);
  x[11] = x[11] | 0x3ULL;
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL));
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (x[11] << 0))), &t, 1); }
  if (fz) goto L_768c44;
L_768d90:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (188))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[21]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[21]) : 0);
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[1]));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[11]);
  if (!fc) goto L_768e00;
  x[12] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x1ULL);
L_768dcc:;
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[1]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[15] = (uint32_t)((uint32_t)x[13] << 1);
  x[16] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[13]));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((uint32_t)x[14] << 1);
  x[11] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[11]);
  x[15] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[15]));
  x[13] = (uint32_t)((uint32_t)x[13] << 2);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  if (!fc) goto L_768dcc;
  goto L_768e08;
L_768e00:;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
L_768e08:;
  x[10] = (uint32_t)((uint32_t)x[10] >> ((uint32_t)x[12] & 31));
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  x[12] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[12] & 31));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[11]);
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[1]));
  x[11] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (480))), &t, 8); }
  if (!fc) goto L_768e74;
  x[12] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x1ULL);
L_768e40:;
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[1]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[15] = (uint32_t)((uint32_t)x[13] << 1);
  x[16] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[13]));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((uint32_t)x[14] << 1);
  x[11] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[11]);
  x[15] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[15]));
  x[13] = (uint32_t)((uint32_t)x[13] << 2);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  if (!fc) goto L_768e40;
  goto L_768e7c;
L_768e74:;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
L_768e7c:;
  x[10] = (uint32_t)((uint32_t)x[10] >> ((uint32_t)x[12] & 31));
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  x[12] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[12] & 31));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[11]);
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[2]));
  x[11] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (488))), &t, 8); }
  if (!fc) goto L_768ee8;
  x[12] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x1ULL);
L_768eb4:;
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[15] = (uint32_t)((uint32_t)x[13] << 1);
  x[16] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[13]));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((uint32_t)x[14] << 1);
  x[11] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[11]);
  x[15] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[15]));
  x[13] = (uint32_t)((uint32_t)x[13] << 2);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  if (!fc) goto L_768eb4;
  goto L_768ef0;
L_768ee8:;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
L_768ef0:;
  x[9] = (uint32_t)((uint32_t)x[10] >> ((uint32_t)x[12] & 31));
  x[10] = (uint32_t)((uint32_t)x[12] << 1);
  x[10] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[10] & 31));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[2]));
  x[10] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (496))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (256))), &t, 8); }
  if (!fc) goto L_768f60;
  x[10] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0x1ULL);
  x[13] = (uint32_t)(0x1ULL);
L_768f2c:;
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((uint32_t)x[12] << 1);
  x[15] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[12]));
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((uint32_t)x[13] << 1);
  x[11] = (uint32_t)((uint32_t)x[15] | (uint32_t)x[11]);
  x[14] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[14]));
  x[12] = (uint32_t)((uint32_t)x[12] << 2);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[14]);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  if (!fc) goto L_768f2c;
  goto L_768f68;
L_768f60:;
  x[11] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
L_768f68:;
  x[8] = (uint32_t)((uint32_t)x[9] >> ((uint32_t)x[10] & 31));
  x[9] = (uint32_t)((uint32_t)x[10] << 1);
  x[8] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[9] & 31));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  x[8] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 3);
  x[0] = sp + (448);
  x[1] = sp + (480);
  x[2] = (uint32_t)(0x20ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (504))), &t, 8); }
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  if ((uint32_t)x[0] == 0) goto L_76932c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[0] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 16), 16); v[5] = (u128)t; }
  x[8] = 0ULL;
  x[9] = 0ULL;
  v[3] = ((u128)0x0ULL << 64) | 0x300000003ULL;
  v[4] = ((u128)0x300000003ULL << 64) | 0x300000003ULL;
  goto L_768fcc;
L_768fb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (264))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (264))) + 8), 8); x[17] = (uint64_t)t; }
  x[8] = x[8] + (1);
  x[9] = x[9] + (4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + (256);
  x[17] = x[17] + (256);
  if (fz) goto L_769324;
L_768fcc:;
  x[12] = 0ULL;
  x[13] = 0ULL;
  x[14] = x[9] | 0x1ULL;
  x[15] = x[9] | 0x2ULL;
  x[16] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (264))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(((sp + (264))) + 8), &t, 8); }
  goto L_769120;
L_768fe8:;
  x[10] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  x[20] = x[24] + x[28];
  x[23] = (uint32_t)(((uint32_t)x[1] >> 2) & 0x3ULL);
  x[11] = x[5] | 0x8ULL;
  x[25] = (uint32_t)((uint32_t)x[19]);
  x[19] = x[5] + (16);
  x[22] = x[21];
  x[21] = (uint32_t)(((uint32_t)x[1] >> 4) & 0x3ULL);
  x[27] = x[5] + (24);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (x[5] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (x[11] << 0))), &t, 4); }
  x[23] = sp + (1024);
  x[10] = (uint32_t)(((uint32_t)x[1] >> 8) & 0x3ULL);
  x[23] = x[23] + x[30];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (x[19] << 0))), &t, 4); }
  x[21] = x[5] | 0x4ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[20] + (x[27] << 0))), &t, 4); }
  x[20] = (uint32_t)(((uint32_t)x[1] >> 10) & 0x3ULL);
  x[26] = x[5] | 0xcULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (x[21] << 0))), &t, 4); }
  x[10] = (uint32_t)(((uint32_t)x[1] >> 12) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[23] + (x[26] << 0))), &t, 4); }
  x[20] = x[5] + (20);
  x[6] = x[13] + (7);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (x[20] << 0))), &t, 4); }
  x[10] = (uint32_t)(((uint32_t)x[1] >> 14) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (x[6] << 2))), &t, 4); }
  x[23] = sp + (1024);
  x[10] = (uint32_t)(((uint32_t)x[1] >> 16) & 0x3ULL);
  x[23] = x[23] + x[7];
  x[24] = sp + (512);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (x[5] << 0))), &t, 4); }
  x[10] = (uint32_t)(((uint32_t)x[1] >> 18) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (x[11] << 0))), &t, 4); }
  x[10] = x[24] + x[28];
  x[28] = (uint32_t)(((uint32_t)x[1] >> 20) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (x[19] << 0))), &t, 4); }
  x[28] = (uint32_t)(((uint32_t)x[1] >> 22) & 0x3ULL);
  x[11] = x[24] + x[30];
  x[7] = x[24] + x[7];
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (x[27] << 0))), &t, 4); }
  x[23] = x[24] + x[3];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (x[5] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (x[19] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (x[5] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (x[19] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[7] + (x[5] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[7] + (x[19] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (x[5] << 0))), &t, 16); }
  x[5] = x[23] + x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (280))), 8); x[27] = (uint64_t)t; }
  x[24] = sp + (1024);
  x[28] = (uint32_t)(((uint32_t)x[1] >> 24) & 0x3ULL);
  x[10] = x[24] + x[3];
  x[11] = (uint32_t)(((uint32_t)x[1] >> 26) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[10] + (x[21] << 0))), &t, 4); }
  x[21] = x[22];
  x[22] = sp + (320);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (x[26] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[23] + (x[19] << 0))), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[25]);
  x[25] = sp + (512);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[10] + (x[20] << 0))), &t, 4); }
  x[4] = (uint32_t)((uint32_t)x[2]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[23] + (x[20] << 0))), &t, 4); }
L_7690ec:;
  x[10] = (uint32_t)((uint32_t)x[1] >> 30);
  x[11] = x[25] + x[3];
  x[1] = x[6] << 2;
  x[3] = x[24] + x[3];
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(x[5]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[11] + (x[1] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[3] + (x[1] << 0))), &t, 4); }
L_769108:;
  x[12] = x[12] + (1);
  x[13] = x[13] + x[21];
  x[0] = x[0] + x[27];
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[17] + x[27];
  if (fz) goto L_768fb0;
L_769120:;
  x[10] = sp + (480);
  x[1] = x[10] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[12] << 3))), 8); x[1] = (uint64_t)t; }
  x[2] = x[22] + (x[8] << 6);
  x[4] = x[2] + (x[12] << 5);
  x[2] = x[4] + (8);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 4); x[6] = (uint64_t)t; }
  { uint64_t e = (uint32_t)((uint32_t)x[6]); v[0] = lift_vsplat(e, 2); }
  if ((((uint32_t)x[6] >> 15) & 1) != 0) goto L_769174;
  v[1] = lift_vi(8, v[0], v[11], 32, 2);
  v[1] = (v[1] & v[8]) & (u128)0xffffffffffffffffULL;
  x[5] = (uint32_t)((uint32_t)x[6] << 1);
  v[2] = lift_vshift(v[1], 1, 32, 2, 4);  // ushr
  x[7] = (uint32_t)((uint32_t)x[6] >> 11);
  x[3] = (uint32_t)((uint32_t)x[5] & 0x1cULL);
  v[1] = (v[2] | v[1]) & (u128)0xffffffffffffffffULL;
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0x3ULL) | (((uint32_t)x[5] >> 3) & 0x3ULL));
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(x[4]), &t, 8); }
  x[4] = (uint32_t)((uint32_t)x[7] & 0xeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(x[2]), &t, 4); }
  goto L_769190;
L_769174:;
  v[1] = lift_vi(8, v[0], v[9], 32, 2);
  x[3] = (uint32_t)((uint32_t)x[6] & 0x1eULL);
  v[1] = (v[1] & v[10]) & (u128)0xffffffffffffffffULL;
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0x1ULL) | (((uint32_t)x[6] >> 4) & 0x1ULL));
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(x[4]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(x[2]), &t, 4); }
  x[4] = (uint32_t)(0xfULL);
L_769190:;
  x[5] = x[22] + (x[8] << 6);
  x[5] = x[5] + (x[12] << 5);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[5] + (12))), &t, 4); }
  if ((((uint32_t)x[6] >> 31) & 1) != 0) goto L_7691cc;
  v[0] = lift_vi(8, v[0], v[12], 32, 2);
  v[0] = (v[0] & v[8]) & (u128)0xffffffffffffffffULL;
  x[4] = (uint32_t)((uint32_t)x[6] >> 16);
  x[5] = (uint32_t)((uint32_t)x[6] >> 27);
  v[1] = lift_vshift(v[0], 1, 32, 2, 4);  // ushr
  x[3] = (uint32_t)((uint32_t)x[3] | (uint64_t)(uint32_t)((uint32_t)x[3] >> 4));
  x[4] = (uint32_t)(((uint32_t)x[4] & 0xfULL) << 1);
  v[0] = (v[1] | v[0]) & (u128)0xffffffffffffffffULL;
  x[7] = (uint32_t)((uint32_t)x[5] & 0xeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(x[2]), &t, 4); }
  goto L_7691dc;
L_7691cc:;
  v[0] = lift_vi(8, v[0], v[15], 32, 2);
  x[4] = (uint32_t)(((uint32_t)x[6] >> 16) & 0x1fULL);
  v[0] = (v[0] & v[10]) & (u128)0xffffffffffffffffULL;
  x[7] = (uint32_t)(0xfULL);
L_7691dc:;
  x[26] = x[22] + (x[8] << 6);
  x[26] = x[26] + (x[12] << 5);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[26] + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[26] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((x[26] + (24))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[6] & 0x1ULL);
  x[3] = x[16] << 6;
  x[28] = x[9] << 6;
  x[5] = x[13] << 2;
  x[30] = x[14] << 6;
  x[7] = x[15] << 6;
  { uint64_t e = (uint32_t)((uint32_t)x[2]); v[0] = lift_vsplat(e, 4); }
  x[26] = (uint32_t)(((uint32_t)x[1] >> 6) & 0x3ULL);
  x[4] = (uint32_t)(((uint32_t)x[1] >> 28) & 0x3ULL);
  if ((((uint32_t)x[6] >> 0) & 1) == 0) goto L_76921c;
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_768fe8;
L_76921c:;
  if ((((uint32_t)x[19] >> 0) & 1) == 0) goto L_769294;
  x[2] = 0ULL;
L_769224:;
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 63)) >> 63));
  x[4] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 62)) >> 63));
  x[3] = x[17] + x[2];
  x[5] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 61)) >> 63));
  x[7] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 60)) >> 63));
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ULL);
  x[4] = (uint32_t)((uint32_t)x[4] & 0x3ULL);
  x[6] = x[0] + x[2];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[3] + (-16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[3] + (-16))) + 4), &t, 4); }
  x[4] = (uint32_t)((uint32_t)x[5] & 0x3ULL);
  x[5] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  x[20] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 59)) >> 63));
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[6] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[6] + (-16))) + 16), &t, 16); }
  x[6] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 58)) >> 63));
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 57)) >> 63));
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[3] + (-8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(((x[3] + (-8))) + 4), &t, 4); }
  x[4] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 56)) >> 63));
  x[2] = x[2] + (64);
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  x[5] = (uint32_t)((uint32_t)x[20] & 0x3ULL);
  x[6] = (uint32_t)((uint32_t)x[6] & 0x3ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ULL);
  x[4] = (uint32_t)((uint32_t)x[4] & 0x3ULL);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x100ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[3]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[3]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[3] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[3] + (8))) + 4), &t, 4); }
  if (!fz) goto L_769224;
  goto L_769108;
L_769294:;
  x[6] = x[25] + x[28];
  x[20] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  x[28] = x[24] + x[28];
  { uint64_t e = (uint32_t)((uint32_t)x[1]); v[1] = lift_vsplat(e, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[28] + (x[5] << 0))), &t, 4); }
  x[20] = x[25] + x[30];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[6] + (x[5] << 0))), &t, 16); }
  x[6] = x[25] + x[7];
  v[2] = lift_vi(8, v[1], v[13], 32, 2);
  x[23] = x[5] | 0x4ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (x[5] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[6] + (x[5] << 0))), &t, 16); }
  { uint64_t e = (uint32_t)((uint32_t)x[1]); v[0] = lift_vsplat(e, 4); }
  v[2] = (v[2] & v[3]) & (u128)0xffffffffffffffffULL;
  x[20] = x[25] + x[3];
  x[10] = x[5] | 0x8ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[28] + (x[23] << 0))), &t, 8); }
  v[2] = lift_vi(8, v[0], v[5], 32, 4);
  v[0] = lift_vi(8, v[0], v[6], 32, 4);
  v[1] = lift_vi(8, v[1], v[14], 32, 2);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (x[5] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (x[23] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (x[10] << 0))), &t, 4); }
  x[6] = x[13] | 0x3ULL;
  x[20] = x[24] + x[30];
  x[7] = x[24] + x[7];
  x[23] = x[24] + x[3];
  v[2] = (v[2] & v[4]);
  v[0] = (v[0] & v[4]);
  v[1] = (v[1] & v[3]) & (u128)0xffffffffffffffffULL;
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[28] + (x[6] << 2))), &t, 4); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[20] + (x[5] << 0))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[7] + (x[5] << 0))), &t, 16); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (x[5] << 0))), &t, 8); }
  x[5] = x[23] + x[10];
  goto L_7690ec;
L_769324:;
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (480))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (480))) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (448))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (448))) + 16), &t, 16); }
L_76932c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (184))), 4); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (256))), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (252))), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 0), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 8), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[3] = (uint64_t)t; }
  x[0] = sp + (320);
  x[7] = sp + (304);
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x76955cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_76955c
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[2] = (uint64_t)t; }
  x[7] = sp + (288);
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x76955cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_76955c
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 4), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (240))), 8); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[26]);
  x[9] = (uint32_t)((uint32_t)x[10] & (uint64_t)(uint32_t)((uint32_t)x[26] << 1));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] ^ (uint32_t)x[10]);
  x[8] = x[25] + (x[13] << 6);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_7693d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 0), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 4), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (172))), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 0), 4); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 4), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[19] >> 0) & 1) == 0) goto L_768cd0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (252))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] ^ (uint32_t)x[26]);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_7693fc;
  x[8] = x[24] + (x[13] << 6);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  goto L_7693f4;
L_7693d0:;
  x[8] = x[24] + (x[13] << 6);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 0), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 4), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (172))), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 0), 4); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (232))) + 4), 4); x[1] = (uint64_t)t; }
L_7693f4:;
  x[8] = (uint32_t)(0ULL);
  goto L_768cec;
L_7693fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_769478;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[9] << 2;
  x[8] = (uint32_t)(0ULL);
  if (!fz) goto L_7694a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[12] = (uint64_t)t; }
  x[13] = x[24] + (x[13] << 6);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { int32_t t = 0; memcpy(&t, (const void *)((x[13] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[11] = x[24] + (x[11] << 6);
  x[12] = x[24] + (x[12] << 6);
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 4); x[11] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[10] << 0))), 4); x[12] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + x[13];
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (-4))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[11] << 2))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[12] << 2))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[10] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[9] << 2))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (2));
  x[9] = (uint32_t)((uint32_t)x[9] + (5));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[13] = (uint64_t)&LIFT_DATA_AT(0x945b60UL);
  goto L_768cec;
L_769478:;
  x[10] = x[24] + (x[13] << 6);
  x[11] = (uint32_t)((uint32_t)x[9] + (1));
  x[9] = x[10] + (x[9] << 2);
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 2))), 4); x[10] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[10] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[9] << 2))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x945b60UL);
  goto L_7694c8;
L_7694a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[11] = (uint64_t)t; }
  x[9] = x[24] + (x[9] << 6);
  x[11] = x[24] + (x[11] << 6);
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 4); x[9] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[9] << 2))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x945b60UL) + (x[10] << 2))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x945b60UL);
L_7694c8:;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1));
  x[11] = (uint32_t)((uint32_t)x[9] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9] + 1));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  goto L_768cec;
L_7694e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_76953c;
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  sp = sp + (1552);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[14] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_76953c:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
extern "C" int PVRTDecompressPVRTC(void *param_1,int param_2,int param_3,void *param_4,bool param_5)
{
  return (int)asm_7689b8((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)(uintptr_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_7689b8(0x7689b8UL, (void *)&asm_7689b8);
