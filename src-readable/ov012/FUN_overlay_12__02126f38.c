// FUN_overlay_12__02126f38 - readable. matched: src/ov012/FUN_overlay_12__02126f38.c
/* Verify that the selected weapon and Element item form a valid synthesis pair. */
#define OV_SELF_02126F38
#define OV012A_V_EQUIPBAG_GETINSTANCE_2
#define OV012A_V_ITEMBAG_GETSLOT_1
#include "psz_ov012_a.h"

int CityFacA_ElemSynthCanCombinePair(int *self){unsigned char *inventory;unsigned int *first,*second;int subtype;if(self[5]<0||self[4]<0)return 1;inventory=EquipBag_GetInstance()+16;first=ItemBag_GetSlot(inventory,self[5]);second=ItemBag_GetSlot(inventory,self[4]);if(!first)return 1;if(!CityFacA_ItemCat_MapSubtypeIndex(first))return 1;if(!ItemSlot_HasQuantity(first))return 1;if(!second)return 1;if(!CityFacA_ElemSynthIsWeaponValid(self,second))return 1;subtype=((int)second[2]&0x3e000)>>13;if(subtype==CityFacA_ItemCat_MapSubtypeIndex(first))return 1;return 0;}
