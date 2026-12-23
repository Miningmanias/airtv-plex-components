
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_ram_00145574(int param_1,ushort param_2,int param_3,byte *param_4)

{
  byte bVar1;
  byte *pbVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  byte *pbVar9;
  uint uVar10;
  byte *pbVar11;
  byte *pbVar12;
  undefined1 auStack_50 [16];
  byte local_40 [15];
  byte local_31 [17];
  byte abStack_20 [2];
  undefined2 local_1e;
  
  uVar10 = (uint)param_2;
  if (((param_3 == 0) || (param_1 == 0)) || (param_4 == (byte *)0x0)) {
    return;
  }
  FUN_ram_000185a0(local_40,0,0x10);
  pbVar9 = local_31 + 1;
  FUN_ram_000185a0(pbVar9,0,0x10);
  local_1e = param_2;
  gPP_PPL_MemMove(pbVar9,param_1,0x10);
  gPP_PPL_MemMove(local_40,param_3,0x10);
  gPP_PPL_MemSet(param_4,0,0x10);
  iVar7 = 1;
  iVar6 = 3;
  iVar8 = 0;
  if ((param_2 & 1) != 0) goto LAB_ram_00145718;
  do {
    iVar5 = 0;
    do {
      pbVar11 = abStack_20 + -(int)pbVar9;
      bVar3 = 0;
      pbVar2 = pbVar9;
      do {
        bVar1 = *pbVar2;
        *pbVar2 = bVar3 | bVar1 << 1;
        pbVar2 = pbVar2 + 1;
        bVar3 = bVar1 >> 7;
        pbVar11 = pbVar11 + -1;
      } while (pbVar11 != (byte *)0x0);
      iVar5 = iVar5 + 1;
      local_31[1] = bVar3 | local_31[1];
    } while ((iVar5 <= iVar8) || (0x7ffffffe < iVar7 + -1));
    iVar8 = 0;
    do {
      pbVar11 = local_40 + -(int)auStack_50;
      uVar4 = 0;
      pbVar2 = local_40;
      do {
        iVar5 = uVar4 << 7;
        uVar4 = pbVar2[0xf] & 1;
        pbVar2[0xf] = (byte)iVar5 | pbVar2[0xf] >> 1;
        pbVar2 = pbVar2 + -1;
        pbVar11 = pbVar11 + -1;
      } while (pbVar11 != (byte *)0x0);
      iVar8 = iVar8 + 1;
      local_31[0] = (byte)(uVar4 << 7) | local_31[0];
    } while (iVar8 < iVar7 << 1);
    iVar8 = iVar7;
    while( true ) {
      local_40[0] = (byte)local_1e ^ local_40[0];
      pbVar12 = abStack_20 + -(int)pbVar9;
      local_31[2] = local_1e._1_1_ ^ local_31[2];
      local_40[1] = local_40[1] ^ local_1e._1_1_;
      local_31[1] = local_31[1] ^ (byte)local_1e;
      pbVar2 = param_4;
      pbVar11 = pbVar9;
      do {
        bVar3 = *pbVar11;
        pbVar11 = pbVar11 + 1;
        *pbVar2 = *pbVar2 ^ bVar3;
        pbVar2 = pbVar2 + 1;
        pbVar12 = pbVar12 + -1;
      } while (pbVar12 != (byte *)0x0);
      iVar7 = (int)pbVar9 - (int)local_40;
      pbVar2 = param_4;
      pbVar11 = local_40;
      do {
        bVar3 = *pbVar11;
        pbVar11 = pbVar11 + 1;
        *pbVar2 = *pbVar2 ^ bVar3;
        pbVar2 = pbVar2 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
      iVar7 = iVar8 + 1;
      iVar6 = iVar6 + 3;
      if (iVar7 == 0x11) {
        _DAT_auxregs_0008 = 0x1456ec;
        _DAT_auxregs_000c = 0x1456fc;
        return;
      }
      uVar10 = uVar10 >> 1;
      if ((uVar10 & 1) == 0) break;
LAB_ram_00145718:
      iVar8 = 0;
      do {
        pbVar11 = abStack_20 + -(int)pbVar9;
        bVar3 = 0;
        pbVar2 = pbVar9;
        do {
          bVar1 = *pbVar2;
          *pbVar2 = bVar3 | bVar1 << 1;
          pbVar2 = pbVar2 + 1;
          bVar3 = bVar1 >> 7;
          pbVar11 = pbVar11 + -1;
        } while (pbVar11 != (byte *)0x0);
        iVar8 = iVar8 + 1;
        local_31[1] = bVar3 | local_31[1];
      } while (iVar8 < iVar7 << 2);
      iVar8 = 0;
      do {
        pbVar11 = local_40 + -(int)auStack_50;
        uVar4 = 0;
        pbVar2 = local_40;
        do {
          iVar5 = uVar4 << 7;
          uVar4 = pbVar2[0xf] & 1;
          pbVar2[0xf] = (byte)iVar5 | pbVar2[0xf] >> 1;
          pbVar2 = pbVar2 + -1;
          pbVar11 = pbVar11 + -1;
        } while (pbVar11 != (byte *)0x0);
        iVar8 = iVar8 + 1;
        local_31[0] = (byte)(uVar4 << 7) | local_31[0];
      } while (iVar8 < iVar6);
      iVar8 = iVar7;
    }
  } while( true );
}


