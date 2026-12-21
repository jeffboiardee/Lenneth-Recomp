#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15Action_MainLoopv @ 0x537708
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

static lift_x01 asm_537708(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_537788;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (1864))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_53779c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1880))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (1864))), &t, 4); }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_539720;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_539720;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1880))), &t, 1); }
  goto L_5377b8;
L_537788:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (1864))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1880))), &t, 1); }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_5377a4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (1864))), &t, 4); }
  goto L_5377b8;
L_53779c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1880))), &t, 1); }
  goto L_5377b8;
L_5377a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (1864))), &t, 4); }
  if (!fc) goto L_539720;
  x[9] = (uint32_t)(0xfffffffffffffed4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (1864))), &t, 4); }
L_5377b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (8))), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] + (-13));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5377e0;
  x[9] = (uint32_t)(0x1f38ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5377e0;
  x[9] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2500))), &t, 4); }
L_5377e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_537804;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_537804:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46ab18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15GetControllDatav
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_537828;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52750UL)), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52750UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_537828:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xa1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10FClearOTagPmi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Setup_WorldMatrixv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3b14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_WorldWidthv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3c38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Get_WorldWidthCurrentv
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x539c14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17BattlePhageManagei
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b22ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537b54;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537b54;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537b54;
  x[9] = (uint32_t)(0x19c8ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53788c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6942))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_537b54;
L_53788c:;
  x[10] = (uint32_t)(0xc01ULL);
  x[11] = (uint32_t)(0x12ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[23] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (346))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6948))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc527c4UL)), 4); x[8] = (uint64_t)t; }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52798UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52790UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52788UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc527a0UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x914000UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_537a24;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  x[8] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[8]; unsigned r_ = (4); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_537a18;
  x[10] = 0x537914ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914680UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914680UL);
  switch (x[10]) { case 0x537914ULL: goto L_537914; case 0x537950ULL: goto L_537950; case 0x53798cULL: goto L_53798c; case 0x5379c8ULL: goto L_5379c8; case 0x537a18ULL: goto L_537a18; default: abort(); }  // jump table
L_537914:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (2120))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537a18;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537a18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc5279cUL);
  goto L_537a00;
L_537950:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (2096))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537a18;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537a18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52784UL);
  goto L_537a00;
L_53798c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (2104))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537a18;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537a18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc5278cUL);
  goto L_537a00;
L_5379c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (2112))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537a18;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537a18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52794UL);
L_537a00:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52798UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x914000UL);
L_537a18:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1988))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1988))), &t, 4); }
L_537a24:;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_537b54;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  x[8] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[8]; unsigned r_ = (4); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_537b48;
  x[10] = 0x537a58ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914688UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914688UL);
  switch (x[10]) { case 0x537a58ULL: goto L_537a58; case 0x537a94ULL: goto L_537a94; case 0x537ad0ULL: goto L_537ad0; case 0x537b0cULL: goto L_537b0c; case 0x537b48ULL: goto L_537b48; default: abort(); }  // jump table
L_537a58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (2120))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537b48;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc5279cUL);
  goto L_537b44;
L_537a94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (2096))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537b48;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52784UL);
  goto L_537b44;
L_537ad0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (2104))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537b48;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc5278cUL);
  goto L_537b44;
L_537b0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (2112))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_537b48;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_537b48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1552))), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[1] = x[19];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[19] + (32);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52794UL);
L_537b44:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
L_537b48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1988))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1988))), &t, 4); }
L_537b54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x19c8ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6944))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[8] + x[10];
  if (!fz) goto L_537b84;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6942))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_537ba0;
  goto L_537b90;
L_537b84:;
  x[10] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6942))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_537ba0;
L_537b90:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
L_537ba0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[11] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[11] == 0) goto L_537be4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (346))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[12]);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_537be8;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5383f8;
L_537bc8:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537c00;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (347))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_537c00;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (347))), &t, 1); }
  goto L_537c00;
L_537be4:;
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_5383ec;
L_537be8:;
  x[10] = (uint32_t)(0x2ULL);
  x[11] = (uint32_t)(0x12ULL);
  x[12] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (346))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6948))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (347))), &t, 1); }
