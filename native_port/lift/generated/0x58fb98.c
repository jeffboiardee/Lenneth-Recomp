#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x48fb98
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

static lift_x01 asm_48fb98(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[0] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1284))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x278ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48fbe8;
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xc9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fce4;
  x[11] = 0x48fbe0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90495cUL) + (x[10] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[9] = 0ULL;
  switch (x[11]) { case 0x48fbe0ULL: goto L_48fbe0; case 0x48fcfcULL: goto L_48fcfc; case 0x48fd20ULL: goto L_48fd20; case 0x48fd48ULL: goto L_48fd48; case 0x48fd50ULL: goto L_48fd50; case 0x48fd58ULL: goto L_48fd58; case 0x48fd88ULL: goto L_48fd88; case 0x48fda0ULL: goto L_48fda0; case 0x48fda8ULL: goto L_48fda8; case 0x48fdb0ULL: goto L_48fdb0; case 0x48fdb8ULL: goto L_48fdb8; case 0x48fdc0ULL: goto L_48fdc0; case 0x48fdd4ULL: goto L_48fdd4; case 0x48fddcULL: goto L_48fddc; case 0x48fde4ULL: goto L_48fde4; case 0x48fdecULL: goto L_48fdec; case 0x48fe00ULL: goto L_48fe00; case 0x48fe08ULL: goto L_48fe08; case 0x48fe10ULL: goto L_48fe10; case 0x48fe18ULL: goto L_48fe18; case 0x48fe34ULL: goto L_48fe34; case 0x48fe90ULL: goto L_48fe90; case 0x48fea0ULL: goto L_48fea0; default: abort(); }  // jump table
L_48fbe0:;
  x[9] = (uint32_t)(0x16ULL);
  goto L_48fe90;
L_48fbe8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x308ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48fc2c;
  x[10] = (uint32_t)((uint32_t)x[9] + (-777));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x42ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fc58;
  x[11] = 0x48fc14ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904a65UL) + (x[10] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904a65UL);
  switch (x[11]) { case 0x48fc14ULL: goto L_48fc14; case 0x48fc84ULL: goto L_48fc84; case 0x48fcf4ULL: goto L_48fcf4; case 0x48fea0ULL: goto L_48fea0; default: abort(); }  // jump table
L_48fc14:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fcc4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1cULL);
  goto L_48fe90;
L_48fc2c:;
  x[9] = (uint32_t)((uint32_t)x[9] + (-633));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fea0;
  x[11] = 0x48fc50ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904a26UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904a26UL);
  switch (x[11]) { case 0x48fc50ULL: goto L_48fc50; case 0x48fc9cULL: goto L_48fc9c; case 0x48fcb4ULL: goto L_48fcb4; case 0x48fcbcULL: goto L_48fcbc; case 0x48fea0ULL: goto L_48fea0; default: abort(); }  // jump table
L_48fc50:;
  x[9] = (uint32_t)(0x17ULL);
  goto L_48fe90;
L_48fc58:;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1052));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x17ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fcd4;
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[8] & 31));
  x[10] = (uint32_t)(0x101ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_48fcd4;
  x[9] = (uint32_t)(0x15ULL);
  goto L_48fe90;
L_48fc84:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fccc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1aULL);
  goto L_48fe90;
L_48fc9c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe3c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1eULL);
  goto L_48fe90;
L_48fcb4:;
  x[9] = (uint32_t)(0x9ULL);
  goto L_48fe90;
L_48fcbc:;
  x[9] = (uint32_t)(0xaULL);
  goto L_48fe90;
L_48fcc4:;
  x[9] = (uint32_t)(0x1bULL);
  goto L_48fe90;
L_48fccc:;
  x[9] = (uint32_t)(0x19ULL);
  goto L_48fe90;
L_48fcd4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fea0;
  x[9] = (uint32_t)(0x7ULL);
  goto L_48fe90;
L_48fce4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x172ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fea0;
  x[9] = (uint32_t)(0x11ULL);
  goto L_48fe90;
L_48fcf4:;
  x[9] = (uint32_t)(0x18ULL);
  goto L_48fe90;
