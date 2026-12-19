#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Color3B::Color3B(unsigned char, unsigned char, unsigned char) (ELF 0x75fde8): three bytes
// r, g, b. The default constructor (ELF 0x75fddc) is hand-ported too: its generated body (0x85fddc, excluded)
// casts an int literal to the Color3B struct type and indexes self[2] as a Color3B-sized (not byte) offset.
void cocos2d_Color3B_Color3B(Color3B *self, unsigned char r, unsigned char g, unsigned char b) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(self);
    bytes[0] = r;
    bytes[1] = g;
    bytes[2] = b;
}

// cocos2d::Color3B::Color3B() -- default: opaque black.
void cocos2d_Color3B_Color3B(Color3B *self) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(self);
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
}

static lift_fn_register lift_reg_color3b_ctor_rgb(
    0x75fde8UL, reinterpret_cast<void *>(static_cast<void (*)(Color3B *, unsigned char, unsigned char, unsigned char)>(
                    &cocos2d_Color3B_Color3B)));
static lift_fn_register lift_reg_color3b_ctor_default(
    0x75fddcUL, reinterpret_cast<void *>(static_cast<void (*)(Color3B *)>(&cocos2d_Color3B_Color3B)));
