#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeAllEventListeners @ 0x840c00

/* cocos2d_EventDispatcher_removeAllEventListeners() */

void __thiscall cocos2d_EventDispatcher_removeAllEventListeners(EventDispatcher *self)

{
  alignas(8) unsigned char bVar1[0x18];
  long lVar2;
  void *pbVar3;
  void *pbVar4;
  void *pbVar5;
  undefined8 *puVar6;
  void *pbVar7;
  EventDispatcher *pEVar8;
  long lVar9;
  long lVar10;
  void *pvVar11;
  byte bVar12;
  long *plVar13;
  void *local_70;
  void *local_68;
  lift_string *pbStack_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  local_68 = (void *)0x0;
  pbStack_60 = (lift_string *)0x0
  ;
  local_70 = (void *)0x0;
                    /* try { // try from 00840c38 to 00840c3f has its CatchHandler @ 00840dd0 */
  std::
  vector<lift_string,std::allocator<lift_string>>
  ::reserve((void
             *)&local_70,*(ulong *)(((unsigned char *)self) + 0x28));
  plVar13 = (long *)(*(long **)(((unsigned char *)self) + 0x20));
  if (plVar13 == (long *)0x0) {
    bVar12 = 1;
    pbVar3 = (void *)(local_70);
    pbVar4 = (void *)(local_68);
  }
  else {
    bVar12 = 1;
    do {
      pbVar3 = (void *)(plVar13 + 2);
                    /* try { // try from 00840c68 to 00840c73 has its CatchHandler @ 00840df0 */
      pEVar8 = (EventDispatcher *)
               std::
               __tree<lift_string,std::less<lift_string>,std::allocator<lift_string>>
               ::
               find<lift_string>
                         ((void
                           *)(((unsigned char *)self) + 0x130),pbVar3);
      pbVar4 = (void *)(local_68);
      if ((void *)(((unsigned char *)self) + 0x138) == (void *)pEVar8) {
        if (local_68 == (void *)pbStack_60) {
                    /* try { // try from 00840ca0 to 00840cab has its CatchHandler @ 00840dd4 */
          lift_vector_push_back<lift_string>((void
                      *)&local_70,pbVar3);
        }
        else {
                    /* try { // try from 00840c88 to 00840c93 has its CatchHandler @ 00840dd8 */
          lift_string_basic_string((lift_string
                        *)local_68,pbVar3);
          local_68 = (void *)((char *)pbVar4 + 0x18);
        }
      }
      else {
        bVar12 = 0;
      }
      plVar13 = (long *)*plVar13;
      pbVar3 = (void *)(local_70);
      pbVar4 = (void *)(local_68);
    } while (plVar13 != (long *)0x0);
  }
  for (; pbVar7 = (void *)(local_68, pbVar3 != local_68); pbVar3 = (char *)pbVar3 + 0x18) {
    local_68 = (void *)(pbVar4);
                    /* try { // try from 00840cc0 to 00840ccb has its CatchHandler @ 00840dec */
    cocos2d_EventDispatcher_removeEventListenersForListenerID(self,pbVar3);
    pbVar4 = (void *)(local_68);
    local_68 = (void *)(pbVar7);
  }
  local_68 = (void *)(pbVar4);
  if (((*(int *)(((unsigned char *)self) + 0x120) == 0) && (!(bool)(bVar12 ^ 1))) && (*(long *)(((unsigned char *)self) + 0x28) != 0)) {
    puVar6 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x20));
    while (puVar6 != (void *)0x0) {
      pvVar11 = (void *)*puVar6;
      if ((*(byte *)(puVar6 + 2) & 1) != 0) {
        lift_delete((void *)puVar6[4]);
      }
      lift_delete(puVar6);
      puVar6 = (undefined8 *)(pvVar11);
    }
    lVar9 = *(long *)(((unsigned char *)self) + 0x18);
    *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
    if (lVar9 != 0) {
      lVar10 = 0;
      do {
        *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar10 * 8) = 0;
        lVar10 = lVar10 + 1;
      } while (lVar9 != lVar10);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  }
  pbVar3 = (void *)(local_70);
  if (local_70 != (void *)0x0) {
    if (local_68 != local_70) {
      lift_store(&bVar1, (uint64_t)(local_68[-0x18]));
      pbVar7 = (void *)((char *)local_68 + -0x18);
      pbVar4 = (void *)(local_68);
      while( true ) {
        pbVar5 = (void *)(pbVar7);
        if (((byte)lift_load(&bVar1, 0, 1) & 1) != 0) {
          lift_delete(*(void **)((char *)pbVar4 + -8));
        }
        if (pbVar3 == pbVar5) break;
        lift_store(&bVar1, (uint64_t)(pbVar5[-0x18]));
        pbVar7 = (void *)((char *)pbVar5 + -0x18);
        pbVar4 = (void *)(pbVar5);
      }
    }
    local_68 = (void *)(pbVar3);
    lift_delete(local_70);
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_removeAllEventListeners(0x740c00UL, (void *)static_cast<void (*)(EventDispatcher *)>(&cocos2d_EventDispatcher_removeAllEventListeners));
