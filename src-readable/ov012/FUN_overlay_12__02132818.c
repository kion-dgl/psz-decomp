// FUN_overlay_12__02132818 - readable. matched: src/ov012/FUN_overlay_12__02132818.c
/* Destroy the shop list immediately or start a fade-out depending on its close mode. */
#define OV_SELF_02132818
#include "psz_ov012_c.h"

void CityFacC_ShopList_CloseOrFade(int *self)
{
    if(self[32])CityFacC_FacTask_InvokeDestroy(self);
    else {
        self[23]=2;
        CityFacC_FacTask_StartFadeOut(self,1);
    }
}
