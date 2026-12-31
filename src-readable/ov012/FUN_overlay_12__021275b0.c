// FUN_overlay_12__021275b0 - readable. matched: src/ov012/FUN_overlay_12__021275b0.c
/* Check whether the player's bag contains any weapon eligible for fortification. */
#define OV_SELF_021275B0
#include "psz_ov012_a.h"

int CityFacA_FortifyHasAnyWeapon(void *s){int count=0,i,n;char *items=EquipBag_GetInstance()+16;n=OV012A_DEREF_S16(items+8);for(i=0;i<n;i++){void *item=G8ActionMgr_LookupEntry(items,i);if(!EquipItem_IsEmpty(item)&&CityFacA_FortifyIsWeaponValid(s,item))count++;}return count>0?1:0;}
