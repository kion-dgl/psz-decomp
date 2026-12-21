// FUN_overlay_12__0212998c - readable. matched: src/ov012/FUN_overlay_12__0212998c.c
/* Unregister the trade lobby singleton and destroy its base city task. */
#define OV_SELF_0212998C
#include "psz_ov012_b.h"

void *CityFacB_TradeLobby_Dtor(void *ctx) {
    if (g_CityFacB_TradeLobbyPtr == ctx) g_CityFacB_TradeLobbyPtr = 0;
    CityFac_Task_Dtor(ctx);
    return ctx;
}
