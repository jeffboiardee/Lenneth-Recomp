#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN12CSoundDriver18SendMusicWaveDeleyEPhjP11CPSCallbackj @ 0x4c81f4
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

static lift_x01 asm_4c81f4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  if (x[0] == 0) goto L_4c879c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (128))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[4]);
  x[22] = x[3];
  x[21] = x[0];
  if ((uint32_t)x[8] != 0) goto L_4c8240;
  x[0] = x[21] + (56);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c7f70UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12PspHsdAt3Buf7releaseEv
L_4c8240:;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (128))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c93acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18pspAt3CreateHandlej
  x[26] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x4c801cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_4c801c
  x[23] = x[21] + (88);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c7f70UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12PspHsdAt3Buf7releaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (144))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (152))), 4); x[3] = (uint64_t)t; }
  x[0] = x[21] + (56);
  x[1] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c80b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12PspHsdAt3Buf5setupEiPKvj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (172))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x62ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4c87cc;
  x[13] = 0x4c82b4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9109aeUL) + (x[8] << 1))), 2); x[10] = (uint64_t)t; }
  x[13] = x[13] + (x[10] << 2);
  x[11] = (uint32_t)(0x6ULL);
  x[27] = (uint32_t)(0x2ULL);
  x[12] = (uint32_t)(0x5ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[8]);
  switch (x[13]) { case 0x4c82b4ULL: goto L_4c82b4; case 0x4c82c0ULL: goto L_4c82c0; case 0x4c82ccULL: goto L_4c82cc; case 0x4c82d8ULL: goto L_4c82d8; case 0x4c82e4ULL: goto L_4c82e4; case 0x4c82f0ULL: goto L_4c82f0; case 0x4c82fcULL: goto L_4c82fc; case 0x4c8308ULL: goto L_4c8308; case 0x4c8314ULL: goto L_4c8314; case 0x4c8320ULL: goto L_4c8320; case 0x4c832cULL: goto L_4c832c; case 0x4c8338ULL: goto L_4c8338; case 0x4c8344ULL: goto L_4c8344; case 0x4c8350ULL: goto L_4c8350; case 0x4c835cULL: goto L_4c835c; case 0x4c8368ULL: goto L_4c8368; case 0x4c8374ULL: goto L_4c8374; case 0x4c8380ULL: goto L_4c8380; case 0x4c838cULL: goto L_4c838c; case 0x4c8398ULL: goto L_4c8398; case 0x4c83a4ULL: goto L_4c83a4; case 0x4c83b0ULL: goto L_4c83b0; case 0x4c83bcULL: goto L_4c83bc; case 0x4c83c8ULL: goto L_4c83c8; case 0x4c83d4ULL: goto L_4c83d4; case 0x4c83dcULL: goto L_4c83dc; case 0x4c83e4ULL: goto L_4c83e4; case 0x4c83e8ULL: goto L_4c83e8; case 0x4c83f8ULL: goto L_4c83f8; case 0x4c8404ULL: goto L_4c8404; case 0x4c8410ULL: goto L_4c8410; case 0x4c841cULL: goto L_4c841c; case 0x4c8428ULL: goto L_4c8428; case 0x4c8434ULL: goto L_4c8434; case 0x4c843cULL: goto L_4c843c; case 0x4c8444ULL: goto L_4c8444; case 0x4c8450ULL: goto L_4c8450; case 0x4c845cULL: goto L_4c845c; case 0x4c8468ULL: goto L_4c8468; case 0x4c8474ULL: goto L_4c8474; case 0x4c8480ULL: goto L_4c8480; case 0x4c848cULL: goto L_4c848c; case 0x4c8498ULL: goto L_4c8498; case 0x4c84a4ULL: goto L_4c84a4; case 0x4c84b0ULL: goto L_4c84b0; case 0x4c84bcULL: goto L_4c84bc; case 0x4c84c8ULL: goto L_4c84c8; case 0x4c84d4ULL: goto L_4c84d4; case 0x4c84dcULL: goto L_4c84dc; case 0x4c87ccULL: goto L_4c87cc; default: abort(); }  // jump table
