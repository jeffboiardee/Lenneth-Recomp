#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_end @ 0x95f470

/* WARNING: Type propagation algorithm not settling */

void lift_c_png_read_end(long param_1,long param_2) LIFT_C_LABEL("png_read_end");
void lift_c_png_read_end(long param_1,long param_2)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (param_1 != 0) {
    iVar3 = png_chunk_unknown_handling(param_1,0x49444154);
    if (iVar3 == 0) {
      png_read_finish_IDAT(param_1);
      cVar2 = *(char *)(param_1 + 0x2af);
    }
    else {
      cVar2 = *(char *)(param_1 + 0x2af);
    }
    if ((cVar2 == '\x03') && ((int)(uint)*(ushort *)(param_1 + 0x2a0) < *(int *)(param_1 + 0x2a4)))
    {
      png_benign_error(param_1,"Read palette index exceeding num_palette");
    }
    do {
      while( true ) {
        iVar4 = png_read_chunk_header(param_1);
        iVar3 = *(int *)(param_1 + 0x250);
        if (iVar3 != 0x49454e44) break;
        png_handle_IEND(param_1,param_2);
        uVar1 = *(uint *)(param_1 + 0x164);
joined_r0x0095f768:
        if ((uVar1 >> 4 & 1) != 0) {
          return;
        }
      }
      if (iVar3 == 0x49484452) {
        png_handle_IHDR(param_1,param_2);
        uVar1 = *(uint *)(param_1 + 0x164);
        goto joined_r0x0095f768;
      }
      if (param_2 != 0) {
        iVar5 = png_chunk_unknown_handling(param_1,iVar3);
        if (iVar5 == 0) {
          if (iVar3 == 0x49444154) {
            if ((iVar4 != 0) || ((*(uint *)(param_1 + 0x164) >> 0xd & 1) != 0)) {
              png_benign_error(param_1,"Too many IDATs found");
            }
            goto LAB_0095f6b8;
          }
          if (iVar3 == 0x504c5445) {
            png_handle_PLTE(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else if (iVar3 == 0x624b4744) {
            png_handle_bKGD(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else if (iVar3 == 0x6348524d) {
            png_handle_cHRM(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else if (iVar3 == 0x67414d41) {
            png_handle_gAMA(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else if (iVar3 == 0x68495354) {
            png_handle_hIST(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else if (iVar3 == 0x6f464673) {
            png_handle_oFFs(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else if (iVar3 == 0x7043414c) {
            png_handle_pCAL(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
          else {
            if (iVar3 != 0x7343414c) {
              if (iVar3 == 0x70485973) {
                png_handle_pHYs(param_1,param_2);
                uVar1 = *(uint *)(param_1 + 0x164);
              }
              else if (iVar3 == 0x73424954) {
                png_handle_sBIT(param_1,param_2);
                uVar1 = *(uint *)(param_1 + 0x164);
              }
              else if (iVar3 == 0x73524742) {
                png_handle_sRGB(param_1,param_2);
                uVar1 = *(uint *)(param_1 + 0x164);
              }
              else {
                if (iVar3 != 0x69434350) {
                  if (iVar3 == 0x73504c54) {
                    png_handle_sPLT(param_1,param_2);
                    uVar1 = *(uint *)(param_1 + 0x164);
                  }
                  else if (iVar3 == 0x74455874) {
                    png_handle_tEXt(param_1,param_2);
                    uVar1 = *(uint *)(param_1 + 0x164);
                  }
                  else if (iVar3 == 0x74494d45) {
                    png_handle_tIME(param_1,param_2);
                    uVar1 = *(uint *)(param_1 + 0x164);
                  }
                  else {
                    if (iVar3 != 0x74524e53) {
                      if (iVar3 == 0x7a545874) {
                        png_handle_zTXt(param_1,param_2);
                        uVar1 = *(uint *)(param_1 + 0x164);
                      }
                      else if (iVar3 == 0x69545874) {
                        png_handle_iTXt(param_1,param_2);
                        uVar1 = *(uint *)(param_1 + 0x164);
                      }
                      else {
                        png_handle_unknown();
                        uVar1 = *(uint *)(param_1 + 0x164);
                      }
                      goto joined_r0x0095f918;
                    }
                    png_handle_tRNS(param_1,param_2);
                    uVar1 = *(uint *)(param_1 + 0x164);
                  }
                  goto joined_r0x0095f768;
                }
                png_handle_iCCP(param_1,param_2);
                uVar1 = *(uint *)(param_1 + 0x164);
              }
              goto joined_r0x0095f918;
            }
            png_handle_sCAL(param_1,param_2);
            uVar1 = *(uint *)(param_1 + 0x164);
          }
        }
        else if (iVar3 == 0x49444154) {
          if ((iVar4 != 0) || ((*(uint *)(param_1 + 0x164) >> 0xd & 1) != 0)) {
            png_benign_error(param_1,"Too many IDATs found");
          }
          png_handle_unknown(param_1,param_2,iVar4,iVar5);
          uVar1 = *(uint *)(param_1 + 0x164);
        }
        else {
          png_handle_unknown(param_1,param_2);
          uVar1 = *(uint *)(param_1 + 0x164);
          if (iVar3 == 0x504c5445) {
            *(uint *)(param_1 + 0x164) = uVar1 | 2;
          }
        }
        goto joined_r0x0095f768;
      }
LAB_0095f6b8:
      png_crc_finish(param_1,iVar4);
      uVar1 = *(uint *)(param_1 + 0x164);
joined_r0x0095f918:
    } while ((uVar1 >> 4 & 1) == 0);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_end_85f470(0x85f470UL, (void *)static_cast<void (*)(long, long)>(&lift_c_png_read_end));