L_537c00:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6948))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_537c10;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6948))), &t, 2); }
L_537c10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6944))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6942))), &t, 2); }
  if ((!fz && fn == fv)) goto L_537c3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (1216);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f5f10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29TargetCursolControlSmartPhonePm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_537c3c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6922))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0fULL);
  x[9] = x[8] + x[9];
  if ((uint32_t)x[10] == 0) goto L_537c54;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6922))), &t, 2); }
L_537c54:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_537c64;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_538418;
L_537c64:;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x539c14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17BattlePhageManagei
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6920))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_537c80;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6920))), &t, 2); }
L_537c80:;
  x[9] = (uint32_t)(0x1b26ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537ca8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2560))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_537ca8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e6434UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18BattleMenu_Controlv
L_537ca8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53af48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Camera_Controlv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53b69cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Camera_Control2v
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53bc34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Camera_ControlSubv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e38a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18DrawBackGround_Mapv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b34ULL);
  x[10] = (uint32_t)(0x1b31ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[8] + x[10];
  if (!fz) goto L_537ce4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (3))), &t, 1); }
  goto L_53956c;
L_537ce4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537dd0;
  x[10] = 0ULL;
  goto L_537d08;
L_537cf8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_537dd0;
L_537d08:;
  x[11] = x[8] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (1728))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (192))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (226))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (229))), 1); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_537d30;
  x[13] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (226))), &t, 1); }
L_537d30:;
  x[13] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13] + (8)), 4); x[15] = (uint64_t)t; }
  x[13] = x[13] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[16] = (uint64_t)t; }
  x[12] = x[12] + x[15];
  x[17] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537d64;
L_537d54:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[14] = (uint32_t)x[14];
  x[12] = x[12] + x[15];
  if (!fz) goto L_537d54;
L_537d64:;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (200))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (231))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0xc6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (228))), &t, 1); }
  if (!fc) goto L_537d84;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (3))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (231))), &t, 1); }
L_537d84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (3))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (230))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (278))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (280))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (9))), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_537cf8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (18))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (800))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (802))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 1); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (804))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (5))), 1); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (806))), &t, 2); }
  goto L_537cf8;
L_537dd0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537ebc;
  x[10] = 0ULL;
  goto L_537df4;
L_537de4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_537ebc;
L_537df4:;
  x[11] = x[8] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (1760))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (192))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (226))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (229))), 1); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_537e1c;
  x[13] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (226))), &t, 1); }
L_537e1c:;
  x[13] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13] + (8)), 4); x[15] = (uint64_t)t; }
  x[13] = x[13] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[16] = (uint64_t)t; }
  x[12] = x[12] + x[15];
  x[17] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537e50;
L_537e40:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[14] = (uint32_t)x[14];
  x[12] = x[12] + x[15];
  if (!fz) goto L_537e40;
L_537e50:;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (200))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (231))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0xc6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (228))), &t, 1); }
  if (!fc) goto L_537e70;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (3))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (231))), &t, 1); }
L_537e70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (3))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (230))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (278))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (280))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (9))), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_537de4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (18))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (800))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (802))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 1); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (804))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (5))), 1); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (806))), &t, 2); }
  goto L_537de4;
L_537ebc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537fa0;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53c764UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16DrawValkyriePolyii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5a08UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537f40;
  x[20] = 0ULL;
  goto L_537f04;
L_537ef4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_537f40;
L_537f04:;
  x[9] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1728))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_537ef4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2198))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537ef4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537ef4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6834))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  goto L_537ef4;
L_537f40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537fa0;
  x[20] = 0ULL;
  goto L_537f64;
L_537f54:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_537fa0;
L_537f64:;
  x[9] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_537f54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2198))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537f54;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537f54;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6834))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  goto L_537f54;