L_4c82b4:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2ULL);
  goto L_4c84dc;
L_4c82c0:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2cULL);
  goto L_4c84dc;
L_4c82cc:;
  x[27] = (uint32_t)(0x1ULL);
  x[12] = (uint32_t)(0x24ULL);
  goto L_4c843c;
L_4c82d8:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x27ULL);
  goto L_4c84dc;
L_4c82e4:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x28ULL);
  goto L_4c84dc;
L_4c82f0:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x5ULL);
  goto L_4c84dc;
L_4c82fc:;
  x[27] = (uint32_t)(0x1ULL);
  x[12] = (uint32_t)(0xaULL);
  goto L_4c843c;
L_4c8308:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0xcULL);
  goto L_4c84dc;
L_4c8314:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0xdULL);
  goto L_4c84dc;
L_4c8320:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0xeULL);
  goto L_4c84dc;
L_4c832c:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x13ULL);
  goto L_4c84dc;
L_4c8338:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x14ULL);
  goto L_4c84dc;
L_4c8344:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x16ULL);
  goto L_4c84dc;
L_4c8350:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x17ULL);
  goto L_4c84dc;
L_4c835c:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x18ULL);
  goto L_4c84dc;
L_4c8368:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1aULL);
  goto L_4c84dc;
L_4c8374:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1dULL);
  goto L_4c84dc;
L_4c8380:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1eULL);
  goto L_4c84dc;
L_4c838c:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x20ULL);
  goto L_4c84dc;
L_4c8398:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x22ULL);
  goto L_4c84dc;
L_4c83a4:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x29ULL);
  goto L_4c84dc;
L_4c83b0:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2dULL);
  goto L_4c84dc;
L_4c83bc:;
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x3ULL);
  goto L_4c84dc;
L_4c83c8:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x4ULL);
  goto L_4c84dc;
L_4c83d4:;
  x[11] = (uint32_t)(0x7ULL);
  goto L_4c83e8;
L_4c83dc:;
  x[11] = (uint32_t)(0x8ULL);
  goto L_4c83e8;
L_4c83e4:;
  x[11] = (uint32_t)(0x9ULL);
L_4c83e8:;
  x[27] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (72))), &t, 2); }
  x[24] = (uint32_t)(0xffffffffffffffffULL);
  goto L_4c85a4;
L_4c83f8:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0xfULL);
  goto L_4c84dc;
L_4c8404:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x10ULL);
  goto L_4c84dc;
L_4c8410:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x11ULL);
  goto L_4c84dc;
L_4c841c:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x12ULL);
  goto L_4c84dc;
L_4c8428:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x15ULL);
  goto L_4c84dc;
L_4c8434:;
  x[27] = (uint32_t)(0x2ULL);
  x[12] = (uint32_t)(0x18ULL);
L_4c843c:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (72))), &t, 2); }
  goto L_4c84f8;
L_4c8444:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1fULL);
  goto L_4c84dc;
L_4c8450:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x23ULL);
  goto L_4c84dc;
L_4c845c:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x26ULL);
  goto L_4c84dc;
L_4c8468:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2aULL);
  goto L_4c84dc;
L_4c8474:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2bULL);
  goto L_4c84dc;
L_4c8480:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2eULL);
  goto L_4c84dc;
L_4c848c:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x2fULL);
  goto L_4c84dc;
L_4c8498:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x31ULL);
  goto L_4c84dc;
L_4c84a4:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1bULL);
  goto L_4c84dc;
L_4c84b0:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1cULL);
  goto L_4c84dc;
L_4c84bc:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x21ULL);
  goto L_4c84dc;
L_4c84c8:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x24ULL);
  goto L_4c84dc;
