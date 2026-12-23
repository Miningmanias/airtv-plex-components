
int FUN_ram_002531f4(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (((param_2 == 0) || (param_1 == (int *)0x0)) || ((int)param_3 < 1)) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (1,"../../src/aes_crypto_api.c","aes_crypto_set_key",0x133,"Invalid parameter(s)");
    return 1;
  }
  if ((param_3 < 0x11) && (param_1[0x24] != 0)) {
    iVar1 = *param_1;
    if ((iVar1 == 4) || (iVar1 == 1)) {
      iVar1 = FUN_ram_00253e78(param_1,param_2);
      if (iVar1 == 0) {
        return 0;
      }
      uVar2 = 0x148;
    }
    else if ((iVar1 == 3) || (iVar1 == 0)) {
      iVar1 = FUN_ram_002538f0();
      if (iVar1 == 0) {
        return 0;
      }
      uVar2 = 0x150;
    }
    else {
      if (iVar1 != 2) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (1,"../../src/aes_crypto_api.c","aes_crypto_set_key",0x15d,
                   "Crypto mode unsupported");
        return 3;
      }
      iVar1 = FUN_ram_0025467c();
      if (iVar1 == 0) {
        return 0;
      }
      uVar2 = 0x158;
    }
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (1,"../../src/aes_crypto_api.c","aes_crypto_set_key",uVar2,"Failed to set key [%d]",
               iVar1);
  }
  else {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (1,"../../src/aes_crypto_api.c","aes_crypto_set_key",0x13e,"Invalid Key buffer");
    iVar1 = 4;
  }
  return iVar1;
}


