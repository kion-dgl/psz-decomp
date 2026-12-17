// FUN_overlay_12__02126dac - readable. matched: src/ov012/FUN_overlay_12__02126dac.c
/* Deduct the Element Synthesis Meseta fee when the player can afford it. */
#define OV_SELF_02126DAC
#include "psz_ov012_a.h"

int CityFacA_ElemSynthChargeCost(int *p) {char *inventory=EquipBag_GetInstance()+16;int *money=SaveMgr_GetActiveRecord(EquipBag_GetInstance());int available=money[13],price;void *item;if(p[4]>=0){item=G8ActionMgr_LookupEntry(inventory,p[4]);if(EquipItem_IsEmpty(item))return 0;price=CityFacA_ElemSynthCalcCost(p,item);if(available>=price){money[13]-=price;return 1;}}return 0;}