L_4c84d4:;
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x30ULL);
L_4c84dc:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (72))), &t, 2); }
L_4c84e0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
L_4c84e8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (72))), &t, 2); }
  if ((fz || fn != fv)) goto L_4c854c;
L_4c84f8:;
  x[1] = (uint32_t)((uint32_t)x[8] + (1));
  x[2] = sp + (48);
  x[0] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (48))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f775cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CPKManager_loadFileID
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c8558;
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c93acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18pspAt3CreateHandlej
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[2] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[3] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c80b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12PspHsdAt3Buf5setupEiPKvj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (764))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15pspAt3SetVolumeiii
  goto L_4c855c;
L_4c854c:;
  x[27] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0xffffffffffffffffULL);
  goto L_4c85a4;
L_4c8558:;
  x[24] = (uint32_t)(0xffffffffffffffffULL);
L_4c855c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15LazyFreeManager8instanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4c85a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[10] = x[0] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c8590;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[11] = x[11] + (8);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  goto L_4c85a0;
L_4c8590:;
  x[8] = (uint32_t)(0x18ULL);
  x[0] = x[0] + x[9] * x[8];
  x[1] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
L_4c85a0:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (48))), &t, 8); }
L_4c85a4:;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (24))), &t, 8); }
  if ((fn == fv)) goto L_4c85c8;
  x[8] = (uint32_t)(0x2ULL);
  goto L_4c8618;
L_4c85c8:;
  x[19] = 0ULL;
  x[25] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[27];
  x[23] = sp + (48);
  x[20] = sp + (24);
L_4c85d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (172))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[2] = x[23];
  x[8] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[8] + (2));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f775cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CPKManager_loadFileID
  x[8] = x[19] + (1);
  x[9] = x[19] + (2);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (x[19] << 2))), &t, 4); }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (8);
  x[19] = x[8];
  if ((fn != fv)) goto L_4c85d8;
  x[8] = x[8] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4c8658;
L_4c8618:;
  x[11] = (uint32_t)(0x7ULL);
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[20] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[10] = sp + (48);
  x[19] = x[9] + (-2);
  x[8] = x[20] << 3;
  x[0] = x[10] + (x[19] << 3);
  x[2] = x[8] + (8);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[8] = sp + (24);
  x[9] = x[20] << 2;
  x[0] = x[8] + (x[19] << 2);
  x[2] = x[9] + (4);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
L_4c8658:;
  x[27] = 0ULL;
  x[28] = sp + (48);
  x[19] = sp + (24);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (x[27] << 3))), 8); x[23] = (uint64_t)t; }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc506a0UL);
  if (x[23] != 0) goto L_4c8688;
L_4c8674:;
  x[27] = x[27] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c86b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (x[27] << 3))), 8); x[23] = (uint64_t)t; }
  if (x[23] == 0) goto L_4c8674;
L_4c8688:;
  x[22] = x[27] << 2;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (x[22] << 0))), 4); x[25] = (uint64_t)(int64_t)t; }
  x[0] = x[25];
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  x[1] = x[23];
  x[2] = x[25];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (x[27] << 3))), &t, 8); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[20] + x[22];
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[8] + (48))), &t, 4); }
  goto L_4c8674;
L_4c86b4:;
  x[25] = 0ULL;
  x[23] = sp + (48);
  x[27] = sp + (24);
  x[28] = (uint32_t)(0x18ULL);
  goto L_4c86e8;
L_4c86c8:;
  x[0] = x[0] + x[10] * x[28];
  x[1] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
L_4c86d4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[23]), &t, 8); }
L_4c86d8:;
  x[25] = x[25] + (4);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x18ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (8);
  if (fz) goto L_4c8728;
L_4c86e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[25] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4c86d8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15LazyFreeManager8instanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4c86d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[10] = (uint64_t)t; }
  x[9] = x[0] + x[10] * x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (8)), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c86c8;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[11] = x[11] + (8);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  goto L_4c86d4;
