
undefined4 FUN_ram_00233c3c(undefined4 *param_1,uint param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  
  if ((param_2 < 2) && (param_1 != (undefined4 *)0x0)) {
    iVar3 = FUN_ram_0026e9d8(*param_1,0x500bad1d);
    puVar1 = PTR_FUN_ram_0027408c_ram_00381b58;
    if (iVar3 != 1) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0xb,"../../src/ts_seg_strm_if.c","tsseg_set_encryption",0x535,"Invalid Handle ");
      return 7;
    }
    param_1[0x4e] = param_2;
    (*(code *)puVar1)(0xb,"../../src/ts_seg_strm_if.c","tsseg_set_encryption",0x53c,
                      "Encryption (ON/OFF): %d",param_2);
    uVar2 = 0;
  }
  else {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0xb,"../../src/ts_seg_strm_if.c","tsseg_set_encryption",0x52d,"Invalid Params");
    uVar2 = 3;
  }
  return uVar2;
}


