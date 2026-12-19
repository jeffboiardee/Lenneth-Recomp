#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Renderer/GPU-pipeline engine functions with C++ linkage that the boot path has not reached yet. They are defined
// here with their declared signatures from engine_stubs.h so the compiler emits the exact mangled names the lifted
// callers reference (matching/emit_trap_stubs.py can only emit plain-asm-name traps). Each one reports and aborts;
// replace a trap with a real port when the draw path needs it.
extern "C" [[noreturn]] void lift_trap_report(const char *name);

void cocos2d_ZipFile_ZipFile(ZipFile *, void *, void *) { lift_trap_report("cocos2d::ZipFile::ZipFile"); }

void cocos2d_RenderState_bind(RenderState *, Pass *) { lift_trap_report("cocos2d::RenderState::bind"); }

// Forwards to the hand port registered at the vaddr (lift/gl_program_state_port.cpp valk_GLProgramState_init).
void cocos2d_GLProgramState_init(GLProgramState *self, GLProgram *program) { lift_fcall(0x772af8UL, self, program); }

unsigned long cocos2d_Texture2D_initWithImage(Texture2D *, Image *, int) {
    lift_trap_report("cocos2d::Texture2D::initWithImage");
}

// Real port (ELF 0x782448: ldrb w0, [x0, #0x2c]; ret).
bool cocos2d_Texture2D_hasPremultipliedAlpha(Texture2D *self) {
    return reinterpret_cast<const unsigned char *>(self)[0x2c] != 0;
}

undefined8 cocos2d_RenderTexture_initWithWidthAndHeight(RenderTexture *, int, int, undefined4, int) {
    lift_trap_report("cocos2d::RenderTexture::initWithWidthAndHeight");
}