L_537fa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x5750ULL);
  x[20] = 0ULL;
  x[22] = (uint32_t)(0x1b31ULL);
  x[19] = x[9] + x[10];
  x[23] = (uint32_t)(0x1bc7ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537fe0;
  goto L_537fd8;
L_537fc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (-176);
  x[20] = x[20] + (-1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_537fe0;
L_537fd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) == 0) goto L_538004;
L_537fe0:;
  x[8] = x[8] + x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_538004;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_538004;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_538004:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x7fULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537fc4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518a74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Draw_Juelv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2568))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_538024;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51cec4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z22BattleScenario_Contorlv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_538024:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_538f3c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53d894UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17DrawStatusWindow3v
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538058;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538058:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x321c58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase24SetHitPointGaugeDispTypeEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b31ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_538ed0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0bULL);
  x[9] = x[8] + x[9];
  if (x[10] != 0) goto L_5380c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_5380c8;
  x[10] = (uint32_t)(0x19feULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 5) & 1) != 0) goto L_5380c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5380c8;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (3))), &t, 1); }
  if (!fz) goto L_5380c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (6))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (15))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (7))), &t, 1); }
L_5380c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5380d8;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (10))), &t, 1); }
L_5380d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5380e8;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 1); }
L_5380e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_538108;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_538108;
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (5))), &t, 1); }
L_538108:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (1))), &t, 1); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[11] == 0) goto L_53812c;
  x[10] = (uint32_t)(0x19feULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 5) & 1) != 0) goto L_53812c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_538584;
L_53812c:;
  x[9] = (uint32_t)(0x1a0fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5381d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538154;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_538154:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327d24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager25IsChanceTimeCancelCommandEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5381d4;
  x[0] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa0ULL);
  x[10] = (uint32_t)(0x1b28ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6670))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5381b0;
  x[9] = 0ULL;
  x[10] = x[8] + (1728);
L_538198:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (2007))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_538198;
L_5381b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5381cc;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_5381cc:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327f50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20CloseSpecialSelecterEv
L_5381d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_538484;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_538370;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)(0x28ULL);
  x[11] = (uint32_t)(0x60b7ULL);
  x[10] = x[12] + (32);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xc6ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x780000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (12))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a0fULL);
  x[10] = (uint32_t)(0xffffffffffffff74ULL);
  x[16] = (uint32_t)(0x78ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (x[8] << 0))), 1); x[15] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xb60b0000ULL);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0xc60000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (18))), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[10]);
  x[16] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[16] = x[16] >> 32;
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[15] >> 6);
  x[15] = (uint32_t)((uint32_t)x[16] + ((uint32_t)x[15] >> 31));
  x[16] = (uint32_t)(0x7cULL);
  x[15] = (uint32_t)((uint32_t)x[15] + (198));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (22))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (x[8] << 0))), 1); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0xc040ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (26))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[15] = x[15] >> 32;
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[14] >> 6);
  x[14] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[14] >> 31));
  x[16] = (uint32_t)(0x40ULL);
  x[14] = (uint32_t)((uint32_t)x[14] + (198));
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[12] + (24))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1216))), 8); x[14] = (uint64_t)t; }
  x[16] = (uint32_t)(0x7eULL);
  x[14] = x[14] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1216))), 8); x[14] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (1216))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1384))), 8); x[14] = (uint64_t)t; }
  x[15] = x[14] + (32);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[12] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xc3ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x7a0000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (11))), &t, 1); }
  x[12] = x[12] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (12))), &t, 4); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x7aULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0xc30000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[8] << 0))), 1); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (18))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (22))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[15] = x[15] >> 32;
  x[13] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[13]);
  x[15] = (uint32_t)((uint32_t)x[13] >> 6);
  x[13] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[13] >> 31));
  x[13] = (uint32_t)((uint32_t)x[13] + (195));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  x[15] = (uint32_t)(0x1010ULL);
  x[12] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (26))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[10] = x[10] >> 32;
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] >> 6);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 31));
  x[8] = (uint32_t)((uint32_t)x[8] + (195));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1216))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1216))), 8); x[8] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[9] + (1216))), &t, 8); }
L_538370:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_53838c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_53838c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2160))), 4); x[22] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32317cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase19IsChanceTimeEndlessEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a0fULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2032))), 1); x[9] = (uint64_t)t; }
  x[10] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5383bc;
  if ((uint32_t)x[9] == 0) goto L_5383bc;
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[22]);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
L_5383bc:;
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_538528;
  if ((uint32_t)x[9] == 0) goto L_5386ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5386ec;
  x[22] = 0ULL;
  x[23] = (uint32_t)(0x19feULL);
  x[24] = (uint32_t)(0x1ULL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x914942UL);
  goto L_5385cc;
