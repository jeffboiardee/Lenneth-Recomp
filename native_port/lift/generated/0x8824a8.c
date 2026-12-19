#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// initWithMipmaps @ 0x8824a8

/* cocos2d_Texture2D_initWithMipmaps(cocos2d::_MipmapInfo*, int, cocos2d::Texture2D::PixelFormat,
   int, int) */

unsigned long __thiscall
cocos2d_Texture2D_initWithMipmaps(Texture2D *self,long param_1,uint param_2,int param_4,int param_5,int param_6)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  Configuration *pCVar4;
  ulong uVar5;
  undefined8 uVar6;
  GLProgramCache *this_00;
  Ref *this_01;
  undefined4 uVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  int iVar13;
  Texture2D *pTVar14;
  int iVar15;
  undefined8 *puVar16;
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  if ((0 < (int)param_2) &&
     (puVar16 = *(undefined8 **)((*(unsigned char **)&PTR__pixelFormatInfoTables_00bc1dc8) + 8),
     puVar16 != (undefined8 *)0x0)) {
    puVar8 = (undefined8 *)((*(unsigned char **)&PTR__pixelFormatInfoTables_00bc1dc8) + 8);
    puVar9 = (undefined8 *)(puVar16);
    do {
      if (param_4 <= *(int *)((long)puVar9 + 0x1c)) {
        puVar8 = (undefined8 *)(puVar9);
      }
      puVar9 = (undefined8 *)puVar9[*(int *)((long)puVar9 + 0x1c) < param_4];
    } while (puVar9 != (undefined8 *)0x0);
    if ((puVar8 != (undefined8 *)((*(unsigned char **)&PTR__pixelFormatInfoTables_00bc1dc8) + 8)) &&
       (*(int *)((long)puVar8 + 0x1c) <= param_4)) {
      do {
        while (*(int *)((long)puVar16 + 0x1c) <= param_4) {
          if (param_4 <= *(int *)((long)puVar16 + 0x1c)) {
            if (puVar16 != (undefined8 *)0x0) {
              if (*(char *)(puVar16 + 6) != '\0') {
                pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
                uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsPVRTC(pCVar4);
                if ((uVar5 & 1) == 0) {
                  pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
                  uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsETC(pCVar4);
                  if ((uVar5 & 1) == 0) {
                    pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
                    uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsS3TC(pCVar4);
                    if ((uVar5 & 1) == 0) {
                      pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
                      uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsATITC(pCVar4);
                      if ((uVar5 & 1) == 0) goto LAB_0088277c;
                    }
                  }
                }
              }
              if ((param_2 == 1) && (*(char *)(puVar16 + 6) == '\0')) {
                iVar13 = *(int *)((long)puVar16 + 0x2c) * param_5;
                iVar15 = iVar13 + 7;
                if (-1 < iVar13) {
                  iVar15 = iVar13;
                }
                uVar2 = iVar15 >> 3;
                if ((uVar2 & 7) == 0) {
                  uVar7 = 8;
                }
                else if ((uVar2 & 3) == 0) {
                  uVar7 = 4;
                }
                else {
                  uVar7 = 1;
                  if ((uVar2 & 1) == 0) {
                    uVar7 = 2;
                  }
                }
              }
              else {
                uVar7 = 1;
              }
              glPixelStorei(0xcf5,uVar7);
              pTVar14 = (Texture2D *)(((unsigned char *)self) + 0x18);
              if (*(uint *)pTVar14 != 0) {
                cocos2d_GL_deleteTexture(*(uint *)pTVar14);
                *(uint *)pTVar14 = 0;
              }
              glGenTextures(1,pTVar14);
              cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0x18));
              uVar11 = 0x2600;
              uVar7 = 0x2700;
              if (((unsigned char *)self)[0x38] != (unsigned char)0x0) {
                uVar7 = 0x2701;
              }
              uVar10 = 0x2600;
              if (((unsigned char *)self)[0x38] != (unsigned char)0x0) {
                uVar10 = 0x2601;
              }
              if (param_2 != 1) {
                uVar10 = uVar7;
              }
              glTexParameteri(0xde1,0x2801,uVar10);
              uVar7 = 0x2600;
              if (((unsigned char *)self)[0x38] != (unsigned char)0x0) {
                uVar7 = 0x2601;
              }
              glTexParameteri(0xde1,0x2800,uVar7);
              glTexParameteri(0xde1,0x2802,0x812f);
              glTexParameteri(0xde1,0x2803,0x812f);
              if (((unsigned char *)self)[0x38] == (unsigned char)0x0) {
                (*((uint *)((char *)frame_80 + 0x0))) = 0x2600;
                if (((unsigned char *)self)[0x2d] != (unsigned char)0x0) {
                  (*((uint *)((char *)frame_80 + 0x0))) = 0x2700;
                }
              }
              else {
                uVar11 = 0x2601;
                (*((uint *)((char *)frame_80 + 0x0))) = 0x2601;
                if (((unsigned char *)self)[0x2d] != (unsigned char)0x0) {
                  (*((uint *)((char *)frame_80 + 0x0))) = 0x2701;
                }
              }
              (*((undefined8 *)((char *)frame_80 + 0x8))) = 0;
              (*((undefined4 *)((char *)frame_80 + 0x4))) = uVar11;
              cocos2d_VolatileTextureMgr_setTexParameters(self,(_TexParams *)((uint *)((char *)frame_80 + 0x0)));
              uVar2 = (decltype(uVar2))glGetError();
              if (uVar2 != 0) {
                cocos2d_log("OpenGL error 0x%04X in %s %s %d\n",(ulong)uVar2,
                    "jni/../../../cocos2d/cocos/./renderer/CCTexture2D.cpp","initWithMipmaps",0x297)
                ;
              }
              if ((int)param_2 < 1) goto LAB_008827b0;
              puVar12 = (undefined4 *)(param_1 + 8);
              uVar5 = 0;
              iVar15 = param_5;
              iVar13 = param_6;
              goto LAB_008826dc;
            }
            goto LAB_00882560;
          }
          puVar16 = (undefined8 *)puVar16[1];
          if (puVar16 == (undefined8 *)0x0) goto LAB_00882560;
        }
        puVar16 = (undefined8 *)*puVar16;
      } while (puVar16 != (undefined8 *)0x0);
