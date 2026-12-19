#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_info @ 0x95cf9c

void lift_c_png_read_info(long param_1,long param_2) LIFT_C_LABEL("png_read_info");
void lift_c_png_read_info(long param_1,long param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  if ((param_1 != 0) && (param_2 != 0)) {
    png_read_sig();
    while( true ) {
      while( true ) {
        uVar2 = (decltype(uVar2))png_read_chunk_header(param_1);
        iVar1 = *(int *)(param_1 + 0x250);
        uVar4 = *(uint *)(param_1 + 0x164);
        if (iVar1 == 0x49444154) break;
        if ((uVar4 >> 2 & 1) != 0) {
          *(uint *)(param_1 + 0x164) = uVar4 | 8;
        }
        if (iVar1 == 0x49484452) {
          png_handle_IHDR(param_1,param_2);
        }
        else if (iVar1 == 0x49454e44) {
          png_handle_IEND(param_1,param_2);
        }
        else {
          iVar3 = png_chunk_unknown_handling(param_1,iVar1);
          if (iVar3 == 0) {
            if (iVar1 != 0x504c5445) goto LAB_0095d044;
            png_handle_PLTE(param_1,param_2);
          }
          else {
            png_handle_unknown(param_1,param_2,uVar2,iVar3);
            if (iVar1 == 0x504c5445) {
              *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 2;
            }
          }
        }
      }
      if ((uVar4 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
        png_chunk_error(param_1,"Missing IHDR before IDAT");
      }
      if ((*(char *)(param_1 + 0x2af) == '\x03') && ((uVar4 >> 1 & 1) == 0)) {
                    /* WARNING: Subroutine does not return */
        png_chunk_error(param_1,"Missing PLTE before IDAT");
      }
      if ((uVar4 >> 3 & 1) != 0) {
        png_chunk_benign_error(param_1,"Too many IDATs found");
        uVar4 = *(uint *)(param_1 + 0x164);
      }
      *(uint *)(param_1 + 0x164) = uVar4 | 4;
      iVar3 = png_chunk_unknown_handling(param_1,0x49444154);
      if (iVar3 != 0) break;
LAB_0095d044:
      if (iVar1 == 0x49444154) {
        *(undefined4 *)(param_1 + 0x290) = uVar2;
        return;
      }
      if (iVar1 == 0x624b4744) {
        png_handle_bKGD(param_1,param_2);
      }
      else if (iVar1 == 0x6348524d) {
        png_handle_cHRM(param_1,param_2);
      }
      else if (iVar1 == 0x67414d41) {
        png_handle_gAMA(param_1,param_2);
      }
      else if (iVar1 == 0x68495354) {
        png_handle_hIST(param_1,param_2);
      }
      else if (iVar1 == 0x6f464673) {
        png_handle_oFFs(param_1,param_2);
      }
      else if (iVar1 == 0x7043414c) {
        png_handle_pCAL(param_1,param_2);
      }
      else if (iVar1 == 0x7343414c) {
        png_handle_sCAL(param_1,param_2);
      }
      else if (iVar1 == 0x70485973) {
        png_handle_pHYs(param_1,param_2);
      }
      else if (iVar1 == 0x73424954) {
        png_handle_sBIT(param_1,param_2);
      }
      else if (iVar1 == 0x73524742) {
        png_handle_sRGB(param_1,param_2);
      }
      else if (iVar1 == 0x69434350) {
        png_handle_iCCP(param_1,param_2);
      }
      else if (iVar1 == 0x73504c54) {
        png_handle_sPLT(param_1,param_2);
      }
      else if (iVar1 == 0x74455874) {
        png_handle_tEXt(param_1,param_2);
      }
      else if (iVar1 == 0x74494d45) {
        png_handle_tIME(param_1,param_2);
      }
      else if (iVar1 == 0x74524e53) {
        png_handle_tRNS(param_1,param_2);
      }
      else if (iVar1 == 0x7a545874) {
        png_handle_zTXt(param_1,param_2);
      }
      else if (iVar1 == 0x69545874) {
        png_handle_iTXt(param_1,param_2);
      }
      else {
        png_handle_unknown();
      }
    }
    png_handle_unknown(param_1,param_2,uVar2,iVar3);
    *(undefined4 *)(param_1 + 0x290) = 0;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_info_85cf9c(0x85cf9cUL, (void *)static_cast<void (*)(long, long)>(&lift_c_png_read_info));
