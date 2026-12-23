
undefined4 FUN_ram_00115fc4(uint param_1,int param_2)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined1 uVar9;
  char *pcVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  undefined1 auStack_12c [128];
  uint local_ac;
  uint local_a8;
  uint local_a4;
  uint *local_a0;
  uint local_9c;
  uint local_98;
  uint local_94;
  uint local_90;
  uint local_8c;
  undefined4 local_88;
  uint *local_84;
  undefined4 local_80;
  undefined2 *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 uStack_70;
  uint uStack_6c;
  uint uStack_68;
  uint uStack_64;
  uint uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  uint local_3c [2];
  undefined2 local_32;
  
  if (param_1 == 0) {
    uVar8 = 0x31b;
    pcVar10 = "px_sss_mgr_ctxt";
LAB_ram_0011610e:
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",uVar8,
               "Error %s is NULL, return error: %s[%d]",pcVar10,"SBSDK_INVALID_ARGUMENTS",3);
    return 3;
  }
  if (param_2 == 0) {
    pcVar10 = "px_msg";
    uVar8 = 0x31b;
    goto LAB_ram_0011610e;
  }
  piVar11 = *(int **)(param_2 + 0x30);
  if (piVar11 == (int *)0x0) {
    pcVar10 = "px_prot_set_param";
    uVar8 = 0x31e;
    goto LAB_ram_0011610e;
  }
  piVar5 = (int *)*piVar11;
  if (piVar5 == (int *)0x0) {
    pcVar10 = "px_prot_set_param->px_prot_sess";
    uVar8 = 0x31e;
    goto LAB_ram_0011610e;
  }
  iVar12 = piVar5[4];
  if (iVar12 == 0) {
    pcVar10 = "px_sss_sess_ctxt->px_sss_sess_pvt";
    uVar8 = 0x321;
    goto LAB_ram_0011610e;
  }
  if (*piVar5 != 1) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",0x323,&LAB_ram_00287384,
               "px_sss_sess_ctxt->x_proto_ctxt.e_proto_type",*piVar5,"SESS_PROTO_SLINGNET",1,
               "Invalid protocol module");
    return 3;
  }
  if (piVar5[1] != 1) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",0x325,&LAB_ram_00287384,
               "px_sss_sess_ctxt->x_proto_ctxt.e_valid",piVar5[1],"SBSDK_TRUE",1,
               "Protocol ctxt is invalid");
    return 3;
  }
  if (*(int *)(iVar12 + 0x228) == 0) {
    pcVar10 = "px_sss_sess_pvt->x_strm_ctrl.px_strm_handle";
    uVar8 = 0x328;
    goto LAB_ram_0011610e;
  }
  uVar6 = (uint)piVar11[0x1a] >> 1 & 1;
  cVar1 = *(char *)(iVar12 + 0x1253);
  *(undefined4 *)(iVar12 + 0x72c) = 0;
  *(char *)(iVar12 + 0x1253) = (char)uVar6;
  if ((*(int *)(iVar12 + 0x318) != 0) || (uVar8 = 0, *(char *)(iVar12 + 0x31c) != '\0')) {
    *(undefined4 *)(iVar12 + 0x72c) = 1;
    *(undefined1 *)(iVar12 + 0x31c) = 0;
    uVar8 = 1;
  }
  FUN_ram_00017dc0("\n[AE2-PROTO]SSM Start SID[%d] E2:%d,ExtM:%d, Ch-Chg:%d, st:%d Cach[%d,%d,%d],PTS:%d,NS2S:%d\n"
                   ,*(undefined2 *)(iVar12 + 0x304),uVar6,*(undefined4 *)(iVar12 + 0x328),uVar8,
                   *(undefined4 *)(iVar12 + 0x30),*(undefined4 *)(iVar12 + 0x1290),
                   *(undefined4 *)(iVar12 + 0x1294),*(undefined2 *)(iVar12 + 0x1298),
                   *(undefined1 *)(iVar12 + 0x10cc),0);
  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
            (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",0x351,
             "SSM Start SID[%d] E2:%d,ExM:%d,ChCh:%d,st:%d,Cch[%d,%d,%d],PTS:%d,%d,NS2S:%d",
             *(undefined2 *)(iVar12 + 0x304),*(undefined1 *)(iVar12 + 0x1253),
             *(undefined4 *)(iVar12 + 0x328),*(undefined4 *)(iVar12 + 0x72c),
             *(undefined4 *)(iVar12 + 0x30),*(undefined4 *)(iVar12 + 0x1290),
             *(undefined4 *)(iVar12 + 0x1294),*(undefined2 *)(iVar12 + 0x1298),
             *(undefined1 *)(iVar12 + 0x10cc),*(undefined4 *)(iVar12 + 0x10d0),
             *(undefined1 *)(iVar12 + 0x31c));
  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
            (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",0x367,
             "SSM Start SID[%d] Info:%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d]",
             *(undefined2 *)(iVar12 + 0x304),*(undefined4 *)(iVar12 + 0x34),
             *(undefined4 *)(iVar12 + 0x220),*(undefined4 *)(iVar12 + 0x224),
             *(undefined4 *)(iVar12 + 0x2f4),*(undefined4 *)(iVar12 + 0x300),
             *(undefined4 *)(iVar12 + 0x2fc),*(undefined1 *)(iVar12 + 0x1250),
             *(undefined4 *)(iVar12 + 0x734),*(undefined1 *)(iVar12 + 0x1240),
             *(undefined4 *)(iVar12 + 0x1244),*(undefined4 *)(iVar12 + 0x124c),
             *(undefined4 *)(iVar12 + 0x1264),*(undefined4 *)(iVar12 + 0x1268),
             *(undefined1 *)(iVar12 + 0x1278),*(undefined4 *)(iVar12 + 0x1280),
             *(undefined4 *)(iVar12 + 0x12a4),*(undefined4 *)(iVar12 + 0x141c),
             *(undefined4 *)(iVar12 + 0x1420),*(undefined4 *)(iVar12 + 0x1424));
  uVar6 = piVar11[0x1a];
  *(undefined4 *)(iVar12 + 0x1280) = 2;
  if ((uVar6 & 2) == 0) {
    *(byte *)(iVar12 + 0x1253) = (byte)uVar6 & 2;
    uVar9 = 0;
  }
  else {
    uVar9 = *(undefined1 *)(iVar12 + 0x1253);
  }
  (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
            (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",0x370,
             "b_early_engage_state %d \n",uVar9);
  if (*(char *)(iVar12 + 0x1253) == '\0') {
    if (*(int *)(iVar12 + 0x1264) != 0) {
      uVar8 = gPP_PPL_GetSystemTime();
      *(undefined4 *)(iVar12 + 0x1268) = uVar8;
    }
  }
  else if (*(int *)(iVar12 + 0x1264) == 0) {
    uVar8 = gPP_PPL_GetSystemTime();
    *(undefined1 *)(iVar12 + 0x126c) = 0;
    *(undefined4 *)(iVar12 + 0x1264) = uVar8;
  }
  if (((cVar1 != '\0') && (*(char *)(iVar12 + 0x1253) == '\0')) &&
     ((*(uint *)(iVar12 + 0x30) & 5) != 0)) {
    FUN_ram_00017dc0("\n[AE2-PROTO] SID[%d] AE2CLEARSTOP Recovering from old unclear state to new state\n"
                     ,*(undefined2 *)(iVar12 + 0x304));
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_ssm_start",0x3ab,
               "[AE2-PROTO] SID[%d] AE2CLEARSTOP Recovering from old unclear state to new state",
               *(undefined2 *)(iVar12 + 0x304));
    FUN_ram_00120e58(iVar12,0x3ae);
    if ((ushort)(*(short *)(iVar12 + 0x304) + 0xe994U) < 0x10a4) {
      *(uint *)(iVar12 + 0x30) = *(uint *)(iVar12 + 0x30) & 0xfffffffe;
    }
  }
  uStack_4c = 0;
  uStack_48 = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_5c = 0;
  uStack_58 = 0;
  uStack_54 = 0;
  uStack_50 = 0;
  local_3c[1] = 0;
  *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x3dc) = 0;
  if ((piVar11[0x12] & 1U) == 0) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x14b,
               "Encryption scheme is not enabled from client");
    goto LAB_ram_00116654;
  }
  uVar6 = piVar11[0x13];
  uVar7 = uVar6 & 4;
  if ((uVar6 & 4) != 0) {
    (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0xf8,
               "Client req[STRM_ENCR_ASF_SLING_AES128ECB_ASF_PAYLOAD] enc");
    if ((piVar11[0x12] & 2U) == 0) {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x130,
                 "Error: seed bitmask [bmSbEncCtrlExt_EncrRandomKey]is not set");
    }
    else {
      (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0xfe,
                 "seed bitmask [bmSbEncCtrlExt_EncrRandomKey]is set");
      iVar3 = FUN_ram_001e0548(*(undefined4 *)(param_1 + 0x5c),"sb_finder_id",&uStack_5c,0x10,
                               local_3c + 1);
      if (iVar3 == 0) {
        iVar3 = *(int *)(param_1 + 0x4c);
        if (*(char *)(iVar3 + 0x30c) == '\0') {
          FUN_ram_00145574(&uStack_5c,*(undefined2 *)(iVar3 + 0x304),piVar11 + 0x14,&uStack_4c);
          iVar3 = *(int *)(param_1 + 0x4c);
        }
        else {
          FUN_ram_00145574(&uStack_5c,*(uint *)(iVar3 + 0x310) & 0xffff,piVar11 + 0x14,&uStack_4c);
          iVar3 = *(int *)(param_1 + 0x4c);
        }
        iVar3 = FUN_ram_00251be8(*(undefined4 *)(iVar3 + 0x3d8),&uStack_4c,0x10);
        puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
        if (iVar3 == 0) {
          *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x3dc) = 1;
          (*(code *)puVar2)(0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x129,
                            "Encryption enabled and setting key to drm is success");
        }
        else {
          (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                    (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x120,
                     "Failed to set KEY in DRM, drm err: %d",iVar3);
        }
      }
      else {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x105,
                   "Failed to get finder ID, cfg err:%d",iVar3);
      }
    }
    goto LAB_ram_00116654;
  }
  if ((uVar6 & 0xb) == 0) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x145,
               "Client not req for[STRM_ENCR_ASF_SLING_AES128ECB_ASF_PAYLOAD] enc");
    goto LAB_ram_00116654;
  }
  local_32 = (undefined2)uVar7;
  local_ac = uVar7;
  local_a8 = uVar7;
  local_a4 = uVar7;
  local_a0 = (uint *)uVar7;
  local_9c = uVar7;
  local_98 = uVar7;
  local_94 = uVar7;
  local_90 = uVar7;
  local_8c = uVar7;
  uStack_6c = uVar7;
  uStack_68 = uVar7;
  uStack_64 = uVar7;
  uStack_60 = uVar7;
  gPP_PPL_MemSet(&local_88,0,0x1c);
  local_a8 = 0x28;
  local_a4 = 0x10;
  local_98 = CONCAT22(local_98._2_2_,*(undefined2 *)(*(int *)(param_1 + 0x4c) + 0x304));
  local_9c = 1;
  local_ac = param_1;
  local_a0 = &uStack_6c;
  iVar3 = FUN_ram_000504bc(&local_ac);
  if (iVar3 == 0) {
    if (local_a0 == (uint *)0x0) {
      (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xc23,
                 "px_sess_info->us_session_id:%u, Failed to fetch box password from strm_mgr. Fetch from config instead.e_err_val: %d, x_sess_post_data.puc_data: %p,x_box_pwd.uca_pwd: NULL?"
                 ,*(undefined2 *)(*(int *)(param_1 + 0x4c) + 0x304),0,0);
      goto LAB_ram_00116654;
    }
    (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
              (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xbde,
               "px_sess_info->us_session_id:%u, Box password retrieved from sess_mgr",
               *(undefined2 *)(*(int *)(param_1 + 0x4c) + 0x304));
    local_88 = 1;
    local_84 = &uStack_6c;
    local_80 = FUN_ram_00017d9c(&uStack_6c);
    iVar3 = *(int *)(param_1 + 0x4c);
    if (*(char *)(iVar3 + 0x30c) == '\0') {
      local_7c = (undefined2 *)(iVar3 + 0x304);
    }
    else {
      local_7c = &local_32;
      local_32 = (undefined2)*(undefined4 *)(iVar3 + 0x310);
    }
    local_78 = 2;
    uStack_70 = 0;
    local_74 = 0;
    iVar3 = FUN_ram_00251f68(*(undefined4 *)(iVar3 + 0x3d8),&local_88);
    if (iVar3 == 0) {
      (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
                (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xbff,
                 "sling_crypto_handshake success");
      iVar3 = *(int *)(param_1 + 0x4c);
      iVar13 = *(int *)(iVar3 + 0x3d8);
      *(undefined4 *)(iVar3 + 0x115c) = 0x80;
      local_3c[0] = 0x80;
      if (iVar13 == 0) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_create_set_key",0xc47,"Invalid Args")
        ;
      }
      else {
        gPP_PPL_MemSet(auStack_12c,0,0x80);
        iVar4 = FUN_ram_00251d3c(iVar13,auStack_12c,local_3c);
        if (iVar4 == 0) {
          uVar6 = *(uint *)(iVar3 + 0x115c);
          if (local_3c[0] <= uVar6) {
            iVar13 = FUN_ram_00251be8(iVar13,auStack_12c);
            if (iVar13 == 0) {
              gPP_PPL_MemCopy(iVar3 + 0x10dc,auStack_12c,local_3c[0]);
              puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
              *(uint *)(iVar3 + 0x115c) = local_3c[0];
              (*(code *)puVar2)(0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_create_set_key",0xc58,
                                "key len = %d",local_3c[0]);
              puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
              *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x3dc) = 1;
              (*(code *)puVar2)(0x23,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xc0a
                                ,"Encryption enabled and setting key to drm is success");
              (*(code *)PTR_FUN_ram_002740b4_ram_00381b60)
                        (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xc0d,
                         "sling_crypto_set_key success");
              goto LAB_ram_00116654;
            }
            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                      (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_create_set_key",0xc5d,
                       "Failed to set Key, error = %d",iVar13);
            goto LAB_ram_00116610;
          }
        }
        else {
          uVar6 = *(uint *)(iVar3 + 0x115c);
        }
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_create_set_key",0xc65,
                   "Failed to create Key or buffer insufficient, error = %d,buffer len = %d, new key len = %d"
                   ,iVar4,uVar6,local_3c[0]);
      }
LAB_ram_00116610:
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xc12,
                 "sling_crypto_set_key failed");
    }
    else {
      (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xc17,
                 "sling_crypto_handshake fail, e_ret_val = %d",iVar3);
    }
  }
  else {
    (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
              (0x30,"streaming_mgr_ssm_sss.c","strm_mgr_ts_encrypt_param_set",0xc23,
               "px_sess_info->us_session_id:%u, Failed to fetch box password from strm_mgr. Fetch from config instead.e_err_val: %d, x_sess_post_data.puc_data: %p,x_box_pwd.uca_pwd: NULL?"
               ,*(undefined2 *)(*(int *)(param_1 + 0x4c) + 0x304),iVar3,local_a0);
  }
  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
            (0x23,"streaming_mgr_ssm_sss.c","strm_mgr_m_sss_check_encryption",0x13d,
             "strm_mgr_ts_encrypt_param_set fail");
LAB_ram_00116654:
  uVar8 = FUN_ram_000e83f4(iVar12 + 0x30c);
  *(undefined4 *)(iVar12 + 0x1428) = uVar8;
  uVar8 = FUN_ram_00115b28(param_1,iVar12);
  return uVar8;
}


