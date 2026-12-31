// FUN_overlay_12__02126cb8 - readable. matched: src/ov012/FUN_overlay_12__02126cb8.c
/* Check whether the player's bag contains at least one Element item. */
#define OV_SELF_02126CB8
#define OV012A_V_G8ACTIONMGR_LOOKUPENTRY_1
#include "psz_ov012_a.h"

int CityFacA_ElemSynthHasAnyElement(void) {char *p=EquipBag_GetInstance()+16;int i,n=OV012A_DEREF_S16(p+8);for(i=0;i<n;i++){unsigned char *v=G8ActionMgr_LookupEntry(p,i);if(!EquipItem_IsEmpty(v)&&v[0]==3&&CityFacA_ItemCat_MapSubtypeIndex(v))return 1;}return 0;}
