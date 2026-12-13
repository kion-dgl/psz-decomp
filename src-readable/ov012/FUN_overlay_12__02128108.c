// FUN_overlay_12__02128108 - readable. matched: src/ov012/FUN_overlay_12__02128108.c
/* Render a single numeric counter on the facility HUD. */
#define OV_SELF_02128108
#include "psz_ov012_b.h"

void CityFacB_Hud_DrawSingleCounter(void *unused, unsigned int value) {
    int handle=CityFac_GfxBank_GetHandle(1);
    unsigned int pair[2];
    pair[0]=g_CityFacB_HudCounterCoords.field_10;
    pair[1]=g_CityFacB_HudCounterCoords.field_14;
    HudNumber_DrawCounter(G8TextHud_GetInstance(),pair,2,8,value,handle,-1,8,0);
}
