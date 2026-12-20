#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7GodCamp7MsgFuncEv @ 0x4b8fb8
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

static lift_x01 asm_4b8fb8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6492))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4b9734;
  x[8] = (uint32_t)(0x193eULL);
  x[23] = x[24] + x[8];
  { int8_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 1); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b9094;
  x[10] = 0x4b9028ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90fc78UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x90fc78UL);
  switch (x[10]) { case 0x4b9028ULL: goto L_4b9028; case 0x4b905cULL: goto L_4b905c; case 0x4b9078ULL: goto L_4b9078; case 0x4b90a0ULL: goto L_4b90a0; case 0x4b90b0ULL: goto L_4b90b0; case 0x4b90bcULL: goto L_4b90bc; case 0x4b90c8ULL: goto L_4b90c8; case 0x4b90d8ULL: goto L_4b90d8; case 0x4b9100ULL: goto L_4b9100; case 0x4b9158ULL: goto L_4b9158; case 0x4b916cULL: goto L_4b916c; case 0x4b917cULL: goto L_4b917c; case 0x4b9190ULL: goto L_4b9190; case 0x4b919cULL: goto L_4b919c; case 0x4b91b0ULL: goto L_4b91b0; default: abort(); }  // jump table
L_4b9028:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (41))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4b903c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b903c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (6488))), &t, 2); }
L_4b903c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6488))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6488))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4b91bc;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (6488))), &t, 2); }
  goto L_4b91a8;
L_4b905c:;
  x[8] = (uint32_t)(0x322fULL);
  x[8] = x[24] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b91a8;
  goto L_4b91bc;
L_4b9078:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (43))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (44))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aeb24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ReqFaceOnEii
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b91bc;
  x[8] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (38))), &t, 1); }
  goto L_4b9734;
L_4b9094:;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  if ((uint32_t)x[8] != 0) goto L_4b9734;
  goto L_4b91c4;
L_4b90a0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b91bc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b1d50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12ReqVoiceStopEv
  goto L_4b91a8;
L_4b90b0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6498))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b1cacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12ReqVoiceReadEi
  goto L_4b91a8;
L_4b90bc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae29cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkBackOffEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b91a8;
  goto L_4b91bc;
L_4b90c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (43))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aeb94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ChkFaceOnEi
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b91a8;
  goto L_4b91bc;
L_4b90d8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6448))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6448))), &t, 2); }
  if ((fn != fv)) goto L_4b91bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6480))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (6448))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (6424))), &t, 8); }
  goto L_4b91a8;
L_4b9100:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6470))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6458))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6464))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6462))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6468))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 1));
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (6458))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (6462))), &t, 2); }
  if ((fn != fv)) goto L_4b9478;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4b9478;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (11))), &t, 1); }
  goto L_4b91a8;
L_4b9158:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6498))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (45))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b1cf0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12ReqVoicePlayEii
  if ((uint32_t)x[0] != 0) goto L_4b91a8;
  goto L_4b91bc;
L_4b916c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6494))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae1e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ReqBackReadEi
  if ((uint32_t)x[0] != 0) goto L_4b91a8;
  goto L_4b91bc;
L_4b917c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae23cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ReqBackOnEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b91bc;
  x[8] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (38))), &t, 1); }
  goto L_4b9734;
L_4b9190:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp9ChkBackOnEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b91a8;
  goto L_4b91bc;
L_4b919c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6496))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aea20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11ReqFaceReadEi
  if ((uint32_t)x[0] == 0) goto L_4b91bc;
L_4b91a8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (38))), &t, 1); }
  goto L_4b91c4;
L_4b91b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (43))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aebb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ChkFaceOffEi
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4b91a8;
L_4b91bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4b9734;
L_4b91c4:;
  x[8] = (uint32_t)(0x1918ULL);
  x[19] = x[24] + x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  x[0] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb5c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccessC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0e40UL)), 8); x[8] = (uint64_t)t; }
  x[0] = sp;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb658UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess8setTableEPK12MessageTable
  x[0] = sp;
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb81cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess16setCurrentPtrTopEPKh
  x[0] = sp;
  x[1] = x[20];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess10setCurPrevEPKhS1_
  x[0] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  if ((uint32_t)x[0] == 0) goto L_4b9718;
  x[26] = 0ULL;
  x[27] = (uint32_t)(0ULL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x90fc87UL);
  goto L_4b9264;