L_4c8728:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (764))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[26]);
  x[2] = (uint32_t)((uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c9690UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15pspAt3SetVolumeiii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910988UL)), 8); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910990UL)), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x8000ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (80))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (112))), &t, 8); }
  v[0] = ((u128)0x7f0000007fULL << 64) | 0x7f0000007fULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (176))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50700UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc50700UL)) + 16), &t, 16); }
  v[0] = ((u128)0x4000000040ULL << 64) | 0x4000000040ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50720UL)), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[21] + (120))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (136))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc50700UL);
  if (x[0] == 0) goto L_4c8798;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_4c8798:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[20] = (uint64_t)t; }
L_4c879c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c8968;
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
L_4c87cc:;
  x[12] = (uint32_t)((uint32_t)x[8] + (-100));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x43ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0ULL);
  if ((fc && !fz)) goto L_4c84e0;
  x[14] = 0x4c843cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x910a74UL) + (x[12] << 1))), 2); x[15] = (uint64_t)t; }
  x[14] = x[14] + (x[15] << 2);
  x[10] = (uint32_t)(0x33ULL);
  x[11] = (uint32_t)(0x34ULL);
  x[27] = (uint32_t)(0x7ULL);
  x[12] = (uint32_t)(0x31ULL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x910a74UL);
  switch (x[14]) { case 0x4c843cULL: goto L_4c843c; case 0x4c84e0ULL: goto L_4c84e0; case 0x4c8804ULL: goto L_4c8804; case 0x4c8810ULL: goto L_4c8810; case 0x4c881cULL: goto L_4c881c; case 0x4c8828ULL: goto L_4c8828; case 0x4c8834ULL: goto L_4c8834; case 0x4c8840ULL: goto L_4c8840; case 0x4c884cULL: goto L_4c884c; case 0x4c8858ULL: goto L_4c8858; case 0x4c8864ULL: goto L_4c8864; case 0x4c8870ULL: goto L_4c8870; case 0x4c887cULL: goto L_4c887c; case 0x4c8888ULL: goto L_4c8888; case 0x4c8894ULL: goto L_4c8894; case 0x4c88a0ULL: goto L_4c88a0; case 0x4c88acULL: goto L_4c88ac; case 0x4c88b8ULL: goto L_4c88b8; case 0x4c88c4ULL: goto L_4c88c4; case 0x4c88d0ULL: goto L_4c88d0; case 0x4c88dcULL: goto L_4c88dc; case 0x4c88e8ULL: goto L_4c88e8; case 0x4c88f4ULL: goto L_4c88f4; case 0x4c8900ULL: goto L_4c8900; case 0x4c890cULL: goto L_4c890c; case 0x4c8918ULL: goto L_4c8918; case 0x4c8924ULL: goto L_4c8924; case 0x4c8930ULL: goto L_4c8930; case 0x4c893cULL: goto L_4c893c; case 0x4c8948ULL: goto L_4c8948; case 0x4c8950ULL: goto L_4c8950; case 0x4c895cULL: goto L_4c895c; default: abort(); }  // jump table
L_4c8804:;
  x[27] = (uint32_t)(0x2ULL);
  x[12] = (uint32_t)(0x32ULL);
  goto L_4c843c;
L_4c8810:;
  x[10] = (uint32_t)(0x34ULL);
  x[11] = (uint32_t)(0x35ULL);
  goto L_4c8950;
L_4c881c:;
  x[10] = (uint32_t)(0x35ULL);
  x[11] = (uint32_t)(0x36ULL);
  goto L_4c8950;
L_4c8828:;
  x[10] = (uint32_t)(0x36ULL);
  x[11] = (uint32_t)(0x37ULL);
  goto L_4c8950;
L_4c8834:;
  x[10] = (uint32_t)(0x37ULL);
  x[11] = (uint32_t)(0x38ULL);
  goto L_4c8950;
L_4c8840:;
  x[10] = (uint32_t)(0x38ULL);
  x[11] = (uint32_t)(0x39ULL);
  goto L_4c8950;
