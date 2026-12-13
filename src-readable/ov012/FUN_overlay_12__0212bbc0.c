// FUN_overlay_12__0212bbc0 - readable. matched: src/ov012/FUN_overlay_12__0212bbc0.c
/* Load trade BG/sprite banks and start fade-in when entering the trade scene. */
#define OV_SELF_0212BBC0
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_OnEnterScene(int *self) {
    if(self[16]==0) {
        CityFacB_BgMgr_Create();
        CityFac_GfxBank_LoadGroup(0);
        CityFac_GfxBank_LoadGroup(1);
        CityFac_GfxBank_LoadGroup(2);
        CityFac_GfxBank_LoadGroup(3);
        CityFacB_BgMgr_LoadMainBg3(OV012B_SYM_VPTR(g_CityFacB_TradeBgAsset));
        CityFac_Task_StartFade(self,1);
        self[16]=1;
    } else if(self[16]==4)CityFac_Task_MarkDone(self);
}
