// FUN_overlay_12__02128c9c - readable. matched: src/ov012/FUN_overlay_12__02128c9c.c
/* Poll save completion while exiting the Storage item panel. */
#define OV_SELF_02128C9C
#include "psz_ov012_b.h"

int CityFacB_StorageItemPanel_StepExitSave(int *obj) {
    switch(obj[4]) {
    case 3:
        {
            int is_valid;
            if(obj[1]==0)is_valid=SaveMgr_StartSlotWrite(EquipBag_GetInstance());
            else is_valid=SaveMgr_StartSlotRead(EquipBag_GetInstance());
            if(is_valid) {
                CityFacB_StorageItemPanel_OpenSavePrompt(obj,3);
                obj[4]=4;
            } else
            return 1;
            return 0;
        }
    case 4:
        if(obj[7]) {
            int *ptr=OV_S32PTR(obj[7]);
            ptr[24]|=4;
            if(!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
                obj[12]=0;
                return 1;
            }
        }
        return 0;
    default:
        return 1;
    }
}