L_5383ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (346))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_537bc8;
L_5383f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (347))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[11] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (347))), &t, 1); }
  if (!fc) goto L_537c00;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (346))), &t, 1); }
  goto L_537c00;
L_538418:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5384c4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_538450;
  x[19] = 0ULL;
L_538430:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51df24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judgement_ActionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_538430;
L_538450:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537c64;
  x[19] = 0ULL;
L_538460:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51df24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judgement_ActionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_538460;
  goto L_537c64;
L_538484:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_5386f4;
  x[9] = (uint32_t)(0x19feULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_5386f4;
  x[9] = (uint32_t)(0x1a0bULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_5386f4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5386f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (283))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_5386f4;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
  goto L_5386f4;
L_5384c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5384f4;
  x[19] = 0ULL;
L_5384d4:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51df24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judgement_ActionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5384d4;
L_5384f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_537c64;
  x[19] = 0ULL;
L_538504:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51df24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judgement_ActionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_538504;
  goto L_537c64;
L_538528:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (281))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538548;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_538548:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327f50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20CloseSpecialSelecterEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5386f4;
  x[9] = 0ULL;
L_538564:;
  x[10] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1728))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (2007))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_538564;
  goto L_5386f4;
L_538584:;
  x[10] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (3))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539834;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53983c;
  x[11] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  goto L_53988c;
L_5385ac:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_5385b0:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327f50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20CloseSpecialSelecterEv
L_5385b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[22] = x[22] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5386ec;
L_5385cc:;
  x[8] = x[8] + (x[22] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2007))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5385b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5385fc;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_5385fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (422))), 1); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327cbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager22IsSpecialAttackCommandEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5385b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_5385b8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_5385b8;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)(0x18ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x501924UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_SpecialZanzoP11CHAR_ACTIONiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[1] = (uint32_t)(0xfULL);
  x[2] = (uint32_t)(0x1ULL);
  x[9] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (6576))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2190))), 1); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0xa0ULL);
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2190))), &t, 1); }
  x[8] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (17))), &t, 2); }
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (19))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a1aULL);
  x[10] = (uint32_t)(0x1a0fULL);
  x[12] = (uint32_t)(0x1a0bULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] + x[12];
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x54ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5386c0;
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)(0x60b7ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xb60b0000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[11] >> 32;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
L_5386c0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (15))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[9] + (4))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5385b0;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  goto L_5385ac;
L_5386ec:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545aecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17drawSkillSelecterv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_5386f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6560))), 8); x[23] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[23] == 0) goto L_53875c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2064))), 4); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_538724;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[11] + (2056))), &t, 8); }
  x[23] = 0ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6560))), &t, 8); }
L_538724:;
  x[13] = (uint32_t)(0x19c8ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[14] == 0) goto L_53876c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (2072))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[15] = (uint32_t)x[15];
  if ((fn != fv)) goto L_538748;
  x[14] = (uint32_t)((uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (2072))), &t, 2); }
L_538748:;
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_538774;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[11] + (2056))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6560))), &t, 8); }
  goto L_538760;
L_53875c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint32_t)(int32_t)t; }
L_538760:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2068))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (2064))), &t, 4); }
  goto L_538798;
L_53876c:;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (2072))), &t, 2); }
L_538774:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2068))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (2064))), &t, 4); }
  if (x[23] == 0) goto L_538798;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5387b0;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2068))), &t, 4); }
  if ((uint32_t)x[8] != 0) goto L_5387b4;
  goto L_538ed0;
L_538798:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  if ((fn != fv)) goto L_5387a8;
  x[8] = (uint32_t)((uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (2068))), &t, 4); }
L_5387a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2056))), 8); x[23] = (uint64_t)t; }
  if (x[23] == 0) goto L_538ed0;
L_5387b0:;
  if ((uint32_t)x[8] == 0) goto L_538ed0;
