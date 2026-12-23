
int FUN_ram_00251f68(int param_1,int param_2)

{
  int iVar1;
  
  if ((param_2 == 0) || (param_1 == 0)) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_api.c","sling_crypto_handshake",0xd3,"Invalid parameter(s)"
              );
    return 2;
  }
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 == 1) {
    iVar1 = FUN_ram_00252d30();
    if (iVar1 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_handshake",0xdf,
                 "Sling HLS Handshake failed");
    }
  }
  else if (iVar1 == 2) {
    iVar1 = FUN_ram_0025291c();
    if (iVar1 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_handshake",0xe8,
                 "NV HLS Handshake failed: %d.",iVar1);
    }
  }
  else if (iVar1 == 3) {
    iVar1 = FUN_ram_002529f0();
    if (iVar1 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x2d,"../../src/sling_drm_api.c","sling_crypto_handshake",0xf1,
                 "NV ASF Handshake failed: %d.",iVar1);
    }
  }
  else {
    iVar1 = 2;
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_api.c","sling_crypto_handshake",0xf6,
               "Unsupported handshake_type");
  }
  (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
            (0x2d,"../../src/sling_drm_api.c","sling_crypto_handshake",0xf9,
             "sling_crypto_handshake success");
  return iVar1;
}


