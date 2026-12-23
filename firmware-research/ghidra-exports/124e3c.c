
uint FUN_ram_00124e3c(uint *param_1,int param_2,int param_3,int param_4,int param_5)

{
  ushort uVar1;
  undefined *puVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined2 uVar5;
  int iVar6;
  uint *puVar7;
  short sVar8;
  ushort uVar9;
  char *pcVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  bool bVar19;
  bool bVar20;
  undefined8 uVar21;
  uint uStack_1c0;
  uint local_1bc;
  uint local_1a8;
  int local_1a4;
  int local_1a0;
  undefined1 auStack_18c [7];
  undefined1 local_185;
  undefined1 uStack_184;
  undefined1 local_17d;
  undefined4 local_17c;
  char local_177;
  byte local_176;
  undefined1 local_10f;
  undefined1 local_10e;
  undefined1 local_10d;
  undefined1 local_10c;
  int iStack_d0;
  int iStack_cc;
  uint uStack_c8;
  int iStack_c4;
  int iStack_c0;
  int iStack_bc;
  undefined4 uStack_b8;
  undefined4 *puStack_b4;
  undefined4 uStack_b0;
  uint *puStack_ac;
  uint *puStack_a8;
  uint *puStack_a4;
  uint *puStack_a0;
  uint *puStack_9c;
  uint *puStack_98;
  uint *puStack_94;
  uint *puStack_90;
  uint uStack_8c;
  uint uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 local_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 local_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  uint uStack_5c;
  uint uStack_58;
  int iStack_54;
  uint local_50;
  undefined4 uStack_4c;
  int iStack_48;
  undefined4 local_44;
  undefined4 uStack_40;
  char local_39;
  
  uStack_8c = 0;
  uStack_88 = 0;
  uStack_84 = 0;
  uStack_80 = 0;
  uStack_7c = 0;
  local_78 = 0;
  uStack_74 = 0;
  uStack_70 = 0;
  uStack_40 = 0;
  FUN_ram_000185a0(auStack_18c,0,0xbc);
  local_44 = 0;
  if ((((param_2 == 0) || (param_1 == (uint *)0x0)) || (param_4 == 0)) ||
     (((param_3 == 0 || (param_5 == 0)) || (*(int *)(param_3 + 0x100) == 0)))) {
    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
              (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",0x119d,
               "Invalid arguments passed: %p, %p, %p, %p, %p",param_1,param_2,param_3,param_4,
               param_5);
    local_1a8 = 3;
  }
  else {
    iVar17 = param_2 + 0x800;
    uVar9 = *(ushort *)(param_2 + 0x728) & 1;
    uVar1 = uVar9;
    if ((*(char *)(param_2 + 0x1253) == '\0') && (uVar1 = 0, *(int *)(param_2 + 0x1290) == 0)) {
      uVar1 = uVar9;
    }
    if (*(ushort *)(param_2 + 0x728) == 0) {
      pcVar10 = "FALSE";
      if (*(int *)(param_2 + 0x1244) != 0) {
        pcVar10 = "TRUE";
      }
      (*(code *)PTR_FUN_ram_002740a0_ram_00381b5c)
                (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",0x11b2,
                 "b_wait_for_key_frame is %s",pcVar10,PTR_FUN_ram_002740a0_ram_00381b5c,param_3);
    }
    puVar2 = PTR_FUN_ram_0027408c_ram_00381b58;
    if ((*(char *)(param_2 + 0x1260) == '\0') &&
       (("esume" < *(char **)(param_3 + 0x20) || (4 < *(ushort *)(iVar17 + -0xd8))))) {
      uVar4 = gPP_PPL_GetSystemTime();
      (*(code *)puVar2)(0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",0x11c4
                        ,
                        "After i frame, analytics ts sbsdk_session log time = %dui_nw_byte_sent_cnt %d\n"
                        ,uVar4,*(undefined4 *)(param_3 + 0x20));
      if ((*(int *)(param_2 + 0x1264) != 0) && (*(int *)(param_2 + 0x1268) != 0)) {
        FUN_ram_001215b4(param_2,param_4);
        FUN_ram_0012150c(*(undefined2 *)(param_4 + 0xe4),*(undefined1 *)(param_2 + 0x126c));
      }
      sVar8 = *(short *)(param_4 + 0xe4);
      local_50 = 0;
      uStack_4c = 0;
      iStack_48 = 0;
      iStack_54 = 0;
      local_39 = '\0';
      if (sVar8 == 0) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x23,"streaming_mgr_sss_private.c",
                   "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xdd6,
                   "Invalid argument(s)");
      }
      else {
        iVar14 = gPP_PPL_GetSystemTime();
        iVar16 = FUN_ram_00047d28(sVar8,&uStack_4c,&local_39);
        if (iVar16 == 0) {
          iVar16 = FUN_ram_000185f4(uStack_4c,6,&iStack_48);
          if (iVar16 == 0) {
            iVar16 = FUN_ram_000185f4(uStack_4c,8,&iStack_54);
            if (iVar16 == 0) {
              iVar16 = FUN_ram_00019134(uStack_4c,0x15,"SLING_RSP_SUCCESS",0);
              if (iVar16 == 0) {
                iVar16 = FUN_ram_00018924(uStack_4c,0x14,0,0);
                if (iVar16 == 0) {
                  uVar15 = (iVar14 - iStack_54) - iStack_48;
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x23,"streaming_mgr_sss_private.c",
                             "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe0a,
                             "time_till_first_segment_send = %d\n",uVar15);
                  iVar14 = FUN_ram_000185f4(uStack_4c,0x2a,&local_50);
                  if (iVar14 == 0) {
                    bVar19 = uVar15 == 0;
                    bVar20 = (int)uVar15 < 0;
                    if (local_50 != 0) {
                      if (uVar15 < local_50) {
                        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                  (0x30,"streaming_mgr_sss_private.c",
                                   "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe1c,
                                   "early engage duration more than time till send  ???????");
                      }
                      else {
                        uVar15 = uVar15 - local_50;
                      }
                      bVar19 = uVar15 == 0;
                      bVar20 = (int)uVar15 < 0;
                    }
                  }
                  else {
                    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                              (0x23,"streaming_mgr_sss_private.c",
                               "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe11,
                               " Failed to get EE ON duration %d",0);
                    bVar19 = uVar15 == 0;
                    bVar20 = (int)uVar15 < 0;
                  }
                  if ((!bVar19 && !bVar20) && (iStack_48 != 0)) {
                    pcVar10 = "false";
                    if (local_39 != '\0') {
                      pcVar10 = "true";
                    }
                    (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                              (0x23,"streaming_mgr_sss_private.c",
                               "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe25,
                               " b_is_analytics_send = %s ",pcVar10);
                    if (local_39 == '\0') {
                      iVar14 = FUN_ram_00018924(uStack_4c,10,uVar15,1);
                      if (iVar14 == 0) {
                        iVar14 = FUN_ram_00047ae4(sVar8);
                        if (iVar14 == 0) {
                          iVar14 = FUN_ram_000481c0(sVar8);
                          if (iVar14 != 0) {
                            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                      (0x23,"streaming_mgr_sss_private.c",
                                       "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe3a,
                                       "sbsdk_on_connnect_sess_analytics_release_table_handle failed: %d."
                                       ,iVar14);
                          }
                        }
                        else {
                          (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                    (0x23,"streaming_mgr_sss_private.c",
                                     "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe33,
                                     "error %d. Failed in sbsdk_on_connect_sess_analytics_set_send_analytics"
                                    );
                        }
                      }
                      else {
                        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                  (0x23,"streaming_mgr_sss_private.c",
                                   "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe2c,
                                   "error %d. Failed in sbsdk_on_connect_sess_analytics_get_hdl",0);
                      }
                    }
                  }
                }
                else {
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x23,"streaming_mgr_sss_private.c",
                             "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xe06,
                             "error %d. Failed in analytics_log_set_int_data for outcome",0);
                }
              }
              else {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x23,"streaming_mgr_sss_private.c",
                           "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xdfd,
                           "error %d. Failed in analytics_log_set_str_data for error_Code",0);
              }
            }
            else {
              (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                        (0x23,"streaming_mgr_sss_private.c",
                         "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xdf4,
                         " Failed to log time_till_strm_start  error %d",0);
            }
          }
          else {
            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                      (0x23,"streaming_mgr_sss_private.c",
                       "tsstrm_sss_update_strm_start_time_sbsdk_sess_connect",0xdeb,
                       "error %d. Failed in sbsdk_on_connect_sess_analytics_get_hdl",0);
          }
        }
      }
      *(undefined4 *)(param_2 + 0x1264) = 0;
      *(undefined1 *)(param_2 + 0x1260) = 1;
      *(undefined4 *)(param_2 + 0x1268) = 0;
    }
    if ((*(int *)(iVar17 + -0xd0) == 0) ||
       (uVar15 = gPP_PPL_GetSystemTime(), *(int *)(iVar17 + -0xd0) + 400000U <= uVar15)) {
      *(undefined4 *)(iVar17 + -0xd0) = 0;
    }
    local_1bc = 0;
    uVar11 = *(uint *)(param_5 + 0xc);
    *(undefined4 *)(param_3 + 0x14) = 0;
    *(undefined4 *)(param_3 + 0xc) = 0;
    uStack_1c0 = 0;
    local_1a4 = 0;
    iVar16 = *(int *)(param_5 + 8);
    local_1a0 = 0;
    iVar14 = 0;
    uVar15 = 0;
    local_1a8 = 1;
    do {
      gPP_PPL_MemSet(auStack_18c,0,0xbc);
      uVar21 = FUN_ram_0016bbbc(param_1,param_2,auStack_18c,0xbc);
      puVar2 = PTR_FUN_ram_002740a0_ram_00381b5c;
      if (*(int *)(param_2 + 0x1248) == 0) {
        iVar6 = *(int *)(param_5 + 0xc);
      }
      else {
        uVar5 = *(undefined2 *)(param_2 + 0x304);
        uVar4 = gPP_PPL_GetSystemTime();
        uVar21 = (*(code *)puVar2)(0x23,"streaming_mgr_sss_private.c",
                                   "strm_mgr_m_sss_parse_ts_and_send",0x1216,
                                   "SID:%d, TS: %d, OUT Discontinuity %d on null pkt %u bytes left %u bytes parsed :%u\n"
                                   ,uVar5,uVar4,*(undefined4 *)(param_2 + 0x1248),
                                   *(undefined2 *)(iVar17 + -0xd8),uVar11,uVar15);
        local_177 = (char)*(undefined4 *)(param_2 + 0x1248);
        *(undefined4 *)(param_2 + 0x1248) = 0;
        iVar6 = *(int *)(param_5 + 0xc);
      }
      iVar18 = (iVar6 - uVar11) + iVar16;
      if (0xbb < uVar11) {
        uVar15 = 0;
        uVar12 = uVar11;
        do {
          uVar11 = uVar12 - 0xbc;
          iVar14 = FUN_ram_001284b8(param_1,param_2,(iVar6 - uVar12) + iVar16,uVar12,&uStack_8c);
          if (iVar14 == 3) {
            uVar21 = (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                               (0x23,"streaming_mgr_sss_private.c",
                                "strm_mgr_m_sss_parse_ts_and_send",0x1239,
                                "strm_mgr_m_sss_ts_parser failed: %d, ui_bytes_left: %d",3,uVar12);
            iVar6 = (int)((ulonglong)uVar21 >> 0x20);
            uVar4 = (undefined4)uVar21;
          }
          else {
            if (iVar14 != 1) {
              (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                        (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",
                         0x123f,"strm_mgr_m_sss_ts_parser failed: %d.",iVar14);
              goto LAB_ram_001256e4;
            }
            if (*(int *)(param_2 + 0x1244) == 1) {
              if ((char)local_78 == '\0') {
                iVar18 = iVar18 + 0xbc;
                uVar15 = 0;
                *(int *)(param_2 + 0x124c) = *(int *)(param_2 + 0x124c) + 1;
                uVar4 = 1;
                iVar6 = param_2;
                goto joined_r0x0012518c;
              }
              sVar8 = *(short *)(param_4 + 0xe4);
              local_39 = '\0';
              uStack_4c = 0;
              local_50 = 0;
              iStack_54 = 0;
              if (sVar8 == 0) {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x23,"streaming_mgr_sss_private.c",
                           "tsstrm_sss_update_strm_ready_time_sbsdk_sess_connect",0xd83,
                           "Invalid Param");
              }
              else {
                iVar6 = gPP_PPL_GetSystemTime(1,param_2);
                iVar13 = FUN_ram_00047d28(sVar8,&uStack_4c,&local_39);
                if (iVar13 == 0) {
                  iVar13 = FUN_ram_000185f4(uStack_4c,6,&local_50);
                  if (iVar13 == 0) {
                    iVar13 = FUN_ram_000185f4(uStack_4c,8,&iStack_54);
                    if (iVar13 == 0) {
                      iVar13 = (iVar6 - local_50) - iStack_54;
                      if ((iVar6 - local_50 != iStack_54) && (local_50 != 0)) {
                        iVar6 = FUN_ram_00018924(uStack_4c,9,iVar13,0);
                        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                  (0x23,"streaming_mgr_sss_private.c",
                                   "tsstrm_sss_update_strm_ready_time_sbsdk_sess_connect",0xdab,
                                   "time_till_stream_ready = %d ",iVar13);
                        if (iVar6 != 0) {
                          (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                    (0x23,"streaming_mgr_sss_private.c",
                                     "tsstrm_sss_update_strm_ready_time_sbsdk_sess_connect",0xdae,
                                     "error %d. Failed in analytics_log_set_int_data",0);
                        }
                      }
                      goto LAB_ram_00125464;
                    }
                    uVar4 = 0xda0;
                    pcVar10 = " Failed to log time_till_strm_start  error %d";
                  }
                  else {
                    uVar4 = 0xd97;
                    pcVar10 = "error %d. Failed in analytics_log_get_int_data";
                  }
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x23,"streaming_mgr_sss_private.c",
                             "tsstrm_sss_update_strm_ready_time_sbsdk_sess_connect",uVar4,pcVar10,0)
                  ;
                }
              }
LAB_ram_00125464:
              (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                        (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",
                         0x1258,"SID:%d, Found I-frame. TS packets discarded: %d.",
                         *(undefined2 *)(param_2 + 0x304),*(undefined4 *)(param_2 + 0x124c));
              local_1a4 = 1;
              FUN_ram_00017dc0("\nSID:%d, Found I-frame. TS packets discarded: %d.\n",
                               *(undefined2 *)(param_2 + 0x304),*(undefined4 *)(param_2 + 0x124c));
              FUN_ram_0016b970(param_1,param_2,auStack_18c,0xbc,&uStack_8c);
              uVar21 = FUN_ram_0016b4a0(param_2,&uStack_8c,param_2 + 0x1248,&uStack_40);
              *(undefined4 *)(param_2 + 0x124c) = 0;
              *(undefined4 *)(param_2 + 0x1244) = 0;
              sVar8 = *(short *)(iVar17 + -0xd8);
              local_1a0 = 1;
            }
            else {
              FUN_ram_0016b970(param_1,param_2,auStack_18c,0xbc,&uStack_8c);
              uVar21 = FUN_ram_0016b4a0(param_2,&uStack_8c,param_2 + 0x1248,&uStack_40);
              sVar8 = *(short *)(iVar17 + -0xd8);
            }
            if (sVar8 == 1) {
              uVar21 = gPP_PPL_GetSystemTime();
              *(int *)(param_2 + 0x10d0) = (int)uVar21;
            }
            if (((*(char *)(param_2 + 0x10cc) == '\0') &&
                (puVar7 = (uint *)(uStack_1c0 | local_1bc), puVar7 == (uint *)0x0)) &&
               ((local_176 & 0x10) != 0)) {
              uVar21 = gPP_PPL_GetSystemTime();
              if ((uint)((int)uVar21 - *(int *)(param_2 + 0x10d0)) < 5000) {
                uStack_1c0 = 0;
                local_1bc = 0;
              }
              else {
                uStack_1c0 = uStack_8c;
                local_1bc = uStack_88;
                uStack_5c = uStack_8c;
                uStack_58 = uStack_88;
                puStack_94 = puVar7;
                puStack_90 = puVar7;
                if (uStack_8c == 0 && uStack_88 == 0) {
                  puStack_ac = puVar7;
                  puStack_a8 = puVar7;
                  puStack_a4 = puVar7;
                  puStack_a0 = puVar7;
                  puStack_9c = puVar7;
                  puStack_98 = puVar7;
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_msg_set_start_pts_cmd",
                             0x1907,"Invalid args: %p, %p.",param_1,0,0);
                }
                else {
                  puStack_a8 = (uint *)&DAT_ram_00000023;
                  puStack_98 = (uint *)(uint)*(ushort *)(param_2 + 0x304);
                  puStack_9c = (uint *)&DAT_ram_00000002;
                  puStack_a0 = &uStack_5c;
                  puStack_a4 = (uint *)&DAT_ram_00000008;
                  puStack_ac = param_1;
                  iVar6 = FUN_ram_0005b928(&puStack_ac);
                  if (iVar6 == 0) {
                    uVar21 = (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                       (0x23,"streaming_mgr_sss_private.c",
                                        "strm_mgr_m_msg_set_start_pts_cmd",0x191d,
                                        "SID:%d, sending pts info for buffer bar is success. TS: %llu"
                                        ,*(undefined2 *)(param_2 + 0x304),uStack_5c,uStack_58);
                    *(undefined1 *)(param_2 + 0x10cc) = 1;
                    goto LAB_ram_0012551a;
                  }
                  (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                            (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_msg_set_start_pts_cmd",
                             0x1917,"strm_mgr_post_message failed: %u.",iVar6);
                }
                uVar21 = (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                                   (0x23,"streaming_mgr_sss_private.c",
                                    "strm_mgr_m_sss_parse_ts_and_send",0x1292,
                                    "set start pts failed: %llu.",uStack_8c,uStack_88);
              }
LAB_ram_0012551a:
              iVar6 = *(int *)(param_2 + 0x1248);
              *(undefined4 *)(param_2 + 0x10c8) = 1;
            }
            else {
              iVar6 = *(int *)(param_2 + 0x1248);
            }
            if (iVar6 != 0) {
              *(undefined4 *)(param_2 + 0x10c8) = 1;
              local_1a0 = 1;
              uVar11 = uVar12;
              goto LAB_ram_00125230;
            }
            uVar4 = (undefined4)uVar21;
            uVar15 = uVar15 + 0xbc;
            iVar6 = (int)((ulonglong)uVar21 >> 0x20);
          }
joined_r0x0012518c:
          uVar21 = CONCAT44(iVar6,uVar4);
          if (uVar11 < 0xbc) goto LAB_ram_00125226;
          iVar6 = *(int *)(param_5 + 0xc);
          uVar12 = uVar11;
        } while( true );
      }
      uVar15 = 0;
LAB_ram_00125226:
      if (iVar14 != 1) {
LAB_ram_001256e4:
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",0x12a7,
                   "strm_mgr_m_sss_ts_parser failed: %d.",iVar14);
        break;
      }
LAB_ram_00125230:
      puVar2 = PTR_FUN_ram_002740a0_ram_00381b5c;
      uVar4 = (undefined4)((ulonglong)uVar21 >> 0x20);
      if ((uVar15 == 0) && (*(int *)(param_2 + 0x1244) == 1)) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",0x12b5,
                   "SID:%d, Wait for Key Frame, Discard NULL packet:%d,Byte[21]=%d,Byte[22]=%d,LPTS=%lld,CPTS:%lld,FlushTri:%d"
                   ,*(undefined2 *)(param_2 + 0x304),*(undefined2 *)(iVar17 + -0xd8),local_177,
                   local_176,*(undefined4 *)(param_2 + 0x400),*(undefined4 *)(param_2 + 0x404),
                   uStack_84,uStack_80,*(undefined4 *)(iVar17 + -0xcc));
        FUN_ram_00017dc0("\n SID:%d, Wait for Key Frame! Discard NULL packet:%d,Byte[21]=%d,Byte[22]=%d,LPTS=%lld,CPTS:%lld,FlushTri:%d\n"
                         ,*(undefined2 *)(param_2 + 0x304),*(undefined2 *)(iVar17 + -0xd8),local_177
                         ,local_176,*(undefined4 *)(param_2 + 0x400),
                         *(undefined4 *)(param_2 + 0x404),uStack_84,uStack_80,
                         *(undefined4 *)(iVar17 + -0xcc));
        local_1a8 = 0;
        break;
      }
      if ((uVar11 < 0xbc) && (*(int *)(param_2 + 0x1248) != 0)) {
        uVar5 = *(undefined2 *)(param_2 + 0x304);
        uVar4 = gPP_PPL_GetSystemTime((int)uVar21,uVar4);
        (*(code *)puVar2)(0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",
                          0x12cc,
                          "SID:%d, TS: %d, IN Discontinuity %d  on null pkt %u bytes left %u bytes parsed :%u\n"
                          ,uVar5,uVar4,*(undefined4 *)(param_2 + 0x1248),
                          *(undefined2 *)(iVar17 + -0xd8),uVar11,uVar15);
        local_177 = (char)*(undefined4 *)(param_2 + 0x1248);
        *(undefined4 *)(param_2 + 0x1248) = 0;
        if (*(int *)(param_2 + 0x3dc) == 1) {
LAB_ram_00125804:
          if (uVar1 == 0) goto LAB_ram_00125258;
          uVar12 = (uVar15 & 0xfffffff0) + 0x10;
        }
        else {
LAB_ram_00125258:
          local_17d = 0;
          uVar12 = uVar15;
        }
        local_17c._0_2_ = CONCAT11((char)(uVar12 >> 0x10),(char)(uVar12 >> 0x18));
        local_17c = CONCAT13((char)uVar12,(int3)CONCAT22((short)(uVar12 >> 8),(undefined2)local_17c)
                            );
        FUN_ram_0016b398(param_2,0xf78,0);
        FUN_ram_0016b35c(param_2,uVar12,uVar15);
        if (*(char *)(param_2 + 0x1160) != '\0') {
          local_44 = 0;
          FUN_ram_00121680(param_2,iVar18,uVar15,0);
          local_10f = (undefined1)((uint)local_44 >> 0x18);
          local_10e = (undefined1)((uint)local_44 >> 0x10);
          local_10d = (undefined1)((uint)local_44 >> 8);
          local_10c = (undefined1)local_44;
        }
        puVar2 = PTR_FUN_ram_002740a0_ram_00381b5c;
        if ((local_1a4 == 0) && (local_1a0 == 0)) {
          iVar14 = FUN_ram_00124c20(param_1,param_2,param_3,param_4,auStack_18c);
          local_1a4 = local_1a0;
        }
        else {
          uVar4 = gPP_PPL_GetSystemTime();
          (*(code *)puVar2)(0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",
                            0x1317,
                            "TS: %d,Encrypt:%d, Sending NUL packet:%d over NW buffer. Disc:%d, Lenght:%d"
                            ,uVar4,*(undefined4 *)(param_2 + 0x3dc),*(undefined2 *)(iVar17 + -0xd8),
                            *(undefined4 *)(param_2 + 0x1248),0);
          uVar3 = local_17d;
          sVar8 = CONCAT11(local_185,uStack_184);
          if ((local_1a4 == 1) || (local_177 != '\0')) {
            local_6c = local_17c;
            local_17c = 0x78010000;
            local_10f = 0;
            local_10e = 0;
            local_10d = 0;
            local_10c = 0;
            local_17d = 0;
            FUN_ram_00122a88(param_1,param_2,param_3,param_4,auStack_18c,0xbc,1);
            FUN_ram_00122a88(param_1,param_2,param_3,param_4,param_2 + 0x7dc,0xbc,1);
            FUN_ram_00122a88(param_1,param_2,param_3,param_4,param_2 + 0x898,0xbc,1);
            sVar8 = *(short *)(iVar17 + -0xd8) + 1;
            *(int *)(param_2 + 0x141c) = *(int *)(param_2 + 0x141c) + 0x234;
            *(int *)(param_2 + 0x1420) = *(int *)(param_2 + 0x1420) + 0x234;
            local_17c = local_6c;
            local_176 = 0;
            *(short *)(iVar17 + -0xd8) = sVar8;
            local_177 = '\0';
            local_1a4 = 0;
          }
          local_185 = (undefined1)((ushort)sVar8 >> 8);
          uStack_184 = (undefined1)sVar8;
          local_10f = (undefined1)((uint)local_44 >> 0x18);
          local_10e = (undefined1)((uint)local_44 >> 0x10);
          local_10d = (undefined1)((uint)local_44 >> 8);
          local_10c = (undefined1)local_44;
          local_17d = uVar3;
          iVar14 = FUN_ram_00122a88(param_1,param_2,param_3,param_4,auStack_18c,0xbc,local_1a0);
        }
        if (-1 < iVar14) {
          iStack_d0 = 0;
          puStack_a0 = (uint *)0x0;
          iStack_cc = 0;
          uStack_c8 = 0;
          iStack_c4 = 0;
          iStack_c0 = 0;
          iStack_bc = 0;
          uStack_b8 = 0;
          puStack_b4 = (undefined4 *)0x0;
          uStack_b0 = 0;
          local_6c = 0;
          uStack_68 = 0;
          uStack_64 = 0;
          uStack_60 = 0;
          puStack_ac = (uint *)0x0;
          puStack_a8 = (uint *)0x0;
          puStack_a4 = (uint *)0x0;
          if ((*(int *)(param_3 + 0x100) == 0) || (iVar18 == 0)) {
            (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                      (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_ts_send",0xe93,
                       "Invalid arguments passed: %p, %p, %p, %p, %p",param_1,param_2,param_3,
                       param_4,param_5);
            local_1a8 = 3;
          }
          else {
            if ((*(int *)(param_2 + 0x3dc) == 1) && (uVar1 != 0)) {
              iVar14 = 0x10 - (uVar15 & 0xf);
            }
            else {
              iVar14 = 0;
            }
            if (*(int *)(param_2 + 0x1234) != 0) {
              iVar6 = *(int *)(param_2 + 0x1238);
              if ((iVar6 != 0) && (uVar15 + 0xbc < *(uint *)(param_2 + 0x123c))) {
                gPP_PPL_MemCopy(iVar6,auStack_18c,0xbc);
                gPP_PPL_MemCopy(iVar6 + 0xbc,iVar18,uVar15);
                FUN_ram_00018720(iVar6,uVar15 + 0xbc,1,*(undefined4 *)(param_2 + 0x1234));
              }
            }
            if ((((*(int *)(iVar17 + -0x2fc) == 0x70) || (*(int *)(iVar17 + -0x2fc) == 0x13)) ||
                (*(int *)(param_5 + 0x10) != 0)) ||
               ((*(int *)(param_2 + 0x3dc) != 1 || (uVar1 == 0)))) {
              local_1a8 = FUN_ram_00122a88(param_1,param_2,param_3,param_4,iVar18,uVar15,local_1a0);
              local_1a8 = local_1a8 >> 0x1f;
            }
            else {
              if (local_1a0 != 0) {
                gPP_PPL_MemCopy(&puStack_ac,iVar18 + uVar15,iVar14);
              }
              if (*(char *)(param_2 + 0x30c) == '\0') {
                uVar5 = *(undefined2 *)(param_2 + 0x304);
              }
              else {
                uVar5 = (undefined2)*(undefined4 *)(param_2 + 0x310);
              }
              local_6c = CONCAT31(CONCAT21(local_6c._2_2_,(char)uVar5),(char)((ushort)uVar5 >> 8));
              puStack_b4 = &local_6c;
              iStack_cc = *(int *)(param_1[0x13] + 0x73c) +
                          (iVar18 - *(int *)(param_1[0x13] + 0x738));
              uStack_b0 = 0x10;
              iVar13 = iVar14 + uVar15;
              uStack_b8 = 0;
              iStack_d0 = iVar18;
              uStack_c8 = uVar15;
              iStack_c4 = iVar18;
              iStack_c0 = iStack_cc;
              iStack_bc = iVar13;
              iVar6 = FUN_ram_00251a84(*(undefined4 *)(param_2 + 0x3d8),&iStack_d0);
              if (iVar6 != 0) {
                (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                          (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_ts_send",0xefd,
                           "error: SBSDK_ERROR_E: %d sling_crypto_encrypt fail, drm err: %d",1,iVar6
                          );
                FUN_ram_00018084("TS encrypt failed");
              }
              if (*(char *)(param_2 + 0x1160) != '\0') {
                FUN_ram_00121680(param_2,iVar18,iVar13,1,0);
              }
              local_1a8 = FUN_ram_00122a88(param_1,param_2,param_3,param_4,iVar18,iVar13,local_1a0);
              local_1a8 = local_1a8 >> 0x1f;
              if (local_1a0 != 0) {
                gPP_PPL_MemCopy(iVar18 + uVar15,&puStack_ac,iVar14);
              }
            }
          }
        }
      }
      else {
        if (uVar15 != 0) {
          if (*(int *)(param_2 + 0x3dc) == 1) goto LAB_ram_00125804;
          goto LAB_ram_00125258;
        }
        uVar4 = gPP_PPL_GetSystemTime((int)uVar21,uVar4);
        (*(code *)puVar2)(0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",
                          0x12e6,
                          "TS: %d, IN Discontinuity on 1st 188 byte: %d  on null pkt %u bytes left %u\n"
                          ,uVar4,*(undefined4 *)(param_2 + 0x1248),*(undefined2 *)(iVar17 + -0xd8),
                          uVar11);
      }
      iVar14 = 1;
    } while (0xbb < uVar11);
    if ((*(uint *)(param_3 + 0x18) & 4) == 0) {
      iVar17 = FUN_ram_0003db70(*(undefined4 *)(param_3 + 0x100));
      if (iVar17 != 0) {
        (*(code *)PTR_FUN_ram_0027408c_ram_00381b58)
                  (0x23,"streaming_mgr_sss_private.c","strm_mgr_m_sss_parse_ts_and_send",0x1343,
                   "%s sbsdk_cmn_imc_free_buffer failed [%d]","strm_mgr_m_sss_parse_ts_and_send:",
                   iVar17);
      }
      *(undefined4 *)(param_3 + 0x100) = 0;
    }
  }
  return local_1a8;
}