L_4c884c:;
  x[10] = (uint32_t)(0x39ULL);
  x[11] = (uint32_t)(0x3aULL);
  goto L_4c8950;
L_4c8858:;
  x[10] = (uint32_t)(0x3aULL);
  x[11] = (uint32_t)(0x3bULL);
  goto L_4c8950;
L_4c8864:;
  x[10] = (uint32_t)(0x3bULL);
  x[11] = (uint32_t)(0x3cULL);
  goto L_4c8950;
L_4c8870:;
  x[10] = (uint32_t)(0x3cULL);
  x[11] = (uint32_t)(0x3dULL);
  goto L_4c8950;
L_4c887c:;
  x[10] = (uint32_t)(0x3dULL);
  x[11] = (uint32_t)(0x3eULL);
  goto L_4c8950;
L_4c8888:;
  x[10] = (uint32_t)(0x3eULL);
  x[11] = (uint32_t)(0x3fULL);
  goto L_4c8950;
L_4c8894:;
  x[10] = (uint32_t)(0x3fULL);
  x[11] = (uint32_t)(0x40ULL);
  goto L_4c8950;
L_4c88a0:;
  x[10] = (uint32_t)(0x40ULL);
  x[11] = (uint32_t)(0x41ULL);
  goto L_4c8950;
L_4c88ac:;
  x[10] = (uint32_t)(0x41ULL);
  x[11] = (uint32_t)(0x42ULL);
  goto L_4c8950;
L_4c88b8:;
  x[10] = (uint32_t)(0x44ULL);
  x[11] = (uint32_t)(0x45ULL);
  goto L_4c8950;
L_4c88c4:;
  x[10] = (uint32_t)(0x45ULL);
  x[11] = (uint32_t)(0x46ULL);
  goto L_4c8950;
L_4c88d0:;
  x[10] = (uint32_t)(0x46ULL);
  x[11] = (uint32_t)(0x47ULL);
  goto L_4c8950;
L_4c88dc:;
  x[10] = (uint32_t)(0x47ULL);
  x[11] = (uint32_t)(0x48ULL);
  goto L_4c8950;
L_4c88e8:;
  x[10] = (uint32_t)(0x48ULL);
  x[11] = (uint32_t)(0x49ULL);
  goto L_4c8950;
L_4c88f4:;
  x[10] = (uint32_t)(0x49ULL);
  x[11] = (uint32_t)(0x4aULL);
  goto L_4c8950;
L_4c8900:;
  x[10] = (uint32_t)(0x4aULL);
  x[11] = (uint32_t)(0x4bULL);
  goto L_4c8950;
L_4c890c:;
  x[10] = (uint32_t)(0x4bULL);
  x[11] = (uint32_t)(0x4cULL);
  goto L_4c8950;
L_4c8918:;
  x[10] = (uint32_t)(0x4cULL);
  x[11] = (uint32_t)(0x4dULL);
  goto L_4c8950;
L_4c8924:;
  x[10] = (uint32_t)(0x4dULL);
  x[11] = (uint32_t)(0x4eULL);
  goto L_4c8950;
L_4c8930:;
  x[10] = (uint32_t)(0x4eULL);
  x[11] = (uint32_t)(0x4fULL);
  goto L_4c8950;
L_4c893c:;
  x[10] = (uint32_t)(0x4fULL);
  x[11] = (uint32_t)(0x50ULL);
  goto L_4c8950;
L_4c8948:;
  x[10] = (uint32_t)(0x50ULL);
  x[11] = (uint32_t)(0x51ULL);
L_4c8950:;
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (72))), &t, 2); }
  goto L_4c84e8;
L_4c895c:;
  x[27] = (uint32_t)(0x4ULL);
  x[12] = (uint32_t)(0x51ULL);
  goto L_4c843c;
L_4c8968:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4c81f4(0x4c81f4UL, (void *)&asm_4c81f4);
