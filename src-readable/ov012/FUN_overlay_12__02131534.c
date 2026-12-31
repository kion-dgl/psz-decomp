// FUN_overlay_12__02131534 - readable. matched: src/ov012/FUN_overlay_12__02131534.c
/* Start or poll the save operation after claiming a title reward, then fade out. */
#define OV_SELF_02131534
#include "psz_ov012_c.h"

void CityFacC_TitleReward_WaitSaveDone(int *obj)
{
    if(!obj[125])obj[125]=SaveMgr_StartSlotRead(EquipBag_GetInstance());
    else if(!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
        obj[16]=3;
        CityFacC_FacTask_StartFadeOut(obj,1);
    }
}
