// FUN_overlay_12__0212a850 - readable. matched: src/ov012/FUN_overlay_12__0212a850.c
/* Poll save-slot completion and invoke the post-save continuation handler. */
#define OV_SELF_0212A850
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_StatePollSave(int *self) {
    if(!self[123])
        self[123]=SaveMgr_StartSlotRead(EquipBag_GetInstance());
    else if(!Gp3_SaveMgrIsBusy(EquipBag_GetInstance()))
        CityFacB_TradeMgr_InvokePostSave(self);
}
