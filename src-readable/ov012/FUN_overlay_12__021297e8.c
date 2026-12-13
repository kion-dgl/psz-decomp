// FUN_overlay_12__021297e8 - readable. matched: src/ov012/FUN_overlay_12__021297e8.c
/* Poll save completion while exiting the Storage Meseta panel. */
#define OV_SELF_021297E8
#include "psz_ov012_b.h"

int CityFacB_StorageMesetaPanel_StepExitSave(int *obj) {
    switch(obj[3]) {
    case 1:
        {
            int is_valid;
            if(obj[1]==0)is_valid=SaveMgr_StartSlotWrite(EquipBag_GetInstance());
            else is_valid=SaveMgr_StartSlotRead(EquipBag_GetInstance());
            if(is_valid) {
                CityFacB_StorageMesetaPanel_OpenSavePrompt(obj,1);
                obj[3]=2;
            } else
            return 1;
            return 0;
        }
    case 2:
        if(obj[8]) {
            int *ptr=OV_S32PTR(obj[8]);
            ptr[24]|=4;
            if(!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
                obj[6]=0;
                return 1;
            }
        }
        return 0;
    default:
        return 1;
    }
}