L_48fcfc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe44;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x110ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x24ULL);
  goto L_48fe90;
L_48fd20:;
  if ((uint32_t)x[8] == 0) goto L_48fe6c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe74;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x108ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x25ULL);
  goto L_48fe90;
L_48fd48:;
  x[9] = (uint32_t)(0xfULL);
  goto L_48fe90;
L_48fd50:;
  x[9] = (uint32_t)(0xeULL);
  goto L_48fe90;
L_48fd58:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = 0ULL;
  if ((fc && !fz)) goto L_48fe90;
  x[8] = (uint32_t)((uint32_t)x[8]);
  x[11] = 0x48fd80ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904aa8UL) + (x[8] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904aa8UL);
  switch (x[11]) { case 0x48fd80ULL: goto L_48fd80; case 0x48fe7cULL: goto L_48fe7c; case 0x48fe84ULL: goto L_48fe84; case 0x48fe8cULL: goto L_48fe8c; case 0x48fe90ULL: goto L_48fe90; default: abort(); }  // jump table
L_48fd80:;
  x[9] = (uint32_t)(0x2bULL);
  goto L_48fe90;
L_48fd88:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe4c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x16ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x29ULL);
  goto L_48fe90;
L_48fda0:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_48fe90;
L_48fda8:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_48fe90;
L_48fdb0:;
  x[9] = (uint32_t)(0x10ULL);
  goto L_48fe90;
L_48fdb8:;
  x[9] = (uint32_t)(0xdULL);
  goto L_48fe90;
L_48fdc0:;
  if ((uint32_t)x[8] == 0) goto L_48fe54;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1fULL);
  goto L_48fe90;
L_48fdd4:;
  x[9] = (uint32_t)(0x5ULL);
  goto L_48fe90;
L_48fddc:;
  x[9] = (uint32_t)(0xcULL);
  goto L_48fe90;
L_48fde4:;
  x[9] = (uint32_t)(0x2cULL);
  goto L_48fe90;
L_48fdec:;
  if ((uint32_t)x[8] == 0) goto L_48fe5c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0xbULL);
  goto L_48fe90;
L_48fe00:;
  x[9] = (uint32_t)(0x27ULL);
  goto L_48fe90;
L_48fe08:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_48fe90;
L_48fe10:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_48fe90;
L_48fe18:;
  if ((uint32_t)x[8] == 0) goto L_48fe64;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x13ULL);
  goto L_48fe90;
L_48fe2c:;
  x[0] = 0ULL;
  return lift_x01{x[0], x[1]};
L_48fe34:;
  x[9] = (uint32_t)(0x14ULL);
  goto L_48fe90;
L_48fe3c:;
  x[9] = (uint32_t)(0x1dULL);
  goto L_48fe90;
L_48fe44:;
  x[9] = (uint32_t)(0x22ULL);
  goto L_48fe90;
L_48fe4c:;
  x[9] = (uint32_t)(0x21ULL);
  goto L_48fe90;
L_48fe54:;
  x[9] = (uint32_t)(0x12ULL);
  goto L_48fe90;
L_48fe5c:;
  x[9] = (uint32_t)(0x6ULL);
  goto L_48fe90;
L_48fe64:;
  x[9] = (uint32_t)(0x8ULL);
  goto L_48fe90;
L_48fe6c:;
  x[9] = (uint32_t)(0x26ULL);
  goto L_48fe90;
L_48fe74:;
  x[9] = (uint32_t)(0x23ULL);
  goto L_48fe90;
L_48fe7c:;
  x[9] = (uint32_t)(0x20ULL);
  goto L_48fe90;
L_48fe84:;
  x[9] = (uint32_t)(0x28ULL);
  goto L_48fe90;
L_48fe8c:;
  x[9] = (uint32_t)(0x2aULL);
L_48fe90:;
  x[8] = (uint32_t)(0x14ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x904abaUL) + x[9] * x[8];
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904abaUL);
L_48fea0:;
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_48fb98(0x48fb98UL, (void *)&asm_48fb98);