L_5387b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (420))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_538ed0;
  x[9] = (uint32_t)(0xaULL);
  x[11] = (uint32_t)(0x18aULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x83ULL);
  x[13] = (uint32_t)(0x49ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[10] = (uint32_t)(0x14ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)(0xffffffff99999999ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[24] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 34);
  x[0] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  if ((uint32_t)x[14] == 0) goto L_5388d0;
  x[0] = (uint32_t)((uint32_t)x[0] + (-48));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x546604UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_546604
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[19] = (uint64_t)t; }
  if (x[20] != 0) goto L_538830;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538830:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x321c58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase24SetHitPointGaugeDispTypeEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538860;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538860:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (2172))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2119))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_538ed0;
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x851fULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2160))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[9] = x[8] * x[9];
  x[12] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 38);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[12] = (uint32_t)(0xc8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (2172))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538eec;
  goto L_538ed8;
L_5388d0:;
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 34);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[19] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x546604UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_546604
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914650UL)), 16); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0xc0c0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2a000000ULL);
  x[11] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (11))), &t, 1); }
  x[8] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xc8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (8))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[19]);
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  v[1] = (u128)(uint64_t)((uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[8] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 64)) | ((u128)(uint32_t)(uint32_t)x[11] << 64);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 96)) | ((u128)(uint32_t)(uint32_t)x[8] << 96);
  v[1] = lift_vi(0, v[1], v[0], 32, 4);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (12))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1232))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1232))), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[13] + (1232))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2164))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2119))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[8] == 0) goto L_5389c8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5389c8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5389d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2120))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0x8889ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x88880000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  goto L_5389d0;
L_5389c8:;
  x[9] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (2164))), &t, 4); }
L_5389d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xc8ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[21] = x[13] + (1232);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[8] = (uint64_t)t; }
  x[11] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (11))), &t, 1); }
  x[10] = x[10] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  x[9] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 64)) | ((u128)(uint32_t)(uint32_t)x[10] << 64);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 96)) | ((u128)(uint32_t)(uint32_t)x[9] << 96);
  v[0] = lift_vi(0, v[1], v[0], 32, 4);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (12))), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2119))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_538a58;
  x[9] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x2aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (11))), &t, 1); }
  goto L_538a60;
L_538a58:;
  x[9] = (uint32_t)(0xc0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 1); }
L_538a60:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (9))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(sp), &t, 8); }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2119))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_538bec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[8] = (uint64_t)t; }
  x[12] = x[11] * x[12];
  x[13] = (uint32_t)(0x2aULL);
  x[9] = (uint32_t)(0xc8ULL);
  x[14] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[10] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[14] = (uint64_t)t; }
  x[10] = x[12] >> 32;
  x[12] = x[12] >> 63;
  x[10] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  x[12] = x[14] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2160))), 4); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2120))), 1); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10] * (uint32_t)x[9]);
  x[11] = (uint32_t)(0x15ULL);
  x[11] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (9))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 1); }
  x[13] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xc8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[13] = (uint32_t)(0xbcULL);
  x[10] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (18))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xc0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (22))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (26))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[19]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2020))), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xfffcULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0xc00000ULL);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[11]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[19]);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  x[11] = (uint32_t)((uint32_t)x[9] + (12386304));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[10] + (12386304));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[8] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[8] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
L_538bec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[22] = (uint64_t)t; }
  x[4] = 0ULL;
  x[9] = x[22] + (16);
  x[0] = x[22];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[22] = (x[22] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + (40);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2119))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0ULL);
  if (!fz) goto L_538c58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2120))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
L_538c58:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (26))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (34))), &t, 1); }
  x[9] = (uint32_t)(0x38c0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
  x[9] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (18))), &t, 1); }
  x[9] = (uint32_t)(0xfffbULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc10000ULL);
  x[11] = (uint32_t)(0xbbffffULL);
  x[9] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (28))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (202));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (12))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[11] + (202));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (36))), &t, 4); }
  x[9] = x[10] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (20))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcccdULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0dULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[1] = x[8] + (1384);
  x[11] = (uint32_t)((uint32_t)x[9] << 7);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  x[11] = (uint32_t)(0x101ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[10] = (uint32_t)(0x8080ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x10000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = x[9] >> 36;
  x[22] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9] * (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[26] = (uint64_t)t; }
  if ((uint32_t)x[26] == 0) goto L_538da0;
  x[23] = x[9] + (20);
  x[27] = (uint32_t)(0x18ULL);
  x[20] = (uint32_t)(0xeULL);
L_538d60:;
  x[2] = (uint32_t)(0xbcULL);
  x[3] = (uint32_t)(0x400ULL);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)(0ULL);
  x[5] = x[23];
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[20] : (uint64_t)(x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[26] = (uint64_t)r; }
  x[26] = (uint32_t)x[26];
  x[23] = x[23] + x[8];
  if (!fz) goto L_538d60;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_538da0:;
  x[1] = x[8] + (1384);
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[26] = (uint64_t)t; }
  if ((uint32_t)x[26] == 0) goto L_538e38;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  x[23] = x[9] + (20);
  x[27] = (uint32_t)(0x18ULL);
  x[20] = (uint32_t)(0xeULL);
  x[21] = x[8] + (1240);
