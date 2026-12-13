// FUN_overlay_12__021299ac - readable. matched: src/ov012/FUN_overlay_12__021299ac.c
/* Destroy the trade lobby window and release its heap allocation. */
#define OV_SELF_021299AC
#include "psz_ov012_b.h"

void *CityFacB_TradeLobby_Delete(void *ctx) {
    if (g_CityFacB_TradeLobbyPtr == ctx) g_CityFacB_TradeLobbyPtr = 0;
    CityFac_Task_Dtor(ctx);
    psz_free_secondary(ctx);
    return ctx;
}
