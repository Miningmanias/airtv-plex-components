
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_ram_00252e98(byte *param_1,int param_2,char *param_3,uint *param_4)

{
  byte bVar1;
  char *pcVar2;
  byte bVar3;
  char cVar4;
  char cVar5;
  uint uVar6;
  
  if ((((param_2 == 0) || (param_1 == (byte *)0x0)) || (param_4 == (uint *)0x0)) ||
     ((uVar6 = param_2 * 2, param_3 == (char *)0x0 || (*param_4 < uVar6 + 1)))) {
    return 2;
  }
  _DAT_auxregs_0008 = 0x252ec8;
  _DAT_auxregs_000c = 0x252f0a;
  pcVar2 = param_3;
  do {
    bVar3 = *param_1;
    param_1 = param_1 + 1;
    bVar1 = bVar3 >> 4;
    bVar3 = bVar3 & 0xf;
    cVar5 = bVar1 + 0x30;
    if (9 < bVar1) {
      cVar5 = bVar1 + 0x57;
    }
    cVar4 = bVar3 + 0x30;
    if (9 < bVar3) {
      cVar4 = bVar3 + 0x57;
    }
    *pcVar2 = cVar5;
    pcVar2[1] = cVar4;
    pcVar2 = pcVar2 + 2;
    *pcVar2 = '\0';
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  param_3[uVar6] = '\0';
  *param_4 = uVar6;
  return 0;
}


