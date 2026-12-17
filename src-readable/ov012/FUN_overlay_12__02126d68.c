// FUN_overlay_12__02126d68 - readable. matched: src/ov012/FUN_overlay_12__02126d68.c
/* Return nonzero when the player's Meseta covers the selected synthesis fee. */
#define OV_SELF_02126D68
#include "psz_ov012_a.h"

int CityFacA_ElemSynthCanAfford(int *p) {int funds=SaveMgr_GetActiveRecord(EquipBag_GetInstance())[13];void *item;if(p[4]>=0){char *q=EquipBag_GetInstance();item=G8ActionMgr_LookupEntry(q+16,p[4]);if(EquipItem_IsEmpty(item))return 0;if(funds>=CityFacA_ElemSynthCalcCost(p,item))return 1;}return 0;}
