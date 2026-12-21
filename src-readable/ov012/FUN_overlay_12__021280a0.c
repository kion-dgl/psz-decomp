// FUN_overlay_12__021280a0 - readable. matched: src/ov012/FUN_overlay_12__021280a0.c
/* Render a pair of numeric counters on the facility HUD. */
#define OV_SELF_021280A0
#include "psz_ov012_b.h"

void CityFacB_Hud_DrawDualCounters(void *unused, int first, int second) {
    int gfx_handle = CityFac_GfxBank_GetHandle(1);
    Point a, b;
    int ax = g_CityFacB_HudCounterCoords[1].x;
    int ay = g_CityFacB_HudCounterCoords[1].y;
    a.x = ax;
    a.y = ay;
    b.x = g_CityFacB_HudCounterCoords[0].x;
    b.y = g_CityFacB_HudCounterCoords[0].y;
    void *target = G8TextHud_GetInstance();
    HudNumber_DrawCounter(target, &a, 2, 8, first, gfx_handle, -1, 8, 0);
    HudNumber_DrawCounter(target, &b, 2, 8, second, gfx_handle, -1, 8, 0);
}
