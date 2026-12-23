
int FUN_ram_00252abc(int param_1,int param_2,uint param_3,int param_4,uint param_5,int param_6,
                    uint *param_7)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_17c [140];
  undefined1 auStack_f0 [128];
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  int iStack_38;
  int iStack_34;
  
  FUN_ram_000185a0(auStack_17c,0,0x8c);
  FUN_ram_000185a0(auStack_f0,0,0x80);
  iStack_38 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  uStack_48 = 0;
  uStack_44 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  uStack_58 = 0;
  uStack_54 = 0;
  uStack_70 = 0;
  uStack_6c = 0;
  uStack_68 = 0;
  uStack_64 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  iStack_34 = 0;
  if ((((param_2 == 0) || (param_1 == 0)) || (param_6 == 0)) ||
     ((param_4 == 0 || (param_7 == (uint *)0x0)))) {
    iVar2 = 2;
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_handshake_sling_hls.c","sling_drm_handshake_key_obfuscate",
               0xbf,"Invalid parameter(s)");
  }
  else if (((param_3 == 0) || (param_5 == 0)) ||
          ((0x40 < param_3 || ((8 < param_5 || (*param_7 < 0x80)))))) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_handshake_sling_hls.c","sling_drm_handshake_key_obfuscate",
               0xc9,"Invalid parameter(s)");
    iVar2 = 2;
  }
  else {
    gPP_PPL_MemSet(auStack_f0,0,0x80);
    gPP_PPL_MemSet(&uStack_70,0,0x10);
    gPP_PPL_MemSet(&uStack_40,0,8);
    gPP_PPL_MemCopy(&uStack_70,param_4,param_5);
    gPP_PPL_MemCopy(&uStack_40,param_4,param_5);
    iVar2 = FUN_ram_00018264();
    iVar1 = FUN_ram_00018b64();
    if (iVar1 == 0) {
      iVar2 = 5;
    }
    else {
      if ((iVar2 != 0) &&
         (iVar1 = FUN_ram_00019170(iVar2,iVar1,&uStack_40,param_2,param_3,0x457,&uStack_60,
                                   &uStack_70), 0 < iVar1)) {
        iVar1 = FUN_ram_000190c8(param_2,param_3,&uStack_40,8,0x521,0x10,&uStack_50);
        if (iVar1 == 1) {
          iVar2 = FUN_ram_000190b0(auStack_17c,iVar2,&uStack_50,&uStack_70,1);
          if (((iVar2 == 1) &&
              (iVar2 = FUN_ram_00018cb4(auStack_17c,auStack_f0,&iStack_34,param_1,0x10), iVar2 == 1)
              ) && (iVar2 = FUN_ram_0001899c(auStack_17c,auStack_f0 + iStack_34,&iStack_38),
                   iVar2 == 1)) {
            iStack_38 = iStack_34 + iStack_38;
            iVar2 = FUN_ram_00252e98(auStack_f0,iStack_38,param_6,param_7);
            if (iVar2 == 0) {
              FUN_ram_00019014(auStack_17c);
              return 0;
            }
            return iVar2;
          }
        }
      }
      iVar2 = 5;
    }
  }
  return iVar2;
}


