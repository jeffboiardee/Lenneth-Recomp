#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// Title_TitMain_initvars_init @ 0x5ecfac: translated instruction by instruction from the disassembly by matching/loop/asm2c.py
// (static data initialiser; the Ghidra decompile of it did not compile).
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x6ecfac(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

extern "C" void Title_TitMain_initvars_init(void) LIFT_C_LABEL("Title_TitMain_initvars_init");
extern "C" void Title_TitMain_initvars_init(void) {
  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91abecUL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91abecUL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91ac0cUL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91ac0cUL)) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91ac27UL)), 16); v[4] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xb13a80UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xb13a80UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb13aa0UL)), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb13aabUL)), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb13a70UL)), &t, 16); }
  return;
}

static lift_fn_register lift_reg_Title_TitMain_initvars_init(0x5ecfacUL, (void *)static_cast<void (*)()>(&Title_TitMain_initvars_init));
