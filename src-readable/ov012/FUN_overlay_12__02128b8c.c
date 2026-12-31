// FUN_overlay_12__02128b8c - readable. matched: src/ov012/FUN_overlay_12__02128b8c.c
/* Advance the Storage item panel's modal and save-commit state machine. */
#define OV_SELF_02128B8C
#include "psz_ov012_b.h"

int CityFacB_StorageItemPanel_StepWorkflow(char *self) {
    int result=*OV_U32PTR(OV012B_SYM_U32(g_CityFacB_ItemListViewPtr))==0,ready;
    char *child;
    switch(*OV_U32PTR((self+16))) {
    case 0:
        if(result&&CityFacB_StorageItemPanel_NeedsSave(self)) {
            result=0;
            *OV_U32PTR((self+16))=3;
        }
        break;
    case 1:
        CityFacB_StorageItemPanel_OpenErrorPrompt(self);
        *OV_U32PTR((self+16))=2;
        break;
    case 2:
        child=*OV012B_CPPPTR((self+28));
        if(child&&CityFac_Prompt_PollInput(child)>=0) {
            *OV_U32PTR((self+16))=0;
            CityFacB_StorageItemPanel_ClosePrompt(self);
            CityFacB_StorageItemPanel_RebuildList(self);
        }
        break;
    case 3:
        if(*OV_U32PTR((self+4))==0)ready=SaveMgr_StartSlotWrite(EquipBag_GetInstance());
        else ready=SaveMgr_StartSlotRead(EquipBag_GetInstance());
        if(ready) {
            CityFacB_StorageItemPanel_OpenSavePrompt(self,3);
            *OV_U32PTR((self+16))=4;
        } else {
            CityFacB_StorageItemPanel_OpenSavePrompt(self,5);
            *OV_U32PTR((self+16))=5;
        }
        return 0;
    case 4:
        child=*OV012B_CPPPTR((self+28));
        if(child) {
            *OV_U32PTR((child+96))|=4;
            if(!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
                *OV_U32PTR((self+48))=0;
                CityFacB_StorageItemPanel_OpenSavePrompt(self,6);
                return 1;
            }
        }
        return 0;
    case 5:
        child=*OV012B_CPPPTR((self+28));
        if(child&&CityFac_Prompt_PollInput(child)>=0)return 1;
        return 0;
    case 6:
        child=*OV012B_CPPPTR((self+28));
        if(child&&CityFac_Prompt_PollInput(child)>=0)return 1;
        return 0;
    }
    return result;
}
