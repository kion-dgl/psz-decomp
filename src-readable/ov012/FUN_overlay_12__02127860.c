// FUN_overlay_12__02127860 - readable. matched: src/ov012/FUN_overlay_12__02127860.c
/* Deduct the Weapon Fortification Meseta fee when the player can afford it. */
#define OV_SELF_02127860
#include "psz_ov012_a.h"

int CityFacA_FortifyChargeCost(int *p) {char *inventory=EquipBag_GetInstance()+16;int *money=SaveMgr_GetActiveRecord(EquipBag_GetInstance());int available=money[13],price;void *item;if(p[5]>=0){item=G8ActionMgr_LookupEntry(inventory,p[5]);if(EquipItem_IsEmpty(item))return 0;price=CityFacA_FortifyCalcCost(p,item);if(available>=price){money[13]-=price;return 1;}}return 0;}
