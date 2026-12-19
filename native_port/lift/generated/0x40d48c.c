#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x40d48c

/* ss_AnimeCache_init(ss::ProjectData const*) */

void __thiscall ss_AnimeCache_init(AnimeCache *self,ProjectData *param_1)

{
  ProjectData *pPVar1;
  ProjectData *__s;
  ProjectData *__s_00;
  void *pvVar2;
  int iVar3;
  long lVar4;
  ulong __n;
  lift_string *this_00;
  size_t sVar5;
  void *pvVar6;
  short sVar7;
  long lVar8;
  long lVar9;
  void *pvVar10;
  ulong uVar11;
  ProjectData *pPVar12;
    alignas(8) unsigned char frame_c0[0x20];
    alignas(8) unsigned char frame_98[0x18];
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  sVar7 = *(short *)(((unsigned char *)param_1) + 0x1e);
  if (0 < sVar7) {
    iVar3 = *(int *)(((unsigned char *)param_1) + 0x14);
    lVar8 = 0;
    pvVar10 = (void *)((ulong)((ulong *)((char *)frame_c0 + 0x0)) | 1);
    do {
      pPVar1 = (ProjectData *)(((unsigned char *)param_1) + lVar8 * 0x10 + (long)iVar3);
      if (0 < *(short *)(((unsigned char *)pPVar1) + 0xe)) {
        lVar9 = 0;
        __s = (ProjectData *)(((unsigned char *)param_1) + *(int *)pPVar1);
        pPVar12 = (ProjectData *)(((unsigned char *)param_1) + *(int *)(((unsigned char *)pPVar1) + 8));
        do {
          __s_00 = (ProjectData *)(((unsigned char *)param_1) + *(int *)pPVar12);
          this_00 = (lift_string *)(lift_new(0x40));
          *(undefined8 *)(((unsigned char *)this_00) + 8) = 0;
          *(undefined8 *)this_00 = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x18) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x28) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x38) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x30) = 0;
          sVar5 = strlen((char *)__s);
          lift_string_assign(this_00,(char *)__s,sVar5);
          sVar5 = strlen((char *)__s_00);
          lift_string_assign(((unsigned char *)this_00) + 0x18,(char *)__s_00,sVar5);
          *(ProjectData **)(((unsigned char *)this_00) + 0x30) = pPVar12;
          *(ProjectData **)(((unsigned char *)this_00) + 0x38) = pPVar1;
          lift_string_lift_string
                    ((lift_string
                      *)((ulong *)((char *)frame_c0 + 0x0)),(char *)__s);
                    /* try { // try from 0040d5e4 to 0040d5ef has its CatchHandler @ 0040d780 */
          lift_string_lift_string(((lift_string *)frame_98),(char *)__s_00);
          pvVar2 = pvVar10;
          if (((*((ulong *)((char *)frame_c0 + 0x0))) & 1) != 0) {
            pvVar2 = (*((void **)((char *)frame_c0 + 0x10)));
          }
          pvVar6 = (void *)((ulong)((lift_string *)frame_98) | 1);
          if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
            pvVar6 = (*((void **)((char *)frame_98 + 0x10)));
          }
                    /* try { // try from 0040d610 to 0040d61b has its CatchHandler @ 0040d790 */
          cocos2d_StringUtils_format("%s/%s",((byte *)((char *)frame_80 + 0x0)),pvVar2,pvVar6);
          if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
            lift_delete((*((void **)((char *)frame_98 + 0x10))));
          }
          if (((*((ulong *)((char *)frame_c0 + 0x0))) & 1) != 0) {
            lift_delete((*((void **)((char *)frame_c0 + 0x10))));
          }
          pvVar2 = (*((void **)((char *)frame_80 + 0x10)));
          __n = (*((ulong *)((char *)frame_80 + 0x8)));
          (*((ulong *)((char *)frame_c0 + 0x8))) = 0;
          (*((void **)((char *)frame_c0 + 0x10))) = (void *)0x0;
          (*((ulong *)((char *)frame_c0 + 0x0))) = 0;
          if (((*((byte *)((char *)frame_80 + 0x0))) & 1) == 0) {
            (*((ulong *)((char *)frame_c0 + 0x0))) = lift_load(((byte *)((char *)frame_80 + 0x0)), 0, 8);
            (*((ulong *)((char *)frame_c0 + 0x8))) = (*((ulong *)((char *)frame_80 + 0x8)));
            (*((void **)((char *)frame_c0 + 0x10))) = (*((void **)((char *)frame_80 + 0x10)));
          }
          else {
            if (0xffffffffffffffef < (*((ulong *)((char *)frame_80 + 0x8)))) {
                    /* try { // try from 0040d73c to 0040d743 has its CatchHandler @ 0040d748 */
                    /* WARNING: Subroutine does not return */
              lift_unreachable();
            }
            if ((*((ulong *)((char *)frame_80 + 0x8))) < 0x17) {
              (*((ulong *)((char *)frame_c0 + 0x0))) = (ulong)(byte)((int)(*((ulong *)((char *)frame_80 + 0x8))) << 1);
              pvVar6 = pvVar10;
              if ((*((ulong *)((char *)frame_80 + 0x8))) != 0) goto LAB_0040d6b4;
            }
            else {
              uVar11 = (*((ulong *)((char *)frame_80 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 0040d698 to 0040d69f has its CatchHandler @ 0040d74c */
              pvVar6 = (decltype(pvVar6))lift_new(uVar11);
              (*((ulong *)((char *)frame_c0 + 0x0))) = uVar11 | 1;
              (*((ulong *)((char *)frame_c0 + 0x8))) = __n;
              (*((void **)((char *)frame_c0 + 0x10))) = pvVar6;
LAB_0040d6b4:
              memcpy(pvVar6,pvVar2,__n);
            }
            *(undefined1 *)((long)pvVar6 + __n) = 0;
          }
                    /* try { // try from 0040d6d4 to 0040d6e3 has its CatchHandler @ 0040d75c */
          (*((lift_string **)((char *)frame_c0 + 0x18))) = this_00;
          lift_tree_emplace_unique_key_args((void
                      *)self,(void *)((ulong *)((char *)frame_c0 + 0x0)),(pair_conflict *)((ulong *)((char *)frame_c0 + 0x0)));
          if (((*((ulong *)((char *)frame_c0 + 0x0))) & 1) != 0) {
            lift_delete((*((void **)((char *)frame_c0 + 0x10))));
          }
          if (((*((byte *)((char *)frame_80 + 0x0))) & 1) != 0) {
            lift_delete((*((void **)((char *)frame_80 + 0x10))));
          }
          lVar9 = lVar9 + 1;
          pPVar12 = (ProjectData *)(((unsigned char *)pPVar12) + 0x28);
        } while (lVar9 < *(short *)(((unsigned char *)pPVar1) + 0xe));
        sVar7 = *(short *)(((unsigned char *)param_1) + 0x1e);
      }
      lVar8 = lVar8 + 1;
    } while (lVar8 < sVar7);
  }
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_AnimeCache_init(0x30d48cUL, (void *)static_cast<void (*)(AnimeCache *, ProjectData *)>(&ss_AnimeCache_init));
