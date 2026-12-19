#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004ebf38 @ 0x4ebf38

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004ebf38(undefined8 *param_1) LIFT_C_LABEL("FUN_004ebf38");
void FUN_004ebf38(undefined8 *param_1)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  short sVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  uint uVar13;
  undefined4 *puVar14;
  undefined8 uVar15;
  float fVar16;
  undefined8 uVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  
  puVar9 = (decltype(puVar9))lift_load(&PTR_g_DispMan_00bc2b20, 0, 8);
  puVar7 = (decltype(puVar7))lift_load(&PTR_g_Env_00bc0128, 0, 8);
  uVar17 = param_1[1];
  uVar15 = *param_1;
  *(undefined4 *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x10) = *(undefined4 *)(param_1 + 2);
  *(undefined8 *)(puVar7 + 8) = uVar17;
  *(undefined8 *)puVar7 = uVar15;
  puVar7[0x10] = 0;
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_VramMan_00bbfef0, 0, 8);
  if ((*(int *)(puVar9 + 0xc) != 0) &&
     (*(int *)(puVar9 + 0x1c) == 0 && *(int *)(puVar9 + 0x18) == 0)) {
    sVar5 = *(short *)(puVar7 + 4);
    *(undefined4 *)(puVar9 + 0x1c) = 1;
    puVar8 = (decltype(puVar8))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
    uVar13 = (int)sVar5 - 0x100U >> 6 | (int)sVar5 << 0x1a;
    // NOTE: hand-fixed: the jump table at 0x3ebfcc (bytes {0,8,32,32,16,32,24} at 0x8e9c00) only picks the VRAM
    // mode from the display width (sVar5 = env+4) and height (env+6), then rejoins this path at 0x3ec050.
    {
      const unsigned short h = *(unsigned short *)(puVar7 + 6);
      int mode = 9;
      if (uVar13 < 7) {
        static const int by_480[7] = {4, 5, 9, 9, 6, 9, 7};  // width 256,320,384,448,512,576,640
        static const int by_240[7] = {0, 1, 9, 9, 2, 9, 3};
        if (h == 0xf0) mode = by_240[uVar13];
        else if (h == 0x1e0) mode = by_480[uVar13];
      }
      *(undefined4 *)puVar6 = mode;
    }
    puVar14 = (undefined4 *)(*(undefined4 **)puVar8);
    uVar2 = *puVar14;
    uVar3 = puVar14[1];
    glViewport(0,0,uVar2,uVar3);
    glGetError();
    glEnable(0xc11);
    glGetError();
    glScissor(0,0,uVar2,uVar3);
    glGetError();
    puVar12 = (decltype(puVar12))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
    puVar11 = (decltype(puVar11))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
    puVar10 = (decltype(puVar10))lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
    if (puVar7[0x30] != '\0') {
      uVar2 = *(undefined4 *)((*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x20);
      *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = (*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x18;
      *(undefined4 *)puVar10 = 1;
      glBindFramebuffer(0x8d40,uVar2);
      glGetError();
      puVar14 = (undefined4 *)(*(undefined4 **)puVar8);
      uVar2 = *puVar14;
      uVar3 = puVar14[1];
      glViewport(0,0,uVar2,uVar3);
      glGetError();
      glEnable(0xc11);
      glGetError();
      glScissor(0,0,uVar2,uVar3);
      glGetError();
      glClearColor(0,0,0,0);
      glGetError();
      glClear(0x4000);
      glGetError();
      uVar2 = *(undefined4 *)(puVar11 + 8);
      *(undefined **)puVar12 = puVar11;
      *(undefined4 *)puVar10 = 1;
      glBindFramebuffer(0x8d40,uVar2);
      glGetError();
      uVar2 = **(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
      uVar3 = (*(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8))[1];
      glViewport(0,0,uVar2,uVar3);
      glGetError();
      glEnable(0xc11);
      glGetError();
      puVar8 = (decltype(puVar8))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
      glScissor(0,0,uVar2,uVar3);
      glGetError();
      fVar16 = (float)NEON_ucvtf((uint)(byte)puVar7[0x31]);
      fVar18 = (float)NEON_ucvtf((uint)(byte)puVar7[0x32]);
      fVar19 = (float)NEON_ucvtf((uint)(byte)puVar7[0x33]);
      fVar20 = (float)NEON_ucvtf((uint)(byte)puVar8[0x32]);
      glClearColor(fVar16 / 255.0,fVar18 / 255.0,fVar19 / 255.0,fVar20 / 255.0);
      glGetError();
      glClear(0x4000);
      glGetError();
    }
    // NOTE: hand-fixed widths (byte-typed DAT_ macros): 64-bit copy c26108 -> c26110, 32-bit zero at c26118 (0x3ec214..0x3ec22c).
    *(uint64_t *)&DAT_00c26110 = lift_load(&DAT_00c26108, 0, 8);
    *(uint32_t *)&DAT_00c26118 = 0;
    *(uint *)(puVar7 + 0x80) = (uint)(*(int *)(puVar7 + 0x80) == 0);
    uVar13 = *(uint *)(puVar6 + 4);
    sVar5 = 0x140;
    if (*(short *)(puVar7 + 0x1c) != 0x280) {
      sVar5 = *(short *)(puVar7 + 0x1c);
    }
    sVar1 = 0xf0;
    if (puVar7[0x10] == '\0' && *(short *)(puVar7 + 0x1e) != 0x1e0) {
      sVar1 = *(short *)(puVar7 + 0x1e);
    }
    if ((uVar13 >> 5 & 1) == 0) {
      if (*(int *)(puVar9 + 0xc) != 0) {
        if ((uVar13 >> 4 & 1) != 0) {
          xpLibgpu_OffScreenToDrawBuffer();
        }
        *(undefined4 *)(puVar9 + 0xc) = 0;
      }
      if (puVar7[0x30] != '\0') {
        uVar2 = *(undefined4 *)(puVar11 + 0x28);
        *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = puVar11 + 0x18;
        *(undefined4 *)puVar10 = 2;
        glBindFramebuffer(0x8d40,uVar2);
        glGetError();
        uVar2 = **(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        uVar3 = (*(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8))[1];
        glViewport(0,0,uVar2,uVar3);
        glGetError();
        glEnable(0xc11);
        glGetError();
        glScissor(0,0,uVar2,uVar3);
        glGetError();
        glClearColor(0,0,0,0);
        glGetError();
        glClear(0x4000);
        glGetError();
        uVar2 = *(undefined4 *)(puVar11 + 0x10);
        *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = puVar11;
        *(undefined4 *)puVar10 = 2;
        puVar8 = (decltype(puVar8))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        glBindFramebuffer(0x8d40,uVar2);
        glGetError();
        puVar14 = (undefined4 *)(*(undefined4 **)puVar8);
        uVar2 = *puVar14;
        uVar3 = puVar14[1];
        glViewport(0,0,uVar2,uVar3);
        glGetError();
        glEnable(0xc11);
        glGetError();
        glScissor(0,0,uVar2,uVar3);
        glGetError();
        fVar16 = (float)NEON_ucvtf((uint)(byte)puVar7[0x31]);
        fVar18 = (float)NEON_ucvtf((uint)(byte)puVar7[0x32]);
        fVar19 = (float)NEON_ucvtf((uint)(byte)puVar7[0x33]);
        fVar20 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_xpDEnv_00bc38b8)[0x32]);
        glClearColor(fVar16 / 255.0,fVar18 / 255.0,fVar19 / 255.0,fVar20 / 255.0);
        glGetError();
        glClear(0x4000);
        glGetError();
        puVar7 = (decltype(puVar7))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
        if (*(int *)puVar10 != 1) {
          *(undefined4 *)puVar10 = 1;
          glBindFramebuffer(0x8d40,*(undefined4 *)(*(long *)puVar7 + 8));
          glGetError();
          puVar14 = (undefined4 *)(*(undefined4 **)puVar8);
          uVar2 = *puVar14;
          uVar3 = puVar14[1];
          glViewport(0,0,uVar2,uVar3);
          glGetError();
          glEnable(0xc11);
          glGetError();
          glScissor(0,0,uVar2,uVar3);
          glGetError();
        }
      }
      uVar13 = *(uint *)(puVar6 + 4) | 0x10;
      *(uint *)(puVar6 + 4) = uVar13;
    }
    uVar15 = (decltype(uVar15))lift_load(&DAT_009c93c8, 0, 8);
    *(short *)(puVar9 + 0x14) = sVar5;
    *(short *)(puVar9 + 0x16) = sVar1;
    *(undefined8 *)(puVar9 + 0x18) = uVar15;
    *(uint *)(puVar6 + 4) = uVar13 & 0xffffffdf;
  }
  iVar4 = *(int *)(puVar6 + 8);
  if (*(short *)((long)param_1 + 4) == 0x200) {
    if (iVar4 != 3) {
      *(int *)(puVar6 + 0xc) = iVar4;
      uVar17 = (decltype(uVar17))lift_load(&_UNK_009e9be8, 0, 8);
      uVar15 = (decltype(uVar15))lift_load(&_DAT_009e9be0, 0, 8);
      if (((byte)puVar6[4] >> 3 & 1) == 0) {
        *(undefined4 *)(puVar6 + 8) = 3;
        *(undefined8 *)(puVar6 + 0x18) = uVar17;
        *(undefined8 *)(puVar6 + 0x10) = uVar15;
      }
      else {
        *(undefined4 *)(puVar6 + 8) = 4;
      }
    }
  }
  else if (iVar4 == 3) {
    if (((byte)puVar6[4] >> 3 & 1) == 0) {
      uVar13 = *(uint *)(puVar6 + 0xc);
      if (3 < uVar13) {
        return;
      }
      uVar15 = *(undefined8 *)(&DAT_009e9cf8 + (long)(int)uVar13 * 8);
      *(undefined8 *)(puVar6 + 0x10) = *(undefined8 *)(&DAT_009e9cd8 + (long)(int)uVar13 * 8);
      *(undefined8 *)(puVar6 + 0x18) = uVar15;
    }
    else {
      uVar13 = 4;
    }
    *(uint *)(puVar6 + 8) = uVar13;
  }
  return;
}


static lift_fn_register lift_reg_FUN_004ebf38(0x3ebf38UL, (void *)static_cast<void (*)(undefined8 *)>(&FUN_004ebf38));