L_538df8:;
  x[2] = (uint32_t)(0xbcULL);
  x[3] = (uint32_t)(0x400ULL);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)(0ULL);
  x[5] = x[23];
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[20] : (uint64_t)(x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[26] = (uint64_t)r; }
  x[26] = (uint32_t)x[26];
  x[23] = x[23] + x[8];
  if (!fz) goto L_538df8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_538e38:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_538ed0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[23] = (uint64_t)t; }
  if ((uint32_t)x[23] == 0) goto L_538ed0;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[9] = (uint64_t)t; }
  x[21] = x[8] + (20);
  x[24] = (uint32_t)(0x18ULL);
  x[26] = (uint32_t)(0xeULL);
  x[20] = x[9] + (1216);
L_538e94:;
  x[2] = (uint32_t)(0xbcULL);
  x[3] = (uint32_t)(0x400ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)(0ULL);
  x[5] = x[21];
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[26] : (uint64_t)(x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[23] = (uint32_t)x[23];
  x[21] = x[21] + x[8];
  if (!fz) goto L_538e94;
L_538ed0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538eec;
L_538ed8:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538eec:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (2466))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_539418;
  x[9] = (uint32_t)(0x1a13ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_538f04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_539498;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538f30;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538f30:;
  x[9] = (uint32_t)(0x1a14ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (2465))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_538f3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2510))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_538f54;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5005dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Draw_StopWallv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_538f54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2568))), 1); x[19] = (uint64_t)t; }
  if (x[20] != 0) goto L_538f84;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538f84:;
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (2320))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2364))), &t, 4); }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (72))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539354;
  x[22] = (uint32_t)(0xd8ULL);
  x[23] = (uint32_t)(0x18ULL);
  x[27] = (uint32_t)(0x1ULL);
  goto L_539000;
L_538fd4:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_538fd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[26] * x[23];
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[8] + (22))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
L_538fec:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[22] + (-215);
  x[22] = x[22] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_539354;
L_539000:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (424))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (423))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  if (fz) goto L_539038;
  x[24] = (uint32_t)(0ULL);
  if ((uint32_t)x[9] != 0) goto L_53902c;
  x[19] = (uint32_t)(0ULL);
L_53902c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539060;
  goto L_539044;
L_539038:;
  x[24] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539060;
L_539044:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[8] = (uint64_t)t; }
L_539060:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[9] = (uint64_t)t; }
  x[10] = x[26] * x[23];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_53908c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_53908c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[8] = (uint64_t)t; }
  x[9] = x[26] + (x[26] << 1);
  x[9] = x[9] << 3;
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[8] + (20))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5390c8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_5390c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] + x[26] * x[23];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2020))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (4))), &t, 4); }
  if ((fn != fv)) goto L_539100;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[26] * x[23];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (8))), &t, 4); }
L_539100:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_53911c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_53911c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = x[22] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  x[10] = x[10] + x[26] * x[23];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2054))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_539154;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5391d8;
L_539150:;
  x[19] = (uint32_t)(0ULL);
L_539154:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539170;
L_53915c:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_539170:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[26] * x[23];
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (21))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_53919c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_53919c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[26] * x[23];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (22))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2007))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_538fec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_538fd8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  goto L_538fd4;
L_5391d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e00UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5391f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2271))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_539150;
L_5391f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2262))), 1); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_539210;
L_539200:;
  x[19] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539170;
  goto L_53915c;
