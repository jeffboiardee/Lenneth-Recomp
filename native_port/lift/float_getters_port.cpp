#include <cstring>

#include "native_port/lift/fn_table.h"

// Float field getters. Ghidra typed their return as undefined4, so the generated bodies returned the value in w0
// while every caller (compiled ARM code and the lifted icall/fcall paths that cast to float(*)(void*)) reads s0.
// Found by scanning generated bodies whose disassembly returns in s0 (see lift-loop memory notes). The generated
// files are excluded in CMakeLists.txt.

namespace {

template <unsigned long Off>
float float_field(void *self) {
    float v;
    std::memcpy(&v, static_cast<unsigned char *>(self) + Off, sizeof v);
    return v;
}

}  // namespace

// ss::SsEffectRenderV2::getFrame (ELF 0x3140fc): field +0x58.
static lift_fn_register lift_reg_ss_sseffectrenderv2_getframe(0x3140fcUL, reinterpret_cast<void *>(&float_field<0x58>));
// LoopScrollAttachment::getNowPos (ELF 0x3b61cc): field +0x50.
static lift_fn_register lift_reg_loopscrollattachment_getnowpos(0x3b61ccUL, reinterpret_cast<void *>(&float_field<0x50>));
// ScrollModule::getNowScrollVal (ELF 0x3b4c18): field +0xdc.
static lift_fn_register lift_reg_scrollmodule_getnowscrollval(0x3b4c18UL, reinterpret_cast<void *>(&float_field<0xdc>));
// ss::Player::getStep (ELF 0x305d2c): field +0x548.
static lift_fn_register lift_reg_ss_player_getstep(0x305d2cUL, reinterpret_cast<void *>(&float_field<0x548>));
// cocos2d::Node::getSkewX (ELF 0x6fe808): field +0x50.
static lift_fn_register lift_reg_node_getskewx(0x6fe808UL, reinterpret_cast<void *>(&float_field<0x50>));
// cocos2d::Node::getSkewY (ELF 0x6fe838): field +0x54.
static lift_fn_register lift_reg_node_getskewy(0x6fe838UL, reinterpret_cast<void *>(&float_field<0x54>));
// cocos2d::Node::getRotation (ELF 0x6fe934): field +0x14.
static lift_fn_register lift_reg_node_getrotation(0x6fe934UL, reinterpret_cast<void *>(&float_field<0x14>));
// cocos2d::Node::getRotationSkewX (ELF 0x6feb60): field +0x14.
static lift_fn_register lift_reg_node_getrotationskewx(0x6feb60UL, reinterpret_cast<void *>(&float_field<0x14>));
// cocos2d::Node::getRotationSkewY (ELF 0x6feff8): field +0x18.
static lift_fn_register lift_reg_node_getrotationskewy(0x6feff8UL, reinterpret_cast<void *>(&float_field<0x18>));
// cocos2d::Node::getScale (ELF 0x6ff124): field +0x2c.
static lift_fn_register lift_reg_node_getscale(0x6ff124UL, reinterpret_cast<void *>(&float_field<0x2c>));
// cocos2d::Node::getScaleX (ELF 0x6ff170): field +0x2c.
static lift_fn_register lift_reg_node_getscalex(0x6ff170UL, reinterpret_cast<void *>(&float_field<0x2c>));
// cocos2d::Node::getScaleY (ELF 0x6ff1d4): field +0x30.
static lift_fn_register lift_reg_node_getscaley(0x6ff1d4UL, reinterpret_cast<void *>(&float_field<0x30>));
// cocos2d::Node::getScaleZ (ELF 0x6ff204): field +0x34.
static lift_fn_register lift_reg_node_getscalez(0x6ff204UL, reinterpret_cast<void *>(&float_field<0x34>));
// cocos2d::Node::getPositionZ (ELF 0x6ff324): field +0x40.
static lift_fn_register lift_reg_node_getpositionz(0x6ff324UL, reinterpret_cast<void *>(&float_field<0x40>));
