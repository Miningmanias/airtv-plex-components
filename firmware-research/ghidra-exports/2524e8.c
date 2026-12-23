
undefined4 FUN_ram_002524e8(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  
  if (((param_2 == 0) || (param_1 == 0)) || (param_3 == 0)) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0xbf,
               "Invalid parameter(s)");
    return 2;
  }
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 == 1) {
    iVar1 = FUN_ram_002531f4(*(undefined4 *)(param_1 + 0x18),param_1 + 0x160,
                             *(uint *)(param_1 + 0x1e0) & 0xff);
    if (iVar1 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0xcd,
                 "Failed to set key");
      return 5;
    }
  }
  else {
    if (iVar1 == 2) {
      if (*(uint *)(param_1 + 0x15c) == 0) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0xdc,
                   "sess_id:%u Invalid clear key length:%d",*(undefined4 *)(param_1 + 0x50),0);
        return 5;
      }
      uVar2 = *(uint *)(param_1 + 0x15c) & 0xff;
      iVar1 = FUN_ram_002531f4(*(undefined4 *)(param_1 + 0x18),param_1 + 0xdc,uVar2);
      if (iVar1 == 0) {
        (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
                  (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0xef,
                   "sess_id:%u aes_crypto_set_key success key_len:%u",
                   *(undefined4 *)(param_1 + 0x50),uVar2);
        return 0;
      }
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0xe9,
                 "sess_id:%u aes_crypto_set_key failed %d",*(undefined4 *)(param_1 + 0x50));
      return 5;
    }
    if (iVar1 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0x107,
                 "Error: Handshake Not Supported");
      return 2;
    }
    iVar1 = FUN_ram_002531f4(*(undefined4 *)(param_1 + 0x18));
    if (iVar1 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_encryption.c","sling_drm_encryption_aes_set_key",0xfd,
                 "Failed to set key");
      return 5;
    }
  }
  return 0;
}


