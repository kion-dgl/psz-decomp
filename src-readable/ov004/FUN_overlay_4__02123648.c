// FUN_overlay_4__02123648 - readable. matched: src/ov004/FUN_overlay_4__02123648.c
/* Load the player's seven equipped item slots (weapon, armor, 4 units, Mag). */
#define OV_SELF_02123648
#include "psz_ov004.h"

typedef struct FieldHud_EquipMenuLoadEquipped_Key4 {unsigned char b[4];} FieldHud_EquipMenuLoadEquipped_Key4;

void FieldHud_EquipMenuLoadEquipped(char *self){
FieldHudItem16 items[7];int indices[7];int i;
FieldHud_EquipMenuApplyPendingSel(self);G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance());if(!g_FieldHud_LocalPlayerRef)return;FbMem_ZeroBytes(items,112);
items[0]=*GlobalEquip_GetTertiaryPtr(EquipBag_GetInstance());items[1]=*GlobalEquip_GetSecondaryPtr(EquipBag_GetInstance());items[2]=*EquipBag_GetUnitItem(EquipBag_GetInstance(),0);items[3]=*EquipBag_GetUnitItem(EquipBag_GetInstance(),1);items[4]=*EquipBag_GetUnitItem(EquipBag_GetInstance(),2);items[5]=*EquipBag_GetUnitItem(EquipBag_GetInstance(),3);items[6]=*GlobalEquip_GetPrimaryPtr(EquipBag_GetInstance());
indices[0]=EquipBag_FindWeaponSlot(EquipBag_GetInstance());indices[1]=EquipBag_FindArmorSlot(EquipBag_GetInstance());indices[2]=EquipBag_FindEquippedUnit(EquipBag_GetInstance(),0);indices[3]=EquipBag_FindEquippedUnit(EquipBag_GetInstance(),1);indices[4]=EquipBag_FindEquippedUnit(EquipBag_GetInstance(),2);indices[5]=EquipBag_FindEquippedUnit(EquipBag_GetInstance(),3);indices[6]=EquipBag_FindMagSlot(EquipBag_GetInstance());
OV_S32_AT(self, 244)=0;
for(i=0;i<7;i++){
 FieldHud_EquipSlotClear(self+4+i*28);
 OV_S32_AT(self+20, OV_S32_AT(self, 244)*28)=i;
 if(FieldHud_EquipMenuIsUnitSlot(self,i)){
  FieldHudItem16 temp=*GlobalEquip_GetSecondaryPtr(EquipBag_GetInstance());
  FieldHud_EquipMenuLoadEquipped_Key4 key=*(FieldHud_EquipMenuLoadEquipped_Key4 *)&temp;
  if(ItemKey_IsEmpty(&key))continue;
  if(i-2==-1)continue;
  if(i-2>=(int)((temp.w[1]&(7<<22))>>22))continue;
 }
 BattleItemEntry_Copy(self+4+OV_S32_AT(self, 244)*28,&items[i]);
 OV_S32_AT(self+24, OV_S32_AT(self, 244)*28)=indices[i];
 OV_S32_AT(self+20, OV_S32_AT(self, 244)*28)=i;
 OV_S32_AT(self+28, OV_S32_AT(self, 244)*28)=1;
 (OV_S32_AT(self, 244))++;
}
OV_S32_AT(self, 204)=1;ItemInfoSlot_CopyAndSetMeta(ItemInfoWin_GetInstance(),self+4+OV_S32_AT(self, 220)*28,0,-1);OV_S32_AT(self, 208)=2;
}