L_539210:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_539280;
L_539218:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e00UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539230;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2271))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_539150;
L_539230:;
  if ((((uint32_t)x[10] >> 5) & 1) == 0) goto L_539298;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539298;
  x[1] = (uint32_t)(0x18ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52f598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_SkillLevelP11CHAR_ACTIONi
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint32_t)(0x17ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52f598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_SkillLevelP11CHAR_ACTIONi
  x[20] = (uint32_t)((uint32_t)x[0] | (uint32_t)x[20]);
  x[1] = (uint32_t)(0x19ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52f598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_SkillLevelP11CHAR_ACTIONi
  x[8] = (uint32_t)((uint32_t)x[20] | (uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539170;
  goto L_53915c;
L_539280:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e00UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539218;
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_539200;
  goto L_539218;
L_539298:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e00UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539150;
  if ((((uint32_t)x[10] >> 4) & 1) != 0) goto L_539200;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2054))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_539150;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539314;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2274))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539314;
  x[1] = (uint32_t)(0x15ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52f598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_SkillLevelP11CHAR_ACTIONi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2020))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 2));
  x[11] = (uint32_t)(0x32ULL);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0x851fULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2016))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_539200;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2054))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_539150;
L_539314:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2273))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539150;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539150;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_539150;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_539150;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6584))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_539150;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_539150;
  goto L_539200;
L_539354:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539374;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_539374:;
  x[9] = (uint32_t)(0x1a0bULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2376))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2164))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x42b40000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (2460))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2168))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539408;
  x[11] = x[10] & 0x3ULL;
  x[10] = x[8] + (x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1760))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[21] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[10] == 0) goto L_539504;
  x[12] = (uint32_t)(0x74ULL);
  x[11] = x[8] + x[11] * x[12];
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (1832))), 2); x[11] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_5394ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2016))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2020))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (2452))), &t, 4); }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  goto L_5394f8;
L_539408:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_539500;
L_539418:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xcULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a13ULL);
  x[8] = x[10] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_539750;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  if (!fz) goto L_53944c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (277))), &t, 1); }
L_53944c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1360))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xdULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  x[8] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x70ULL);
  x[19] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_539974;
L_53946c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539488;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_539488:;
  x[8] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[19] == 0) goto L_5397dc;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2467))), &t, 1); }
  goto L_538f04;
L_539498:;
  x[9] = (uint32_t)(0x1a14ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_538f3c;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_53979c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5394e4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_5394e4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (2465))), &t, 1); }
  goto L_538f3c;
L_5394ec:;
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2452))), &t, 4); }
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
L_5394f8:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (2456))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[10] = (uint32_t)(int32_t)t; }
L_539500:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (104))), &t, 4); }
L_539504:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (279))), 1); x[10] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)(0x41400000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2380))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2500))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2380))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (280))), 1); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2356))), 4); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (2476))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2360))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2356))), &t, 4); }
L_53956c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3620UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5395d8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a514UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Battle6CMovie7OnPaintEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac01a8UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[0] = (uint64_t)t; }
  x[1] = x[0] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec628UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu22PutDispDrawEnvDrawOTagEP18VPSP_DISP_DRAW_ENVPm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] + (2584);
  x[11] = x[8] + (4000);
  x[12] = x[8] + (1392);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  x[13] = x[8] + (1400);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (5416))), &t, 8); }
  x[9] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[13]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  goto L_5396c4;
L_5395d8:;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (2556))), &t, 4); }
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b34ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539654;
  x[9] = (uint32_t)(0x1b32ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  x[9] = (uint32_t)(0x18aULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xe0ULL);
  x[0] = sp + (16);
  x[1] = (uint32_t)(0x200ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (22))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6a10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9moveImageEPK8PS1_RECTii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_539654:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac01a8UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[0] = (uint64_t)t; }
  x[1] = x[0] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec628UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu22PutDispDrawEnvDrawOTagEP18VPSP_DISP_DRAW_ENVPm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1b34ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + (2584);
  x[12] = x[8] + (4000);
  x[11] = x[8] + x[11];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[9]);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (5416))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5396a4;
  x[12] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 1); }
L_5396a4:;
  x[11] = x[8] + (1392);
  x[12] = x[8] + (1400);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[12]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ed2a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu9EnableFlgEi
