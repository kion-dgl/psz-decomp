// FUN_overlay_12__0212f888 - readable. matched: src/ov012/FUN_overlay_12__0212f888.c
/* Transition to boss-preview state when the selected bestiary entry is a boss slot. */
#define OV_SELF_0212F888
#include "psz_ov012_c.h"

void CityFacC_EnemyViewer_TryOpenBossPreview(int *obj)
{
    int idx=(OV012C_S16PTR((OV_CPTR(obj)+80)))[obj[59]]-61;
    if(idx>=0 && idx<8 && g_CityFacC_BossPreviewAvailTable[idx]) {
        obj[67]=idx;
        CityFacC_FacTask_StartFadeOut(obj,1);
        obj[16]=2;
    }
}
