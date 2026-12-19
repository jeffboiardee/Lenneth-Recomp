#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// init @ 0x40b65c

/* ss_EffectCache_init(ss::ProjectData const*, lift_string const&, CellCache*) */

void __thiscall
ss_EffectCache_init(EffectCache *self,ProjectData *param_1,void *param_2,CellCache *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  long *plVar20;
  ProjectData *pPVar21;
  long *plVar22;
  undefined8 *puVar23;
  char *pcVar24;
  ushort uVar25;
  ushort uVar26;
  undefined2 uVar27;
  ushort uVar28;
  short sVar29;
  int iVar30;
  int iVar31;
  int iVar32;
  long lVar33;
  undefined4 uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  undefined4 uVar37;
  undefined4 uVar38;
  undefined4 uVar39;
  undefined4 uVar40;
  undefined4 uVar41;
  undefined4 uVar42;
  undefined4 uVar43;
  undefined4 uVar44;
  long lVar45;
  long lVar46;
  long lVar47;
  long lVar48;
  long lVar49;
  long lVar50;
  long lVar51;
  long lVar52;
  long lVar53;
  bool bVar54;
  long *plVar55;
  SsEffectNode *this_00;
  long *__dest;
  long lVar56;
  ProjectData *pPVar57;
  ulong uVar58;
  long lVar59;
  ulong uVar60;
  long *plVar61;
  ProjectData *pPVar62;
  long lVar63;
  long lVar64;
  SimpleTree *pSVar65;
  ulong uVar66;
  ulong uVar67;
    alignas(8) unsigned char frame_1a8[0x18];
  SsEffectNode *local_190;
  lift_string local_188;
  undefined7 uStack_187;
  long *plStack_180;
  long *local_178;
  undefined *local_170;
  long *plStack_168;
  long *local_160;
  long *local_158;
  int local_150;
  undefined4 local_148;
  undefined4 uStack_144;
  long local_140;
  alignas(8) unsigned char aRStack_138[0x10];
    alignas(8) unsigned char frame_128[0x18];
  undefined8 uStack_120;
  int local_110;
    alignas(8) unsigned char frame_108[0x18];
  undefined8 uStack_100;
  byte local_f0;
  undefined8 local_e8;
  void *pvStack_e0;
  byte local_d8;
  undefined8 uStack_d0;
  void *local_c8;
  int local_c0;
  long local_b0;
  
  lVar53 = (decltype(lVar53))lift_load(&DAT_009c9430, 0, 8);
  lVar52 = (decltype(lVar52))lift_load(&DAT_009c9428, 0, 8);
  lVar51 = (decltype(lVar51))lift_load(&DAT_009c9420, 0, 8);
  lVar50 = (decltype(lVar50))lift_load(&DAT_009c9418, 0, 8);
  lVar49 = (decltype(lVar49))lift_load(&DAT_009c9410, 0, 8);
  lVar48 = (decltype(lVar48))lift_load(&DAT_009c9408, 0, 8);
  lVar47 = (decltype(lVar47))lift_load(&DAT_009c9400, 0, 8);
  lVar46 = (decltype(lVar46))lift_load(&DAT_009c93f8, 0, 8);
  lVar45 = (decltype(lVar45))lift_load(&DAT_009c93f0, 0, 8);
  lVar33 = tpidr_el0;
  local_b0 = *(long *)(lVar33 + 0x28);
  if (0 < *(short *)(((unsigned char *)param_1) + 0x20)) {
    iVar30 = *(int *)(((unsigned char *)param_1) + 0x18);
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc3058) + 0x10;
    puVar2 = (*(unsigned char **)&PTR_vtable_00bc13a0) + 0x10;
    puVar3 = (*(unsigned char **)&PTR_vtable_00bc3f38) + 0x10;
    puVar4 = (*(unsigned char **)&PTR_vtable_00bc5fe8) + 0x10;
    puVar5 = (*(unsigned char **)&PTR_vtable_00bc26c0) + 0x10;
    puVar6 = (*(unsigned char **)&PTR_vtable_00bbff58) + 0x10;
    puVar7 = (*(unsigned char **)&PTR_vtable_00bc5130) + 0x10;
    puVar8 = (*(unsigned char **)&PTR_vtable_00bc2d98) + 0x10;
    puVar9 = (*(unsigned char **)&PTR_vtable_00bc5cc0) + 0x10;
    puVar10 = (*(unsigned char **)&PTR_vtable_00bc1d60) + 0x10;
    puVar11 = (*(unsigned char **)&PTR_vtable_00bc2c20) + 0x10;
    puVar12 = (*(unsigned char **)&PTR_vtable_00bc41e0) + 0x10;
    puVar13 = (*(unsigned char **)&PTR_vtable_00bc4008) + 0x10;
    puVar14 = (*(unsigned char **)&PTR_vtable_00bc1810) + 0x10;
    puVar15 = (*(unsigned char **)&PTR_vtable_00bc0e00) + 0x10;
    puVar16 = (*(unsigned char **)&PTR_vtable_00bc2448) + 0x10;
    puVar17 = (*(unsigned char **)&PTR_vtable_00bc10a0) + 0x10;
    puVar18 = (*(unsigned char **)&PTR_vtable_00bc0d48) + 0x10;
    lVar59 = 0;
    puVar19 = (*(unsigned char **)&PTR_vtable_00bc1fc8) + 0x10;
    do {
      plVar55 = (long *)(lift_new(0x70));
      plVar55[4] = 0;
      plVar55[3] = 0;
      pPVar62 = (ProjectData *)(((unsigned char *)param_1) + lVar59 * 0x14 + (long)iVar30);
      *plVar55 = (long)puVar1;
      plVar55[2] = 0;
      plVar55[1] = 0;
      plVar55[8] = 0;
      plVar55[7] = 0;
      plVar55[10] = 0;
      plVar55[9] = 0;
      plVar55[0xc] = 0;
      plVar55[0xb] = 0;
      lift_string_lift_string(&local_188,(char *)(((unsigned char *)param_1) + *(int *)pPVar62));
      if (0 < *(short *)(((unsigned char *)pPVar62) + 0xe)) {
        lVar63 = 0;
        iVar31 = *(int *)(((unsigned char *)pPVar62) + 0x10);
        do {
                    /* try { // try from 0040b96c to 0040b973 has its CatchHandler @ 0040c6d8 */
          this_00 = (SsEffectNode *)(lift_new(0xf0));
                    /* try { // try from 0040b978 to 0040b97b has its CatchHandler @ 0040c6b4 */
          SsEffectNode_SsEffectNode(this_00);
          pPVar21 = (ProjectData *)(((unsigned char *)param_1) + lVar63 * 0x10 + (long)iVar31);
          *(ulong *)(((unsigned char *)this_00) + 0x28) = CONCAT44((int)*(short *)(((unsigned char *)pPVar21) + 2),(int)*(short *)pPVar21)
          ;
          sVar29 = *(short *)(((unsigned char *)pPVar21) + 4);
          ((unsigned char *)this_00)[0x34] = (unsigned char)0x1;
          *(int *)(((unsigned char *)this_00) + 0x30) = (int)sVar29;
          plStack_168 = (long *)0x0;
          local_160 = (long *)0x0;
          local_158 = (long *)0x0;
          local_148 = 0;
          uStack_144 = 0;
          local_140 = 0;
          local_190 = (SsEffectNode *)(this_00);
          local_170 = (undefined *)(puVar19);
                    /* try { // try from 0040b9c4 to 0040b9cb has its CatchHandler @ 0040c6c0 */
          cocos2d_Rect_Rect((Rect *)aRStack_138);
          ((unsigned char *)frame_128)[0] = (unsigned char)0x0;
          uStack_120 = 0;
          (*((void **)((char *)frame_128 + 0x10))) = (void *)0x0;
          local_110 = -1;
          local_c8 = (void *)0x0;
          pvStack_e0 = (void *)0x0;
          local_e8 = 0;
          uStack_d0 = 0;
          local_d8 = 0;
          uStack_100 = 0;
          ((unsigned char *)frame_108)[0] = (unsigned char)0x0;
          local_f0 = 0;
          (*((void **)((char *)frame_108 + 0x10))) = (void *)0x0;
          local_c0 = 0xffffffff;
          local_150 = (int)*(short *)(((unsigned char *)pPVar21) + 6);
          if (-1 < local_150) {
            uVar60 = (ulong)(int)*(short *)(((unsigned char *)pPVar21) + 6);
            lVar56 = *(long *)(((unsigned char *)param_3) + 0x30);
            uVar58 = *(long *)(((unsigned char *)param_3) + 0x38) - lVar56 >> 3;
            if (uVar58 <= uVar60) {
                    /* try { // try from 0040ba20 to 0040bac7 has its CatchHandler @ 0040c6b0 */
              __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                                  "jni/../../../Classes/SS5Player/SS5Player.cpp","getReference",0xb0
                                 );
              lVar56 = *(long *)(((unsigned char *)param_3) + 0x30);
              uVar58 = *(long *)(((unsigned char *)param_3) + 0x38) - lVar56 >> 3;
            }
            if (uVar58 <= uVar60) {
                    /* try { // try from 0040c614 to 0040c61b has its CatchHandler @ 0040c62c */
                    /* WARNING: Subroutine does not return */
              FUN_003ea158("vector");
            }
            plVar61 = (long *)(*(long **)(lVar56 + uVar60 * 8));
            if (plVar61 != (long *)0x0) {
              local_148 = *(undefined4 *)(*plVar61 + 0x14);
              uStack_144 = *(undefined4 *)(*plVar61 + 0x18);
              local_140 = plVar61[1];
              if (((lift_string *)frame_128) !=
                  (lift_string *)
                  (plVar61 + 4)) {
                uVar58 = plVar61[5];
                pcVar24 = (char *)plVar61[6];
                if ((*(byte *)(plVar61 + 4) & 1) == 0) {
                  pcVar24 = (char *)((long)plVar61 + 0x21);
                  uVar58 = (ulong)(*(byte *)(plVar61 + 4) >> 1);
                }
                lift_string_assign(((lift_string *)frame_128),pcVar24,uVar58);
              }
              cocos2d_Rect_assign((Rect *)aRStack_138,(Rect *)(plVar61 + 2));
              local_110 = local_150;
                    /* try { // try from 0040badc to 0040bae3 has its CatchHandler @ 0040c668 */
              lift_string_lift_string
                        ((lift_string
                          *)((SsEffectElementBase **)((char *)frame_1a8 + 0x0)),(char *)(((unsigned char *)param_1) + *(int *)*plVar61));
              pcVar24 = (char *)((ulong)((SsEffectElementBase **)((char *)frame_1a8 + 0x0)) | 1);
              uVar58 = (ulong)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) >> 1 & 0x7f;
              if (((ulong)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) & 1) != 0) {
                pcVar24 = (*((char **)((char *)frame_1a8 + 0x10)));
                uVar58 = (*((ulong *)((char *)frame_1a8 + 0x8)));
              }
                    /* try { // try from 0040bb00 to 0040bb07 has its CatchHandler @ 0040c650 */
              lift_string_assign(((lift_string *)frame_108),pcVar24,uVar58);
              if (((ulong)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) & 1) != 0) {
                lift_delete((*((char **)((char *)frame_1a8 + 0x10))));
              }
            }
          }
          lVar56 = lVar63 * 0x10 + (long)iVar31;
          local_c0 = (int)*(short *)(((unsigned char *)param_1) + lVar56 + 8);
          if (0 < *(short *)(((unsigned char *)param_1) + lVar56 + 10)) {
            iVar32 = *(int *)(((unsigned char *)param_1) + lVar56 + 0xc);
            lVar64 = 0;
            do {
              pPVar21 = (ProjectData *)(((unsigned char *)param_1) + *(int *)(((unsigned char *)param_1) + lVar64 * 4 + (long)iVar32));
              pPVar57 = (ProjectData *)(((unsigned char *)pPVar21) + 4);
              switch(*(undefined4 *)pPVar21) {
              case 1:
                uVar36 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x20);
                uVar44 = *(undefined4 *)pPVar57;
                uVar35 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x24);
                uVar39 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x28);
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x2c);
                uVar43 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                uVar42 = *(undefined4 *)(((unsigned char *)pPVar21) + 0xc);
                uVar41 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x10);
                uVar40 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x14);
                uVar38 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x18);
                uVar37 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x1c);
                    /* try { // try from 0040bc18 to 0040bc1f has its CatchHandler @ 0040c6ec */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x40);
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x20) = uVar36;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x24) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x28) = uVar39;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x2c) = uVar34;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x30) = uVar41;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x34) = uVar40;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x38) = uVar42;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x3c) = uVar44;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar43;
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar2;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar38;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x18) = uVar37;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x1c) = 1;
                if (local_160 < local_158) {
LAB_0040c1f8:
                  *local_160 = (long)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
LAB_0040c200:
                  local_160 = (long *)(local_160 + 1);
                }
                else {
                    /* try { // try from 0040bcb8 to 0040bcc3 has its CatchHandler @ 0040c678 */
                  lift_vector_push_back<SsEffectElementBase*>((void
                              *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                }
                break;
              case 2:
                uVar34 = *(undefined4 *)pPVar57;
                    /* try { // try from 0040c0b4 to 0040c0bb has its CatchHandler @ 0040c6e8 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x10);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar3;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 2;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar34;
                if (local_160 < local_158) {
LAB_0040bb4c:
                  *local_160 = (long)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                  local_160 = (long *)(local_160 + 1);
                }
                else {
                    /* try { // try from 0040c0e0 to 0040c0eb has its CatchHandler @ 0040c674 */
                  lift_vector_push_back<SsEffectElementBase*>((void
                              *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                }
                break;
              case 3:
                uVar34 = *(undefined4 *)pPVar57;
                    /* try { // try from 0040bf88 to 0040bf8f has its CatchHandler @ 0040c6fc */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x10);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar4;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 3;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar34;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040bfb4 to 0040bfbf has its CatchHandler @ 0040c670 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 4:
                uVar35 = *(undefined4 *)pPVar57;
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                    /* try { // try from 0040c018 to 0040c01f has its CatchHandler @ 0040c718 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar5;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 4;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar34;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040c04c to 0040c057 has its CatchHandler @ 0040c66c */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 5:
                uVar37 = *(undefined4 *)pPVar57;
                uVar36 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                uVar35 = *(undefined4 *)(((unsigned char *)pPVar21) + 0xc);
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x10);
                    /* try { // try from 0040bde4 to 0040bdeb has its CatchHandler @ 0040c70c */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x28);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar6;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar53;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar37;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar36;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x18) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x1c) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x20) = uVar34;
                if (local_160 < local_158) {
LAB_0040c158:
                  *local_160 = (long)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                  goto LAB_0040c200;
                }
                    /* try { // try from 0040be2c to 0040be37 has its CatchHandler @ 0040c688 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 6:
                uVar37 = *(undefined4 *)pPVar57;
                uVar36 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                uVar35 = *(undefined4 *)(((unsigned char *)pPVar21) + 0xc);
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x10);
                    /* try { // try from 0040c110 to 0040c117 has its CatchHandler @ 0040c700 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x28);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar7;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar52;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar37;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar36;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x18) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x1c) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x20) = uVar34;
                if (local_160 < local_158) goto LAB_0040c158;
                    /* try { // try from 0040c338 to 0040c343 has its CatchHandler @ 0040c684 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 7:
                uVar35 = *(undefined4 *)pPVar57;
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                    /* try { // try from 0040c224 to 0040c22b has its CatchHandler @ 0040c6f0 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar8;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 7;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar34;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040c258 to 0040c263 has its CatchHandler @ 0040c680 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 8:
                uVar35 = *(undefined4 *)pPVar57;
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                    /* try { // try from 0040c06c to 0040c073 has its CatchHandler @ 0040c710 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar34;
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar9;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar51;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040c09c to 0040c0a7 has its CatchHandler @ 0040c67c */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 9:
                uVar35 = *(undefined4 *)pPVar57;
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                    /* try { // try from 0040c2f8 to 0040c2ff has its CatchHandler @ 0040c704 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar34;
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar10;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar50;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040c328 to 0040c333 has its CatchHandler @ 0040c698 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 10:
                uVar25 = *(ushort *)pPVar57;
                uVar26 = *(ushort *)(((unsigned char *)pPVar21) + 6);
                uVar27 = *(undefined2 *)(((unsigned char *)pPVar21) + 8);
                uVar28 = *(ushort *)(((unsigned char *)pPVar21) + 10);
                    /* try { // try from 0040bf10 to 0040bf17 has its CatchHandler @ 0040c6f4 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar11;
                uVar67 = (ulong)CONCAT24(uVar27,(uint)uVar25) & 0xff000000ff00;
                uVar60 = (ulong)CONCAT24(uVar27,(uint)uVar25) & 0xff000000ff;
                uVar66 = (ulong)CONCAT24(uVar28,(uint)uVar26) & 0xff000000ff;
                uVar58 = (ulong)CONCAT42((uint)uVar28 << 0x10,uVar26) & 0xff000000ff00;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar49;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) =
                     CONCAT17((char)(uVar58 >> 0x28),
                              CONCAT16((char)(uVar60 >> 0x20),
                                       CONCAT15((char)(uVar67 >> 0x28),
                                                CONCAT14((char)(uVar66 >> 0x20),
                                                         CONCAT13((char)(uVar58 >> 8),
                                                                  CONCAT12((char)uVar60,
                                                                           CONCAT11((char)(uVar67 >>
                                                                                          8),(char)
                                                  uVar66)))))));
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040bf70 to 0040bf7b has its CatchHandler @ 0040c690 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0xb:
                uVar25 = *(ushort *)pPVar57;
                uVar26 = *(ushort *)(((unsigned char *)pPVar21) + 6);
                uVar27 = *(undefined2 *)(((unsigned char *)pPVar21) + 8);
                uVar28 = *(ushort *)(((unsigned char *)pPVar21) + 10);
                    /* try { // try from 0040c278 to 0040c27f has its CatchHandler @ 0040c714 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar12;
                uVar67 = (ulong)CONCAT24(uVar27,(uint)uVar25) & 0xff000000ff00;
                uVar60 = (ulong)CONCAT24(uVar27,(uint)uVar25) & 0xff000000ff;
                uVar66 = (ulong)CONCAT24(uVar28,(uint)uVar26) & 0xff000000ff;
                uVar58 = (ulong)CONCAT42((uint)uVar28 << 0x10,uVar26) & 0xff000000ff00;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar48;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) =
                     CONCAT17((char)(uVar58 >> 0x28),
                              CONCAT16((char)(uVar60 >> 0x20),
                                       CONCAT15((char)(uVar67 >> 0x28),
                                                CONCAT14((char)(uVar66 >> 0x20),
                                                         CONCAT13((char)(uVar58 >> 8),
                                                                  CONCAT12((char)uVar60,
                                                                           CONCAT11((char)(uVar67 >>
                                                                                          8),(char)
                                                  uVar66)))))));
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040c2d8 to 0040c2e3 has its CatchHandler @ 0040c6ac */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0xc:
                uVar35 = *(undefined4 *)pPVar57;
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                    /* try { // try from 0040bd84 to 0040bd8b has its CatchHandler @ 0040c708 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar34;
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar13;
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar47;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040bdb4 to 0040bdbf has its CatchHandler @ 0040c6a8 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0xd:
                uVar39 = *(undefined4 *)pPVar57;
                uVar38 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                uVar35 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x10);
                uVar37 = *(undefined4 *)(((unsigned char *)pPVar21) + 0xc);
                uVar36 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x14);
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x18);
                    /* try { // try from 0040be84 to 0040be8b has its CatchHandler @ 0040c6f8 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x30);
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar46;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x18) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x1c) = uVar37;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x28) = uVar36;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x2c) = uVar34;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x20) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x24) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar39;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar38;
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar14;
                if (local_160 < local_158) goto LAB_0040c1f8;
                    /* try { // try from 0040bee0 to 0040beeb has its CatchHandler @ 0040c6a4 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0xe:
                uVar39 = *(undefined4 *)pPVar57;
                uVar38 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                uVar35 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x10);
                uVar37 = *(undefined4 *)(((unsigned char *)pPVar21) + 0xc);
                uVar36 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x14);
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 0x18);
                    /* try { // try from 0040c19c to 0040c1a3 has its CatchHandler @ 0040c728 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x30);
                *(long *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = lVar45;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x18) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x1c) = uVar37;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x28) = uVar36;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x2c) = uVar34;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x20) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x24) = 1;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar39;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar38;
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar15;
                if (local_160 < local_158) goto LAB_0040c1f8;
                    /* try { // try from 0040c354 to 0040c35f has its CatchHandler @ 0040c6a0 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0xf:
                uVar36 = *(undefined4 *)pPVar57;
                uVar35 = *(undefined4 *)(((unsigned char *)pPVar21) + 8);
                uVar34 = *(undefined4 *)(((unsigned char *)pPVar21) + 0xc);
                    /* try { // try from 0040bd28 to 0040bd2f has its CatchHandler @ 0040c724 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x18);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar16;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 0xf;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar36;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x10) = uVar35;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0x14) = uVar34;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040bd60 to 0040bd6b has its CatchHandler @ 0040c69c */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0x10:
                uVar34 = *(undefined4 *)pPVar57;
                    /* try { // try from 0040bfcc to 0040bfd3 has its CatchHandler @ 0040c720 */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x10);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar17;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 0x10;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 0xc) = uVar34;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040bff8 to 0040c003 has its CatchHandler @ 0040c694 */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
                break;
              case 0x11:
                    /* try { // try from 0040bcd8 to 0040bcdf has its CatchHandler @ 0040c71c */
                (*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = (SsEffectElementBase *)lift_new(0x10);
                *(undefined **)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0))) = puVar18;
                *(undefined4 *)(((unsigned char *)(*((SsEffectElementBase **)((char *)frame_1a8 + 0x0)))) + 8) = 0x11;
                if (local_160 < local_158) goto LAB_0040bb4c;
                    /* try { // try from 0040bd00 to 0040bd0b has its CatchHandler @ 0040c68c */
                lift_vector_push_back<SsEffectElementBase*>((void
                            *)&plStack_168,((SsEffectElementBase **)((char *)frame_1a8 + 0x0)));
              }
              lVar64 = lVar64 + 1;
            } while (lVar64 < *(short *)(((unsigned char *)param_1) + lVar56 + 10));
          }
                    /* try { // try from 0040c37c to 0040c3af has its CatchHandler @ 0040c72c */
          ss_SsEffectBehavior_assign((SsEffectBehavior *)(((unsigned char *)local_190) + 0x38),(SsEffectBehavior *)&local_170);
          puVar23 = (undefined8 *)plVar55[3];
          if (puVar23 == (undefined8 *)plVar55[4]) {
            lift_vector_push_back<SsEffectNode*>((void *)
                       (plVar55 + 2),&local_190);
          }
          else {
            *puVar23 = (undefined8)(local_190);
            plVar55[3] = (long)(puVar23 + 1);
          }
          local_170 = (*(unsigned char **)&PTR_vtable_00bc1fc8) + 0x10;
          if ((local_d8 & 1) != 0) {
            lift_delete(local_c8);
          }
          if ((local_f0 & 1) != 0) {
            lift_delete(pvStack_e0);
          }
          if (((byte)((unsigned char *)frame_108)[0] & 1) != 0) {
            lift_delete((*((void **)((char *)frame_108 + 0x10))));
          }
          if (((byte)((unsigned char *)frame_128)[0] & 1) != 0) {
            lift_delete((*((void **)((char *)frame_128 + 0x10))));
          }
          if (plStack_168 != (long *)0x0) {
            local_160 = (long *)(plStack_168);
            lift_delete(plStack_168);
          }
          lVar63 = lVar63 + 1;
        } while (lVar63 < *(short *)(((unsigned char *)pPVar62) + 0xe));
      }
      plVar61 = (long *)plVar55[2];
      lVar63 = plVar55[3];
      if ((lVar63 - (long)plVar61 != 0) &&
         (plVar55[1] = *plVar61, 1 < (ulong)(lVar63 - (long)plVar61 >> 3))) {
        uVar58 = 1;
        do {
          pSVar65 = (SimpleTree *)plVar61[uVar58];
          if (-1 < *(int *)(((unsigned char *)pSVar65) + 0x2c)) {
            lVar63 = plVar61[*(int *)(((unsigned char *)pSVar65) + 0x2c)];
            if (*(SimpleTree **)(lVar63 + 0x10) == (SimpleTree *)0x0) {
              *(SimpleTree **)(lVar63 + 0x10) = pSVar65;
            }
            else {
                    /* try { // try from 0040c484 to 0040c48b has its CatchHandler @ 0040c64c */
              SimpleTree_addSiblingEnd(*(SimpleTree **)(lVar63 + 0x10),pSVar65);
            }
            *(long *)(((unsigned char *)pSVar65) + 8) = lVar63;
            plVar61 = (long *)plVar55[2];
            lVar63 = plVar55[3];
          }
          uVar58 = uVar58 + 1;
        } while (uVar58 < (ulong)(lVar63 - (long)plVar61 >> 3));
      }
      lVar63 = lVar59 * 0x14 + (long)iVar30;
      *(int *)(plVar55 + 5) = (int)*(short *)(((unsigned char *)param_1) + lVar63 + 8);
      *(bool *)((long)plVar55 + 0x2c) = *(short *)(((unsigned char *)param_1) + lVar63 + 6) != 0;
      bVar54 = ((*(byte *)&local_188) & 1) != 0;
      plVar61 = (long *)((ulong)&local_188 | 1);
      if (bVar54) {
        plVar61 = (long *)(local_178);
      }
      *(int *)(plVar55 + 6) = (int)*(short *)(((unsigned char *)param_1) + lVar63 + 4);
      plVar22 = (long *)(ulong)((*(byte *)&local_188) >> 1);
      if (bVar54) {
        plVar22 = (long *)(plStack_180);
      }
                    /* try { // try from 0040c4e4 to 0040c4e7 has its CatchHandler @ 0040c648 */
      lift_string_assign((lift_string *)
             (plVar55 + 10),(char *)plVar61,(ulong)plVar22);
      plVar22 = (long *)(local_178);
      plVar61 = (long *)(plStack_180);
      lVar63 = lVar59 * 0x14 + (long)iVar30;
      plStack_168 = (long *)0x0;
      local_160 = (long *)0x0;
      plVar55[0xd] = CONCAT44((int)*(short *)(((unsigned char *)param_1) + lVar63 + 0xc),
                              (int)*(short *)(((unsigned char *)param_1) + lVar63 + 10));
      local_170 = (undefined *)0x0;
      if (((*(byte *)&local_188) & 1) == 0) {
        local_170 = (undefined *)lift_load(&local_188, 0, 8);
        plStack_168 = (long *)(plStack_180);
        local_160 = (long *)(local_178);
      }
      else {
        if ((long *)0xffffffffffffffef < plStack_180) {
                    /* try { // try from 0040c61c to 0040c623 has its CatchHandler @ 0040c628 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        if (plStack_180 < (long *)0x17) {
          local_170 = (undefined *)(ulong)(byte)((long)(uintptr_t)plStack_180 << 1);
          __dest = (long *)((ulong)&local_170 | 1);
          if (plStack_180 != (long *)0x0) goto LAB_0040c574;
        }
        else {
          plVar20 = (long *)(plStack_180 + 2);
                    /* try { // try from 0040c55c to 0040c563 has its CatchHandler @ 0040c630 */
          __dest = (long *)(lift_new((ulong)plVar20 & 0xfffffffffffffff0));
          local_170 = (undefined *)((ulong)plVar20 & 0xfffffffffffffff0 | 1);
          plStack_168 = (long *)(plVar61);
          local_160 = (long *)(__dest);
LAB_0040c574:
          memcpy(__dest,plVar22,(size_t)plVar61);
        }
        *(undefined1 *)((long)__dest + (long)plVar61) = 0;
      }
                    /* try { // try from 0040c59c to 0040c5ab has its CatchHandler @ 0040c634 */
      local_158 = (long *)(plVar55);
      lift_tree_emplace_unique_key_args((void
                  *)self,(void *)&local_170,(pair_conflict *)&local_170);
      if (((ulong)local_170 & 1) != 0) {
        lift_delete(local_160);
      }
      if (((*(byte *)&local_188) & 1) != 0) {
        lift_delete(local_178);
      }
      lVar59 = lVar59 + 1;
    } while (lVar59 < *(short *)(((unsigned char *)param_1) + 0x20));
  }
  if (*(long *)(lVar33 + 0x28) != local_b0) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_EffectCache_init(0x30b65cUL, (void *)static_cast<void (*)(EffectCache *, ProjectData *, void *, CellCache *)>(&ss_EffectCache_init));
