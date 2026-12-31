// FUN_overlay_12__02130e04 - readable. matched: src/ov012/FUN_overlay_12__02130e04.c
/* Load initial play-record UI assets and transition into the active browse state. */
#define OV_SELF_02130E04
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_StepState(int *ctx)
{
    if(ctx[16]==0) {
        CityFacC_TextCanvas_Clear();
        CityFacC_SpriteMgr_LoadSlot(0);
        CityFacC_SpriteMgr_LoadSlot(1);
        CityFacC_SpriteMgr_LoadSlot(4);
        CityFacC_BgPanel_LoadSync(OV_VPTR(((unsigned int)g_CityFacC_BgPanelCommonRes)));
        CityFacC_FacTask_StartFadeIn(ctx,1);
        g_CityFacC_FocusedTaskId=ctx[2];
        ctx[16]=1;
    } else if(ctx[16]==2) {
        CityFacC_SpriteMgr_UnloadAll();
        g_CityFacC_FocusedTaskId=-1;
        CityFacC_FacTask_InvokeDestroy(ctx);
    }
}
