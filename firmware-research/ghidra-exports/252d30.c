
undefined4 FUN_ram_00252d30(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint local_1c;
  
  local_1c = 0;
  if ((param_2 == 0) || (param_1 == 0)) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_handshake_sling_hls.c","sling_drm_handshake_sling_hls",0x5b
               ,"Invalid parameter(s)");
  }
  else {
    iVar2 = param_1 + 0x160;
    gPP_PPL_MemSet(iVar2,0,0x80);
    iVar3 = 0;
    gPP_PPL_MemSet(param_1 + 0x1e4,0,0x80);
    do {
      iVar1 = FUN_ram_000180c0(iVar2,0x10);
      iVar3 = iVar3 + 1;
      if (iVar1 == 1) {
        local_1c = 0x80;
        *(undefined4 *)(param_1 + 0x1e0) = 0x10;
        iVar2 = FUN_ram_00252abc(iVar2,*(undefined4 *)(param_2 + 4),*(undefined4 *)(param_2 + 8),
                                 *(undefined4 *)(param_2 + 0xc),*(undefined4 *)(param_2 + 0x10),
                                 param_1 + 0x1e4,&local_1c);
        if ((iVar2 == 0) && (local_1c < 0x81)) {
          *(uint *)(param_1 + 0x264) = local_1c;
          return 0;
        }
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x2d,"../../src/sling_drm_handshake_sling_hls.c","sling_drm_handshake_sling_hls",
                   0x85,"Failed to obfuscate key");
        return 5;
      }
    } while (iVar3 != 0x10);
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x2d,"../../src/sling_drm_handshake_sling_hls.c","sling_drm_handshake_sling_hls",0x6f
               ,"Failed to create Key");
  }
  return 2;
}


