#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Set_PersonDataPvi @ 0x549090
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

static lift_x01 asm_549090(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 8) & 1) != 0) goto L_5490b0;
  x[8] = x[9] + (x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  goto L_549240;
L_5490b0:;
  x[8] = x[9] + (x[11] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x74ULL);
  x[11] = x[11] * x[12];
  x[9] = (uint32_t)((uint32_t)x[9] | 0x800ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1892))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2090))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1894))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2092))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2094))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1928))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2287))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1940))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2297))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1929))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2288))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1941))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2298))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1930))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2289))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1942))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2299))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1931))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2290))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1943))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2300))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1932))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2291))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1872))), 1); x[12] = (uint64_t)t; }
  x[12] = x[12] & 0x7ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ad0UL) + (x[12] << 1))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2302))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1878))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2314))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1933))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2292))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1873))), 1); x[12] = (uint64_t)t; }
  x[12] = x[12] & 0x7ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ad0UL) + (x[12] << 1))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2304))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1879))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2316))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1934))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2293))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1874))), 1); x[12] = (uint64_t)t; }
  x[12] = x[12] & 0x7ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ad0UL) + (x[12] << 1))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (2306))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1880))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2318))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1935))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2294))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1875))), 1); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0x7ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ad0UL) + (x[11] << 1))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2308))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1881))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2320))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1936))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2295))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1876))), 1); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0x7ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ad0UL) + (x[11] << 1))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2310))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1882))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2322))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1937))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2296))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1877))), 1); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0x7ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914ad0UL) + (x[11] << 1))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2312))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1883))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2324))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1938))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2326))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1939))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2327))), &t, 1); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0x914ad0UL);
L_549240:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (416))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (417))), &t, 1); }
  if ((((uint32_t)x[1] >> 8) & 1) == 0) goto L_54925c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (424))), &t, 1); }
L_54925c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (426))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (18))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (432))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (20))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (434))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (588))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (22))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (589))), &t, 1); }
  if ((((uint32_t)x[1] >> 8) & 1) == 0) goto L_5492a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (421))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x74ULL);
  x[9] = x[9] + x[11] * x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1904))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_5492a4;
  x[9] = (uint32_t)((uint32_t)x[10] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (589))), &t, 1); }
L_5492a4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 2); x[9] = (uint64_t)t; }
  x[10] = x[8] + (440);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2124))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2126))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2127))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2128))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2129))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (26))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2134))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2136))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2137))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2132))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (15))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2133))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1992))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1994))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (28))), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[10] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[10] + (16))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 4); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (48))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (480))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (464))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (44))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (68))), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (84))), 4); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (48))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[10] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[10] + (64))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (104))), 4); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (88))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (528))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (512))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (92))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (108))), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (124))), 4); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (96))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[10] + (112))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[10] + (112))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 4); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (128))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (576))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (560))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (140))), &t, 4); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_549090(0x549090UL, (void *)&asm_549090);
