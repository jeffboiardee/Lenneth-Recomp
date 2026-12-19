#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void _saveBinary(unsigned char *, int, char *, int);
// OverWriteSystemSaveData @ 0x424dd8

/* CVPDataBase_OverWriteSystemSaveData(int, void*) */

undefined8 __thiscall
CVPDataBase_OverWriteSystemSaveData(CVPDataBase *self,int param_1,void *param_2)

{
  uchar *__dest;
  
  __dest = (uchar *)(malloc(0x594));
  memcpy(__dest,param_2,0x594);
  _saveBinary(__dest,0x594,"VP_SYSTEMDATA",0);
  return 1;
}


static lift_fn_register lift_reg_CVPDataBase_OverWriteSystemSaveData(0x324dd8UL, (void *)static_cast<undefined8 (*)(CVPDataBase *, int, void *)>(&CVPDataBase_OverWriteSystemSaveData));