L_4b9228:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (269))), &t, 1); }
L_4b9248:;
  x[0] = sp;
  x[1] = x[20];
  x[2] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess10setCurPrevEPKhS1_
  x[0] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fb9f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13MessageAccess5getChEv
  if ((uint32_t)x[0] == 0) goto L_4b9718;
L_4b9264:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] >> 24);
  if ((uint32_t)x[8] == 0) goto L_4b9414;
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16384));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b9414;
  x[9] = 0x4b9290ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x4b9290ULL: goto L_4b9290; case 0x4b92a8ULL: goto L_4b92a8; case 0x4b92bcULL: goto L_4b92bc; case 0x4b92d0ULL: goto L_4b92d0; case 0x4b92f0ULL: goto L_4b92f0; case 0x4b9300ULL: goto L_4b9300; case 0x4b9310ULL: goto L_4b9310; case 0x4b9324ULL: goto L_4b9324; case 0x4b9334ULL: goto L_4b9334; case 0x4b9340ULL: goto L_4b9340; case 0x4b9348ULL: goto L_4b9348; case 0x4b9378ULL: goto L_4b9378; case 0x4b938cULL: goto L_4b938c; case 0x4b93a0ULL: goto L_4b93a0; case 0x4b93b0ULL: goto L_4b93b0; case 0x4b93c4ULL: goto L_4b93c4; case 0x4b93d4ULL: goto L_4b93d4; case 0x4b93f4ULL: goto L_4b93f4; case 0x4b9408ULL: goto L_4b9408; case 0x4b9430ULL: goto L_4b9430; case 0x4b945cULL: goto L_4b945c; case 0x4b9468ULL: goto L_4b9468; default: abort(); }  // jump table
L_4b9290:;
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  x[26] = (fz) ? (uint64_t)x[25] : (uint64_t)(x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b9414;
  goto L_4b94d8;
L_4b92a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b9484;
L_4b92bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b9578;
L_4b92d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9444;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1))), 1); x[1] = (uint64_t)t; }
  x[20] = x[25] + (2);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11SoundEffectEii
  goto L_4b9418;
L_4b92f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9414;
  goto L_4b94e4;
L_4b9300:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[25] = x[25] + (1);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6490))), &t, 2); }
  goto L_4b9414;
L_4b9310:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b9500;
L_4b9324:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9414;
  goto L_4b9528;
L_4b9334:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4b9498;
L_4b9340:;
  x[20] = x[25] + (1);
  goto L_4b9418;
L_4b9348:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9414;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x322fULL);
  x[20] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  goto L_4b9418;
L_4b9378:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b958c;
L_4b938c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b9534;
L_4b93a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9414;
  goto L_4b9548;
L_4b93b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b9558;
L_4b93c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9414;
  goto L_4b95a0;
L_4b93d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (43))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4aeb68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqFaceOffEi
  goto L_4b9418;
L_4b93f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9414;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b303cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11ReqPhaseEndv
  goto L_4b9414;
L_4b9408:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4b94ac;
L_4b9414:;
  x[20] = x[25];
L_4b9418:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4b9248;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6490))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4b9248;
  goto L_4b944c;
L_4b9430:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6432))), 8); x[8] = (uint64_t)t; }
  x[20] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4b9418;
  goto L_4b9228;
L_4b9444:;
  x[20] = x[25] + (2);
  goto L_4b9418;
L_4b944c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6488))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
L_4b9454:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (38))), &t, 1); }
  goto L_4b9718;
L_4b945c:;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[19]), &t, 8); }
  x[20] = x[25];
  goto L_4b9718;
L_4b9468:;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[24] + (6424))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (10))), &t, 1); }
  x[20] = x[25];
  goto L_4b9718;
L_4b9478:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (11))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4b91a8;
  goto L_4b91bc;
L_4b9484:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (38))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (43))), &t, 1); }
  goto L_4b9718;
L_4b9498:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b1d50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp12ReqVoiceStopEv
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[25] = x[25] + (1);
  x[9] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (45))), &t, 1); }
  goto L_4b95bc;
