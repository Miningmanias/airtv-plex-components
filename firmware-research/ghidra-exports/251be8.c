
int FUN_ram_00251be8(int *param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (((param_2 == 0) || (param_1 == (int *)0x0)) || (param_3 == 0)) {
    iVar1 = 2;
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_api.c","sling_crypto_set_key",0x189,"Invalid Arguments");
  }
  else {
    if (*param_1 != 1) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_set_key",0x192,"Invalid Arguments");
      return 2;
    }
    iVar1 = param_1[1];
    if (((iVar1 == 4) || (iVar1 == 1)) || ((iVar1 == 2 || (iVar1 == 3)))) {
      iVar1 = FUN_ram_002524e8(param_1,param_2);
      if (iVar1 == 0) {
        return 0;
      }
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_set_key",0x1a4,
                 "sess_id:%u sling_drm_encryption_aes_set_key failed :%u",param_1[0x14],iVar1);
      return iVar1;
    }
    if (iVar1 == 7) {
      iVar1 = 0;
    }
    else {
      if (iVar1 != 8) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x2d,"../../src/sling_drm_api.c","sling_crypto_set_key",0x1b8,
                   "Error: Unsupported Encryption type =%d");
        return 2;
      }
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_set_key",0x1b4,
                 "sess_id:%u Nagra-HS encryption_type: nagra_asf not supported",param_1[0x14]);
      iVar1 = 4;
    }
  }
  return iVar1;
}


