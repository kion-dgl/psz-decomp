// FUN_overlay_12__021277b0 - readable. matched: src/ov012/FUN_overlay_12__021277b0.c
/* Return nonzero when the player's Meseta covers the fortification fee. */
#define OV_SELF_021277B0
#include "psz_ov012_a.h"

int CityFacA_FortifyCanAfford(int *p) {int funds=SaveMgr_GetActiveRecord(EquipBag_GetInstance())[13];void *item;if(p[5]>=0){char *q=EquipBag_GetInstance();item=G8ActionMgr_LookupEntry(q+16,p[5]);if(EquipItem_IsEmpty(item))return 0;if(funds>=CityFacA_FortifyCalcCost(p,item))return 1;}return 0;}
