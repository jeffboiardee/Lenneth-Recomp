#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCustomShaderProgram @ 0x40a71c

/* ss_CustomSprite_getCustomShaderProgram() */

GLProgram * ss_CustomSprite_getCustomShaderProgram(void)

{
  long lVar1;
  GLProgramCache *self;
  GLProgram *pGVar2;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  self = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
  lift_string_lift_string(((lift_string *)frame_50),"SS5PlayerShader");
                    /* try { // try from 0040a754 to 0040a75f has its CatchHandler @ 0040a7f4 */
  pGVar2 = (GLProgram *)cocos2d_GLProgramCache_getGLProgram(self,(void *)((lift_string *)frame_50));
  if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_50 + 0x10))));
  }
  if (pGVar2 == (GLProgram *)0x0) {
    pGVar2 = (GLProgram *)
             cocos2d_GLProgram_createWithByteArrays(*(char **)lift_load(&PTR_ccPositionTextureColor_noMVP_vert_00bc5250, 0, 8),
                        "                                                                     \n#ifdef GL_ES                                                          \nprecision lowp float;                                                 \n#endif                                                                \n                                                                      \nvarying vec4 v_fragmentColor;                                         \nvarying vec2 v_texCoord;                                              \nuniform sampler2D u_texture;                                          \nuniform int u_selector;                                               \nuniform int u_partblend;                                              \nuniform float u_alpha;                                                \n//uniform int u_hasPremultipliedAlpha;                                \n                                                                      \nvoid main()                                                           \n{                                                                     \n\tvec4 pixel = texture2D(u_texture, v_texCoord);                    \n    if(pixel.a == 0.0)                                                \n    {                                                                 \n        discard;                                                      \n    }                                                                 \n\tpixel.r = pixel.r / pixel.a;                                      \n\tpixel.g = pixel.g / pixel.a;                                      \n\tpixel.b = pixel.b / pixel.a;                                      \n                                                                      \n\tfloat rate = v_fragmentColor.a;                                   \n\tvec4 blend = v_fragmentColor * rate;                              \n    int selecter = u_selector;                                        \n    vec4 _blend = (selecter == 3) ? -blend : blend;                   \n    vec4 _color = (selecter <= 1) ? pixel * (1.0 -rate) : pixel;      \n    _col..." /* TRUNCATED STRING LITERAL */
                       );
    lift_string_lift_string(((lift_string *)frame_50),"SS5PlayerShader");
                    /* try { // try from 0040a7a4 to 0040a7b3 has its CatchHandler @ 0040a7f0 */
    cocos2d_GLProgramCache_addGLProgram(self,pGVar2,(void *)((lift_string *)frame_50));
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return pGVar2;
}


static lift_fn_register lift_reg_ss_CustomSprite_getCustomShaderProgram(0x30a71cUL, (void *)static_cast<GLProgram * (*)()>(&ss_CustomSprite_getCustomShaderProgram));
