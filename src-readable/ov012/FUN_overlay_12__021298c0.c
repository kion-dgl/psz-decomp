// FUN_overlay_12__021298c0 - readable. matched: src/ov012/FUN_overlay_12__021298c0.c
/* Clear a remote party slot's availability flag in the trade lobby. */
#define OV_SELF_021298C0
#include "psz_ov012_b.h"

void CityFacB_TradeLobby_MarkPartnerGone(int index) {
    if (g_CityFacB_TradeLobbyPtr && index != G8NetMode_GetLocalSlot(g_Arm9_NetSessionCtx) && index >= 0 && index < 4)         g_CityFacB_TradeLobbyPtr->status[index] = 0;
}
