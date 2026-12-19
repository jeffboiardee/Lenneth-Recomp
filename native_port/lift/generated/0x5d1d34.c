#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// WldMap_WMFunc_initvars_init @ 0x4d1d34: translated instruction by instruction from the disassembly by matching/loop/asm2c.py
// (static data initialiser; the Ghidra decompile of it did not compile).
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x5d1d34(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

extern "C" void WldMap_WMFunc_initvars_init(void) LIFT_C_LABEL("WldMap_WMFunc_initvars_init");
extern "C" void WldMap_WMFunc_initvars_init(void) {
  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9115e8UL)), 2); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9115d8UL)), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[29] + (-8))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (20))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xb095dcUL)) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xb095dcUL)) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4d1d94;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (64);
  return;
L_4d1d94:;
  abort();
}

static lift_fn_register lift_reg_WldMap_WMFunc_initvars_init(0x4d1d34UL, (void *)static_cast<void (*)()>(&WldMap_WMFunc_initvars_init));
