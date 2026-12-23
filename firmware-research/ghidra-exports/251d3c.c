
undefined4 FUN_ram_00251d3c(int param_1,int param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if ((((param_2 == 0) || (param_1 == 0)) || (param_3 == (uint *)0x0)) ||
     (uVar2 = *param_3, uVar2 == 0)) {
    uVar3 = 2;
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x11f,
               "Invalid parameter(s)");
  }
  else if (*(int *)(param_1 + 8) == 1) {
    if (uVar2 < *(uint *)(param_1 + 0x264)) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x12a,
                 "Invalid parameter(s)");
      uVar3 = 2;
    }
    else {
      gPP_PPL_MemCopy(param_2,param_1 + 0x1e4);
      uVar3 = 0;
      *param_3 = *(uint *)(param_1 + 0x264);
    }
  }
  else {
    if (*(int *)(param_1 + 8) != 2) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x168,
                 "Unsupported handshake_type");
      return 2;
    }
    iVar1 = *(int *)(param_1 + 0xd8);
    if (uVar2 < (uint)(iVar1 << 1)) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x13d,
                 "sess_id:%u Invalid length:%u, expected:%u",*(undefined4 *)(param_1 + 0x50));
      uVar3 = 2;
    }
    else if (iVar1 == 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x145,
                 "sess_id:%u Invalid clear_key");
      uVar3 = 5;
    }
    else {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x14c,
                 "sess_id:%u Use Key len:%u",*(undefined4 *)(param_1 + 0x50),iVar1);
      uVar2 = *(uint *)(param_1 + 0xd8);
      *param_3 = uVar2;
      gPP_PPL_MemCopy(param_2,param_1 + 0x58,uVar2);
      *(undefined4 *)(param_1 + 0x1e0) = *(undefined4 *)(param_1 + 0xd8);
      gPP_PPL_MemCopy(param_1 + 0x160,param_1 + 0x58,*(undefined4 *)(param_1 + 0xd8));
      *(undefined4 *)(param_1 + 0x2e8) = 0x80;
      iVar1 = FUN_ram_00252e98(param_2,*param_3,param_1 + 0x268,param_1 + 0x2e8);
      if (iVar1 == 0) {
        *param_3 = *(uint *)(param_1 + 0x2e8);
        gPP_PPL_MemCopy(param_2,param_1 + 0x268);
        return 0;
      }
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_create_key",0x15d,
                 "sess_id:%u sling_drm_bin_to_hex fail err:%d, len:%u",
                 *(undefined4 *)(param_1 + 0x50),iVar1,*(undefined4 *)(param_1 + 0x2e8));
      uVar3 = 5;
    }
  }
  return uVar3;
}