L_4b94ac:;
  x[8] = (uint32_t)(0x1918ULL);
  x[1] = (uint32_t)(0xdULL);
  x[0] = x[19];
  x[20] = x[24] + x[8];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[24] + (6424))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11CalcMsgAreaEPNS_7MESSAGEEi
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xd8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4b95c8;
  x[8] = (uint32_t)(0xd8ULL);
  goto L_4b95d4;
L_4b94d8:;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[24] + (6480))), &t, 8); }
  x[8] = (uint32_t)(0x2ULL);
  goto L_4b954c;
L_4b94e4:;
  x[0] = (uint32_t)(0x11ULL);
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  x[8] = (uint32_t)(0x3ULL);
  goto L_4b954c;
L_4b9500:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xdULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (42))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b7d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11CalcMsgAreaEPNS_7MESSAGEEi
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6444))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xd8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4b9608;
  x[8] = (uint32_t)(0xd8ULL);
  goto L_4b9614;
L_4b9528:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ae268UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp10ReqBackOffEv
  x[8] = (uint32_t)(0xaULL);
  goto L_4b954c;
L_4b9534:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4af758UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp14GetVoiceFileNoEi
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (6498))), &t, 2); }
  x[8] = (uint32_t)(0x5ULL);
  goto L_4b9454;
L_4b9548:;
  x[8] = (uint32_t)(0x8ULL);
L_4b954c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (38))), &t, 1); }
  x[20] = x[25];
  goto L_4b9718;
L_4b9558:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (38))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[8] >> 1);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (43))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (44))), &t, 1); }
  goto L_4b9718;
L_4b9578:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4af740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp13GetBackFileNoEi
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (6494))), &t, 2); }
  x[8] = (uint32_t)(0x7ULL);
  goto L_4b9454;
L_4b958c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4af74cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp13GetFaceFileNoEi
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (6496))), &t, 2); }
  x[8] = (uint32_t)(0xbULL);
  goto L_4b9454;
L_4b95a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38d8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x322fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (40))), &t, 1); }
L_4b95bc:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (38))), &t, 1); }
  x[20] = x[25];
  goto L_4b9718;
L_4b95c8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1c1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4b95d8;
  x[8] = (uint32_t)(0x1c0ULL);
L_4b95d4:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6444))), &t, 2); }
L_4b95d8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6446))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b95ec;
  x[9] = (uint32_t)(0x27ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (6446))), &t, 2); }
L_4b95ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (42))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4b964c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b9654;
  x[9] = (uint32_t)(0x1e0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  goto L_4b9670;
L_4b9608:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1c1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4b9618;
  x[8] = (uint32_t)(0x1c0ULL);
L_4b9614:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6444))), &t, 2); }
L_4b9618:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6446))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4b962c;
  x[9] = (uint32_t)(0x27ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (6446))), &t, 2); }
L_4b962c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (42))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  if ((uint32_t)x[10] == 0) goto L_4b96b0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b96b8;
  x[10] = (uint32_t)(0x1e0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  goto L_4b96d4;
L_4b964c:;
  x[9] = (uint32_t)(0x20ULL);
  goto L_4b9670;
L_4b9654:;
  x[9] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
L_4b9670:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (6440))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (-13));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (6456))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90fc68UL)), 8); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (26));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (6442))), &t, 2); }
  x[10] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6460))), &t, 2); }
  x[8] = (uint32_t)(0xdULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6458))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[23]), &t, 8); }
  x[20] = x[25];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x90f000UL);
  goto L_4b9718;
L_4b96b0:;
  x[10] = (uint32_t)(0x20ULL);
  goto L_4b96d4;
L_4b96b8:;
  x[10] = (uint32_t)(0x200ULL);
  x[11] = (uint32_t)(0x201ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
L_4b96d4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (26));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (6460))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90fc70UL)), 8); v[0] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (6440))), &t, 2); }
  x[11] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (-13));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (6442))), &t, 2); }
  x[11] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (6456))), &t, 2); }
  x[10] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (6458))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (6470))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[23]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (6490))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (38))), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x90f000UL);
L_4b9718:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[24] + (6432))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4b9734;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4b9734;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (39))), &t, 1); }
L_4b9734:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b9764;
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
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_4b9764:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4b8fb8(0x4b8fb8UL, (void *)&asm_4b8fb8);
