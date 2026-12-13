// FUN_overlay_12__02128528 - readable. matched: src/ov012/FUN_overlay_12__02128528.c
/* Step the Storage item-transfer panel state machine and counter display. */
#define OV_SELF_02128528
#include "psz_ov012_b.h"

int CityFacB_StorageItemPanel_Update(char *self){
 char *resource,*child;
 if(*OV_U32PTR((self+4))==0){
  if(*OV_U32PTR((self+8))==0)resource=EquipBag_GetInstance()+40;else resource=EquipBag_GetInstance()+28;
  if(*OV_U32PTR((self+8))==0)CityFac_StorageCounter_SyncBag(self+12,resource,2);else CityFac_StorageCounter_SyncBag(self+12,resource,1);
 }else {CityFac_StorageCounter_SyncBag(self+12,EquipBag_GetInstance()+16,0);}
 switch(*OV_U32PTR((self+20))){
 case 0:
  if(CityFac_UiInput_IsBlocked()){
   if(CityFacB_StorageItemPanel_NeedsSave(self)){
    *OV_U32PTR((self+20))=1;*OV_U32PTR((self+16))=3;
    CityFacB_StorageItemPanel_ClosePrompt(self);CityFac_ItemList_Destroy();return 0;
   }
   *OV_U32PTR((self+20))=2;return 0;
  }
  return CityFacB_StorageItemPanel_StepWorkflow(self);
 case 1:if(CityFacB_StorageItemPanel_StepExitSave(self))*OV_U32PTR((self+20))=2;return 0;
 case 2:child=*OV012B_CPPPTR((self+28));if(child)*OV_U32PTR((child+96))|=4;CityFac_UiInput_SetBlocked(1);return 0;
 default:return 0;
 }
}
