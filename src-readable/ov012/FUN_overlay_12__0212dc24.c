// FUN_overlay_12__0212dc24 - readable. matched: src/ov012/FUN_overlay_12__0212dc24.c
/* Manage BG/sprite loading and fade transitions for the unlock popup. */
#define OV_SELF_0212DC24
#include "psz_ov012_b.h"

void CityFacB_UnlockPopup_OnStateChange(int *self) {
    if(self[16]==0) {
        CityFacB_BgMgr_Create();
        CityFacB_TextMgr_ClearMain();
        CityFac_GfxBank_LoadGroup(4);
        CityFac_Task_StartFade(self,1);
        g_CityFacB_CatalogUiState=self[2];
        self[16]=1;
    } else if(self[16]==2) {
        CityFac_GfxBank_FlushAll();
        CityFac_Task_MarkDone(self);
    }
}
