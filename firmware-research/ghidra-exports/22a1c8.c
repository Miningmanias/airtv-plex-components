
undefined4 FUN_ram_0022a1c8(int *param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((1 < param_2) || (param_1 == (int *)0x0)) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0xb,"../../src/ts_strm.c","tsstrm_set_encryption",0x3e9,"Invalid Params");
    return 3;
  }
  if (*param_1 == 0x21212121) {
    iVar2 = FUN_ram_00233c3c(param_1[9]);
    uVar1 = 0;
    if (iVar2 != 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0xb,"../../src/ts_strm.c","tsstrm_set_encryption",0x3df,
                 "Failed to enable encryption");
      uVar1 = 1;
    }
  }
  else {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0xb,"../../src/ts_strm.c","tsstrm_set_encryption",0x3d6,"Invalid Handle");
    uVar1 = 3;
  }
  return uVar1;
}


