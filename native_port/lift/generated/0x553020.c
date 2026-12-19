#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// Field_movie_field_initvars_init @ 0x453020: translated instruction by instruction from the disassembly by matching/loop/asm2c.py
// (static data initialiser; the Ghidra decompile of it did not compile).
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x553020(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

extern "C" void Field_movie_field_initvars_init(void) LIFT_C_LABEL("Field_movie_field_initvars_init");
extern "C" void Field_movie_field_initvars_init(void) {
  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f48UL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f80UL)), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f84UL)), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f7cUL)), &t, 1); }
  v[0] = 0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac49f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48f4cUL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc48f4cUL)) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f6cUL)), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48f40UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f38UL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f8cUL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[9]), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f88UL)), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f90UL)), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f98UL)), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48fa0UL)), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48fb0UL)), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if (x[19] == 0) goto L_4530cc;
  x[0] = x[19];
  x[0] = (uint64_t)lift_fcall(0x3d9c64UL, x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN17MovieImgToTextureD1Ev
  x[0] = x[19];
  lift_delete((void *)x[0]);
L_4530cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (3904))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48f34UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return;
}

static lift_fn_register lift_reg_Field_movie_field_initvars_init(0x453020UL, (void *)static_cast<void (*)()>(&Field_movie_field_initvars_init));
