// FUN_overlay_12__0212bc08 - readable. matched: src/ov012/FUN_overlay_12__0212bc08.c
/* Reload the trade background layer and mark text dirty for redraw. */
#define OV_SELF_0212BC08
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_RefreshBg(unsigned int *ctx) {
    if(ctx[16]==2) {
        CityFacB_BgMgr_LoadMainBg3(OV012B_SYM_VPTR(g_CityFacB_TradeBgAsset));
        CityFac_Task_StartFade(ctx,1);
        ctx[27]=1;
    }
}