LAB_00882560:
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("map::at:  key not found");
    }
  }
LAB_0088277c:
  uVar6 = 0;
  goto LAB_00882780;
  while( true ) {
    iVar15 = iVar15 >> 1;
    iVar13 = iVar13 >> 1;
    uVar5 = uVar5 + 1;
    if (iVar15 < 2) {
      iVar15 = 1;
    }
    if (iVar13 < 2) {
      iVar13 = 1;
    }
    puVar12 = (undefined4 *)(puVar12 + 4);
    if (param_2 == uVar5) break;
LAB_008826dc:
    if (*(char *)(puVar16 + 6) == '\0') {
      glTexImage2D(0xde1,uVar5 & 0xffffffff,*(undefined4 *)(puVar16 + 4),iVar15,iVar13,0,
                   *(undefined4 *)((long)puVar16 + 0x24),*(undefined4 *)(puVar16 + 5),
                   *(undefined8 *)(puVar12 + -2));
    }
    else {
      glCompressedTexImage2D
                (0xde1,uVar5 & 0xffffffff,*(undefined4 *)(puVar16 + 4),iVar15,iVar13,0,*puVar12);
    }
    if ((uVar5 != 0) && (iVar15 == iVar13)) {
      cocos2d_ccNextPOT(iVar15);
    }
    iVar3 = glGetError();
    if (iVar3 != 0) goto LAB_0088277c;
  }
LAB_008827b0:
  cocos2d_Size_Size((Size *)((uint *)((char *)frame_80 + 0x0)),(float)param_5,(float)param_6);
  lift_assign_blob((Size *)(((unsigned char *)self) + 0x24),(Size *)((uint *)((char *)frame_80 + 0x0)));
  uVar6 = (decltype(uVar6))NEON_fmov(0x3f800000,4);
  *(int *)(((unsigned char *)self) + 0xc) = param_4;
  *(int *)(((unsigned char *)self) + 0x10) = param_5;
  *(int *)(((unsigned char *)self) + 0x14) = param_6;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c) = uVar6;
  ((unsigned char *)self)[0x2d] = (unsigned char)(1 < (int)param_2);
  this_00 = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
  lift_string_lift_string
            ((lift_string *)
             ((uint *)((char *)frame_80 + 0x0)),*(char **)lift_load(&PTR_SHADER_NAME_POSITION_TEXTURE_00bc45a0, 0, 8));
                    /* try { // try from 0088280c to 00882833 has its CatchHandler @ 0088289c */
  this_01 = (Ref *)cocos2d_GLProgramCache_getGLProgram(this_00,(void *)((uint *)((char *)frame_80 + 0x0)));
  if (this_01 != (Ref *)0x0) {
    cocos2d_Ref_retain(this_01);
  }
  if (*(Ref **)(((unsigned char *)self) + 0x30) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x30));
  }
  *(Ref **)(((unsigned char *)self) + 0x30) = this_01;
  if (((*((uint *)((char *)frame_80 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  uVar6 = 1;
LAB_00882780:
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar6;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_initWithMipmaps(0x7824a8UL, (void *)static_cast<unsigned long (*)(Texture2D *, long, uint, int, int, int)>(&cocos2d_Texture2D_initWithMipmaps));