L_5396c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52758UL)), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_539720;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539720;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_539720;
  x[19] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x1b36ULL);
L_5396f8:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1864))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1864))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[20] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5396f8;
L_539720:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539a5c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_539750:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6594))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_538f04;
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2300))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_539954;
  x[9] = 0ULL;
  x[10] = x[10] + (1760);
  goto L_53977c;
L_539770:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_539958;
L_53977c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (591))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539770;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (593))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_539770;
  goto L_539958;
L_53979c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5397e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5397c4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[28]), &t, 8); }
L_5397c4:;
  x[9] = (uint32_t)(0x1a14ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2465))), &t, 1); }
  goto L_538f3c;
L_5397dc:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2466))), &t, 1); }
  goto L_538f04;
L_5397e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b26ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[11] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 4); x[11] = (uint64_t)t; }
  x[10] = (x[10] >> 1) & 0x7ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91498cUL) + (x[10] << 2))), 4); x[7] = (uint64_t)t; }
  x[0] = x[8] + (1216);
  x[8] = x[9] + x[11];
  x[5] = x[8] + (20);
  x[1] = (uint32_t)(0xc5ULL);
  x[2] = (uint32_t)(0xb4ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x91498cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_538f3c;
L_539834:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (5))), &t, 1); }
  goto L_53812c;
L_53983c:;
  x[11] = x[10] & 0xfffffffffffffffeULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = x[8] + (1736);
  x[15] = x[11];
L_539850:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 0), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 8), 8); x[17] = (uint64_t)t; }
  x[14] = x[14] + (16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (1998))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (1998))), 1); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  x[17] = (uint32_t)((uint32_t)x[17] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  if (!fz) goto L_539850;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_5398b4;
L_53988c:;
  x[10] = x[10] - x[11];
  x[11] = x[8] + (x[11] << 3);
  x[11] = x[11] + (1728);
L_539898:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  x[11] = x[11] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1998))), 1); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fc) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  if (!fz) goto L_539898;
L_5398b4:;
  if ((uint32_t)x[12] != 0) goto L_53812c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a30UL)), 8); x[12] = (uint64_t)t; }
  x[11] = 0ULL;
  x[10] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0x1ULL);
  goto L_5398ec;
L_5398d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1728))), 8); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (2007))), &t, 1); }
L_5398dc:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[14] = (uint64_t)(int64_t)t; }
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5399c8;
L_5398ec:;
  x[14] = x[8] + (x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1728))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2006))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[15] + (2007))), &t, 1); }
  if ((uint32_t)x[16] == 0) goto L_5398dc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_5398dc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (2054))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_5398dc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (2094))), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_539928;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2060))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5398dc;
L_539928:;
  x[17] = (uint32_t)((uint32_t)x[17] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5398dc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (2058))), 2); x[17] = (uint64_t)t; }
  if ((((uint32_t)x[17] >> 4) & 1) != 0) goto L_5398dc;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5398d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 8); x[15] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5398d0;
  goto L_5398dc;
L_539954:;
  x[9] = (uint32_t)(0ULL);
L_539958:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_538f04;
  x[8] = 0ULL;
  x[19] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0xb4ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (116))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53946c;
L_539974:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b26ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1360))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x91494cUL) + (x[8] << 5);
  x[12] = x[11] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 4); x[12] = (uint64_t)t; }
  x[10] = (x[10] >> 1) & 0x7ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 2))), 4); x[7] = (uint64_t)t; }
  x[0] = x[9] + (1216);
  x[8] = x[11] + x[12];
  x[5] = x[8] + (20);
  x[1] = (uint32_t)(0xc5ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x91494cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_538f04;
L_5399c8:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (5))), &t, 1); }
  if ((fn != fv)) goto L_53812c;
  x[8] = (uint32_t)(0x5aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914630UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (285))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc527d0UL)), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914640UL)), 16); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc527f4UL)), &t, 4); }
  x[1] = (uint32_t)(0xfULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xa0ULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2032))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc527e0UL)), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc527f8UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_539a4c;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_539a4c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager19OpenSpecialSelecterEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  goto L_53812c;
L_539a5c:;
  abort();
  goto L_539ac0;
L_539ac0:;
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_537708(0x537708UL, (void *)&asm_537708);
