
int * FUN_ram_000ef3c4(int *param_1,int param_2)

{
  short sVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined **ppuVar8;
  bool bVar9;
  char *pcVar10;
  undefined4 uStack_2b0;
  undefined1 auStack_2ac [32];
  uint uStack_28c;
  uint uStack_278;
  undefined1 auStack_234 [336];
  undefined1 auStack_e4 [72];
  int *piStack_9c;
  int *piStack_98;
  int *piStack_94;
  int *piStack_90;
  int *piStack_8c;
  short sStack_88;
  int *piStack_78;
  int *piStack_74;
  int *piStack_70;
  undefined4 uStack_6c;
  int *piStack_68;
  int iStack_64;
  uint uStack_60;
  uint uStack_5c;
  undefined4 uStack_58;
  uint local_54;
  int iStack_50;
  int *piStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  int local_40;
  char local_3a;
  char local_39;
  char local_38;
  char local_37;
  char local_36;
  char local_35;
  
  FUN_ram_000185a0(&uStack_2b0,0,0x214);
  iStack_64 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  local_40 = 0;
  local_35 = '\0';
  uStack_44 = 0;
  uStack_48 = 0;
  local_36 = '\0';
  piStack_4c = (int *)0x0;
  iStack_50 = 0;
  local_54 = 0;
  if (param_1 == (int *)0x0) {
    pcVar10 = "px_strm_mgr";
LAB_ram_000efaf2:
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x326,
               "Error %s is NULL, return error: %s[%d]",pcVar10,"SBSDK_INVALID_ARGUMENTS",3);
    return (int *)&DAT_ram_00000003;
  }
  if (param_2 == 0) {
    pcVar10 = "px_caps_rsp";
    goto LAB_ram_000efaf2;
  }
  uStack_2b0 = 1;
  iVar3 = FUN_ram_001e946c(param_1[0x1820],&uStack_2b0,0);
  if (iVar3 != 0) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x32c,&LAB_ram_00287384,
               "e_caps_err",iVar3,"eCAPS_SUCCESS",0,"caps_box_info failed");
    return (int *)0x69;
  }
  (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x32d,
             "Get box caps success from CAPS module is success",PTR_FUN_ram_002740a0_ram_00381b5c,0)
  ;
  local_37 = '\0';
  local_38 = '\0';
  local_39 = '\0';
  local_3a = '\0';
  iVar3 = FUN_ram_001e0c74(param_1[0x181a],"cap_soc_input",&local_37);
  if (iVar3 == 0) {
    if (local_37 == '\0') {
      uStack_278 = uStack_278 & 0xfffffffe;
      (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x252,
                 "bm_CAPS_SOC_INPUT_MODE is not supported");
      iVar3 = param_1[0x181a];
    }
    else {
      uStack_278 = uStack_278 | 1;
      uStack_28c = uStack_28c | 8;
      (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x24b,
                 "bm_CAPS_SOC_INPUT_MODE is supported");
      iVar3 = param_1[0x181a];
    }
    iVar3 = FUN_ram_001e0c74(iVar3,"feature_thumbnail_enable",&local_38);
    if (iVar3 == 0) {
      if (local_38 == '\0') {
        uStack_278 = uStack_278 & 0xfffff7ff;
        (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                  (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x26a,
                   "Thumbnail is not supported");
        iVar3 = param_1[0x181a];
      }
      else {
        uStack_278 = uStack_278 | 0x800;
        uStack_28c = uStack_28c | 8;
        (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                  (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x264,
                   "Thumbnail is supported");
        iVar3 = param_1[0x181a];
      }
      iVar3 = FUN_ram_001e0c74(iVar3,"feature_seamless_pause_resume_enable",&local_39);
      if (iVar3 == 0) {
        if (local_39 == '\0') {
          uStack_278 = uStack_278 & 0xffffefff;
          (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                    (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x281,
                     "Seamless pause-resume is not supported");
        }
        else {
          uStack_278 = uStack_278 | 0x1000;
          uStack_28c = uStack_28c | 8;
          (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                    (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x27b,
                     "Seamless pause-resume is supported");
        }
        iVar3 = FUN_ram_0023f748(param_1[0x18c5],"config.sbsdkLib.common.features.enableSuspendMode"
                                 ,&local_3a);
        if (iVar3 == 0) {
          if (local_3a == '\0') {
            uStack_278 = uStack_278 & 0xfff7ffff;
            (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                      (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x298,
                       "Suspend mode is not supported");
          }
          else {
            uStack_278 = uStack_278 | 0x80000;
            uStack_28c = uStack_28c | 8;
            (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                      (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x292,
                       "Suspend mode is supported");
          }
          sVar1 = *(short *)(param_2 + 2);
          gPP_PPL_MemMove(param_2,auStack_2ac,0x78);
          gPP_PPL_MemMove(param_2 + 0x78,auStack_234,0x150);
          gPP_PPL_MemMove(param_2 + 0x1c8,auStack_e4,0x48);
          piVar4 = (int *)FUN_ram_000eea70(param_1,&uStack_44);
          if (piVar4 != (int *)0x0) {
            pcVar10 = "strm_get_vid_enc_supported_caps failed";
            uVar7 = 0x345;
LAB_ram_000efc3c:
            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                      (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",uVar7,
                       "Error e_ret_val: %d and != %s[%d], %s",piVar4,"SBSDK_SUCCESS",0,pcVar10);
            return piVar4;
          }
          *(undefined4 *)(param_2 + 0x5c) = uStack_44;
          piVar4 = (int *)FUN_ram_000eeb90(param_1,&uStack_48);
          if (piVar4 != (int *)0x0) {
            pcVar10 = "strm_get_aud_enc_supported_caps failed";
            uVar7 = 0x34b;
            goto LAB_ram_000efc3c;
          }
          iVar3 = param_1[0x181a];
          *(undefined4 *)(param_2 + 0x6c) = uStack_48;
          local_37 = '\0';
          if (iVar3 == 0) {
            piVar4 = (int *)&DAT_ram_00000003;
            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                      (0x30,"streaming_mgr_box_caps.c","strm_get_misc_features_supported_caps",0x1a4
                       ,"Invalid Arguments: px_strm_mgr:0x%x,pui_aud_enc_caps::0x%x",param_1,
                       &piStack_4c);
          }
          else {
            piStack_4c = piVar4;
            iVar3 = FUN_ram_001e0c74(iVar3,"feature_acr_enable",&local_37);
            if (iVar3 == 0) {
              piStack_4c = (int *)&DAT_ram_00000040;
              if (local_37 == '\0') {
                piStack_4c = (int *)0x0;
              }
              *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | (uint)piStack_4c;
              uVar5 = FUN_ram_000eec88(param_1);
              *(uint *)(param_2 + 0x2c) = *(uint *)(param_2 + 0x2c) | uVar5;
              iVar3 = FUN_ram_000ec718(param_1,&iStack_64);
              if ((iVar3 == 0) && (iStack_64 == 1)) {
                (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x35b,
                           "strm_mgr_m_avctrl_get_meal_caps: Encryption supported");
                (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x35c,
                           "Defaulting encryption level as bm_CAPS_GEN2_ENCR_PACKET");
                *(uint *)(param_2 + 0x30) = *(uint *)(param_2 + 0x30) | uStack_60 | 0x20000;
                *(uint *)(param_2 + 0x40) = uStack_5c | *(uint *)(param_2 + 0x40);
                *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) | 0x40;
              }
              else {
                (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x368,
                           "strm_mgr_m_avctrl_get_meal_caps: Encryption not supported");
              }
              iVar3 = param_1[0x1950];
              if ((((iVar3 == 0x20) || (iVar3 == 0x11)) || (iVar3 == 0x12)) ||
                 (((iVar3 == 0x10 || (iVar3 == 0x30)) || ((iVar3 == 0x13 || (iVar3 == 0x70)))))) {
                *(uint *)(param_2 + 0x30) = *(uint *)(param_2 + 0x30) | 0x4000000;
                *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x100;
              }
              iVar3 = FUN_ram_001e0c74(param_1[0x181a],"sbsdk_feature_id3",&local_35);
              if (iVar3 == 0) {
                if (local_35 == '\0') {
                  (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
                            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",899,
                             "Product does not support ID3");
                }
                else {
                  (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
                            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x387,
                             "Product supports ID3");
                  *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x100000;
                }
              }
              else {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x38e,
                           "Failed to read ID3 feature support");
              }
              iVar3 = param_1[0x1950];
              if (((iVar3 == 0x70) || (iVar3 == 0x13)) || ((iVar3 == 0x50 || (iVar3 == 0x51)))) {
                (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x397,
                           "Adding support for Iframe info");
                *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x40000;
                iVar3 = param_1[0x1950];
              }
              if (iVar3 == 0x14) {
                *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x280;
                iVar3 = param_1[0x1950];
              }
              if ((iVar3 == 0x70) || (iVar3 == 0x13)) {
                *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) | 0x40;
                *(uint *)(param_2 + 0x30) = *(uint *)(param_2 + 0x30) | 0x8020000;
                *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x20;
                iVar3 = param_1[0x1950];
              }
              puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
              if (iVar3 - 0x50U < 2) {
                uVar5 = *(uint *)(param_2 + 0x34) | 0x202000;
                *(uint *)(param_2 + 0x34) = uVar5;
                (*(code *)puVar2)(0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x3ba,
                                  "TS streaming support enabled:0x%x, 0x%x",
                                  *(undefined4 *)(param_2 + 0x20),uVar5);
                puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
                uVar5 = *(uint *)(param_2 + 0x20) | 0x8000;
                *(undefined4 *)(param_2 + 0x74) = 1;
                *(uint *)(param_2 + 0x20) = uVar5;
                (*(code *)puVar2)(0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x3c2,
                                  "TS streaming encryption support enabled:0x%x, 0x%x\n",uVar5,1);
                puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
                uVar5 = *(uint *)(param_2 + 0x34) | 0x400000;
                *(uint *)(param_2 + 0x34) = uVar5;
                (*(code *)puVar2)(0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x3c8,
                                  "Channel info in stream start enabled:0x%x, 0x%x",
                                  *(undefined4 *)(param_2 + 0x20),uVar5);
                puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
                uVar5 = *(uint *)(param_2 + 0x34) | 0x800000;
                *(uint *)(param_2 + 0x34) = uVar5;
                (*(code *)puVar2)(0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x3ce,
                                  "60fps support enabled:0x%x, 0x%x",*(undefined4 *)(param_2 + 0x20)
                                  ,uVar5);
                iVar3 = param_1[0x181a];
              }
              else {
                iVar3 = param_1[0x181a];
              }
              iVar3 = FUN_ram_001e0f30(iVar3,"sbsdk_feature_hls_encryption",&local_40);
              if (iVar3 == 0) {
                if (local_40 == 0) {
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x3d8,
                             "HLS encryption disabled");
                }
                else {
                  uVar5 = *(uint *)(param_2 + 0x20) | 0x80;
                  *(uint *)(param_2 + 0x20) = uVar5;
                  iVar3 = param_1[0x1950];
                  if ((((iVar3 == 0x20) || (iVar3 == 0x11)) || (iVar3 == 0x50)) ||
                     (((iVar3 == 0x51 || (iVar3 == 0x30)) || (iVar3 == 0x12)))) {
                    *(undefined4 *)(param_2 + 0x44) = 1;
                    uVar7 = 1;
                  }
                  else if (((iVar3 == 0x14) || (iVar3 == 0x70)) || (iVar3 == 0x13)) {
                    *(undefined4 *)(param_2 + 0x44) = 2;
                    uVar7 = 2;
                  }
                  else {
                    if (iVar3 != 100 && iVar3 != 0x65) {
                      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x409,
                                 "Invalid product ID");
                      return (int *)&DAT_ram_00000001;
                    }
                    *(undefined4 *)(param_2 + 0x44) = 3;
                    uVar7 = 3;
                  }
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x40f,
                             "HlsEncrSchemeCaps:0x%x, 0x%x",uVar5,uVar7);
                }
              }
              else {
                local_40 = 0;
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x415,
                           "Failed to read HLS encryption mode");
              }
              iVar3 = FUN_ram_0023f748(param_1[0x18c5],"config.sbsdkLib.common.isDevRegCheckEnabled"
                                       ,&local_36);
              if ((iVar3 == 0) && (local_36 != '\0')) {
                (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x41d,
                           "Device registration capability enabled");
                *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 2;
              }
              piVar4 = (int *)FUN_ram_000ee878(param_1,param_2 + 0x48);
              iVar3 = local_40;
              if (piVar4 != (int *)0x0) {
                pcVar10 = "strm_mgr_get_conn_mode_ctxt failed";
                uVar7 = 0x424;
                goto LAB_ram_000efb78;
              }
              *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) & 0xf0000000 | 0x1f0;
              uStack_6c = (int *)((uint)uStack_6c._3_1_ << 0x18);
              uStack_58 = 0xf;
              piStack_78 = piVar4;
              piStack_74 = piVar4;
              piStack_70 = piVar4;
              iVar6 = FUN_ram_0023f5e4(param_1[0x18c5],
                                       "config.sbsdkLib.common.features.earlyStreamEncrHs",
                                       &piStack_78,&uStack_58);
              if (iVar6 != 0) {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x2ca,
                           "mdc_get_string MDCC_CMN_FEATURES_EARLY_HS failed: %u");
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x30a,
                           "ASF encryption scheme bitmask: %u.",*(undefined4 *)(param_2 + 0x40));
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x30c,
                           "HLS encryption scheme bitmask: %u.",*(undefined4 *)(param_2 + 0x44));
                piVar4 = (int *)&DAT_ram_00000001;
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x42d,
                           "strm_mgr_get_early_hs_status failed: %u.",1);
                goto LAB_ram_000efa8c;
              }
              iVar6 = FUN_ram_00267d90(&piStack_78,"enable",7);
              if (iVar6 == 0) {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x2d4,
                           "Early handshake enabled.");
                iVar6 = param_1[0x1950];
                if ((iVar6 == 0x70) || (iVar6 == 0x13)) {
                  uVar5 = *(uint *)(param_2 + 0x40) | 0x40;
                  *(uint *)(param_2 + 0x40) = uVar5;
                  if (iVar3 != 0) {
                    *(uint *)(param_2 + 0x44) = *(uint *)(param_2 + 0x44) | 4;
                  }
                }
                else {
                  if ((iVar6 != 0x14) || (iVar3 == 0)) goto LAB_ram_000f039a;
                  uVar5 = *(uint *)(param_2 + 0x40);
                  *(uint *)(param_2 + 0x44) = *(uint *)(param_2 + 0x44) | 4;
                }
              }
              else {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x2f2,
                           "Early handshake disabled.");
                iVar3 = param_1[0x1950];
                if ((iVar3 == 0x70) || (iVar3 == 0x13)) {
                  uVar5 = *(uint *)(param_2 + 0x40) & 0xffffffbf;
                  *(uint *)(param_2 + 0x44) = *(uint *)(param_2 + 0x44) & 0xfffffffb;
                  *(uint *)(param_2 + 0x40) = uVar5;
                }
                else if (iVar3 == 0x14) {
                  uVar5 = *(uint *)(param_2 + 0x40);
                  *(uint *)(param_2 + 0x44) = *(uint *)(param_2 + 0x44) & 0xfffffffb;
                }
                else {
LAB_ram_000f039a:
                  uVar5 = *(uint *)(param_2 + 0x40);
                }
              }
              (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                        (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x30a,
                         "ASF encryption scheme bitmask: %u.",uVar5);
              (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                        (0x30,"streaming_mgr_box_caps.c","strm_mgr_set_early_hs_caps",0x30c,
                         "HLS encryption scheme bitmask: %u.",*(undefined4 *)(param_2 + 0x44));
              ppuVar8 = &PTR_FUN_ram_0027408c_ram_00381b58;
              if (1 < param_1[0x1950] - 0x50U) {
                piVar4 = (int *)0x0;
                (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                          (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x45d,
                           "Get box caps in V2 format success");
                goto LAB_ram_000efa8c;
              }
              *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) | 4;
              *(uint *)(param_2 + 0x30) = *(uint *)(param_2 + 0x30) | 0x20;
              if (sVar1 == 0) {
                piVar4 = (int *)&DAT_ram_00000003;
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x30,"streaming_mgr_box_caps.c","strm_mgr_get_lan_wan_conn_type",0x497,
                           "Invalid arguments passed: %p, %d, %p.",param_1,0,&iStack_50);
              }
              else {
                gPP_PPL_MemSet(&piStack_9c,0,0x24);
                piStack_98 = (int *)&DAT_ram_00000026;
                piStack_94 = (int *)&DAT_ram_00000004;
                piStack_90 = &iStack_50;
                piStack_8c = (int *)&DAT_ram_00000001;
                piStack_9c = param_1;
                sStack_88 = sVar1;
                piVar4 = (int *)FUN_ram_000504bc(&piStack_9c);
                iVar3 = iStack_50;
                if (piVar4 == (int *)0x0) {
                  uStack_58 = 0x14;
                  piStack_9c = piVar4;
                  piStack_98 = piVar4;
                  piStack_94 = piVar4;
                  piStack_90 = piVar4;
                  piStack_8c = piVar4;
                  piStack_78 = piVar4;
                  piStack_74 = piVar4;
                  piStack_70 = piVar4;
                  uStack_6c = piVar4;
                  piStack_68 = piVar4;
                  iVar6 = FUN_ram_0023f5e4(param_1[0x18c5],"config.sbsdkLib.common.lanHlsMode",
                                           &piStack_78,&uStack_58);
                  piVar4 = (int *)0x0;
                  if (iVar6 == 0) {
                    uStack_58 = 0x14;
                    iVar6 = FUN_ram_0023f5e4(param_1[0x18c5],"config.sbsdkLib.common.wanHlsMode",
                                             &piStack_9c,&uStack_58);
                    if (iVar6 == 0) {
                      if (iVar3 == 1) {
                        iVar3 = FUN_ram_00267d90(&piStack_78,"basic_proxy",0x14);
                        bVar9 = iVar3 != 0;
                        if (!bVar9) {
                          (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                                    (0x30,"streaming_mgr_box_caps.c",
                                     "strm_mgr_set_hls_caps_based_on_lan_wan",0x4f0,
                                     "LAN, publishing HLS BP caps.");
                          *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x280;
                        }
                        iVar3 = FUN_ram_00267d90(&piStack_78,"advanced_proxy",0x14);
                        if (iVar3 != 0) goto LAB_ram_000f043e;
                        (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                                  (0x30,"streaming_mgr_box_caps.c",
                                   "strm_mgr_set_hls_caps_based_on_lan_wan",0x4fb,
                                   "LAN, publishing HLS AP caps.");
                        if ((param_1[0x1950] != 0x51) ||
                           (((iVar3 = FUN_ram_00018e40(
                                                  "/media/sda1/.parrot_fut_fe283999-ed85-4ae3-934b-78831361405f"
                                                  ,0), iVar3 == -1 &&
                             (iVar3 = FUN_ram_00018e40(
                                                  "/media/sda1/.parrot_burn_in_ea40187b-c765-4ea4-be59-a96023cb9738"
                                                  ,0), iVar3 == -1)) || (param_1[0x1950] != 0x51))))
                        {
                          uVar5 = *(uint *)(param_2 + 0x30);
                          goto LAB_ram_000f0530;
                        }
                        FUN_ram_00018084(
                                        "LAN,FUT disallow  bm_CAPS_SUPPORT_HLS_PROXY_TCP_AND_RELAY for MTW/Burn-in Parrot "
                                        );
                      }
                      else {
                        iVar3 = FUN_ram_00267d90(&piStack_9c,"basic_proxy",0x14);
                        bVar9 = iVar3 != 0;
                        if (!bVar9) {
                          (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                                    (0x30,"streaming_mgr_box_caps.c",
                                     "strm_mgr_set_hls_caps_based_on_lan_wan",0x51f,
                                     "WAN, publishing HLS BP caps.");
                          *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x280;
                        }
                        iVar3 = FUN_ram_00267d90(&piStack_9c,"advanced_proxy",0x14);
                        if (iVar3 == 0) {
                          (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                                    (0x30,"streaming_mgr_box_caps.c",
                                     "strm_mgr_set_hls_caps_based_on_lan_wan",0x52a,
                                     "WAN, publishing HLS AP caps.");
                          uVar5 = *(uint *)(param_2 + 0x30);
LAB_ram_000f0530:
                          *(uint *)(param_2 + 0x30) = uVar5 | 0x4000000;
                          *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x100;
                        }
                        else {
LAB_ram_000f043e:
                          if (bVar9) {
                            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                      (0x30,"streaming_mgr_box_caps.c",
                                       "strm_mgr_set_hls_caps_based_on_lan_wan",0x538,
                                       "No matching string found. Returning failure.");
                            goto LAB_ram_000f0270;
                          }
                        }
                      }
                      (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                                (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x457,
                                 "Get box caps in V2 format success");
                      goto LAB_ram_000efa8c;
                    }
                    (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                              (0x30,"streaming_mgr_box_caps.c",
                               "strm_mgr_set_hls_caps_based_on_lan_wan",0x4e6,
                               "mdc_get_string MDCC_CMN_LAN_HLS_MODE failed: %d.",iVar6);
                  }
                  else {
                    (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                              (0x30,"streaming_mgr_box_caps.c",
                               "strm_mgr_set_hls_caps_based_on_lan_wan",0x4dc,
                               "mdc_get_string MDCC_CMN_LAN_HLS_MODE failed: %d.");
                  }
LAB_ram_000f0270:
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x44c,
                             "strm_mgr_set_hls_caps_based_on_lan_wan failed: %d.",1);
                  *(uint *)(param_2 + 0x30) = *(uint *)(param_2 + 0x30) | 0x4000000;
                  *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x100;
                  goto LAB_ram_000efa8c;
                }
                (*(code *)*ppuVar8)(0x30,"streaming_mgr_box_caps.c","strm_mgr_get_lan_wan_conn_type"
                                    ,0x4a6,"sess_mgr_post_msg failed: %d.",piVar4);
                iStack_50 = 0;
              }
              (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                        (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",0x43c,
                         "strm_mgr_get_lan_wan_conn_type failed: %d.",piVar4);
              piVar4 = (int *)0x0;
              *(uint *)(param_2 + 0x30) = *(uint *)(param_2 + 0x30) | 0x4000000;
              *(uint *)(param_2 + 0x34) = *(uint *)(param_2 + 0x34) | 0x100;
LAB_ram_000efa8c:
              iVar3 = FUN_ram_0023f9f4(param_1[0x18c5],
                                       "config.sbsdkLib.common.features.earlyEngageMode");
              if (iVar3 == 0) {
                if (local_54 == 0) {
                  return piVar4;
                }
              }
              else {
                local_54 = 0x3000000;
              }
              *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) | 0x10000;
              *(uint *)(param_2 + 0x34) = local_54 | *(uint *)(param_2 + 0x34);
              return piVar4;
            }
            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                      (0x30,"streaming_mgr_box_caps.c","strm_get_misc_features_supported_caps",0x1b1
                       ,"cfg_get (mem) CFG_MEM_KEY_FEATURE_ACR_ENABLE fail, err: %d",iVar3);
            piVar4 = (int *)&DAT_ram_00000001;
          }
          pcVar10 = "strm_get_misc_features_supported_caps failed";
          uVar7 = 0x351;
          goto LAB_ram_000efb78;
        }
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x289,
                   "mdc_get_bool failed: %u.",iVar3);
        piVar4 = (int *)&DAT_ram_00000001;
      }
      else {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x272,
                   "get CFG_MEM_KEY_FEATURE_SEAMLESS_PAUSE_RESUME_ENABLE fail(%d)",iVar3);
        piVar4 = (int *)&DAT_ram_00000001;
      }
    }
    else {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x25b,
                 "get CFG_MEM_KEY_FEATURE_THUMBNAIL_ENABLE fail(%d)",iVar3);
      piVar4 = (int *)&DAT_ram_00000001;
    }
  }
  else {
    piVar4 = (int *)0x68;
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x30,"streaming_mgr_box_caps.c","strm_get_box_hostal_caps",0x246,&LAB_ram_00287384,
               "e_cfg_err",iVar3,"eCFG_SUCCESS",0,"set CFG_MEM_KEY_CAP_SOC_INPUT_MODE fail");
  }
  pcVar10 = "strm_get_box_caps_v2 failed";
  uVar7 = 0x334;
LAB_ram_000efb78:
  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
            (0x30,"streaming_mgr_box_caps.c","strm_get_box_caps_v2",uVar7,
             "Error e_ret_val: %d and != %s[%d], %s",piVar4,"SBSDK_SUCCESS",0,pcVar10);
  return piVar4;
}


