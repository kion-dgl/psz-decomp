// FUN_overlay_12__0212b4c0 - readable. matched: src/ov012/FUN_overlay_12__0212b4c0.c
/* Verify that a packet's target is the local player and sender is the partner. */
#define OV_SELF_0212B4C0
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_MatchesPartner(int *ctx, int player, int selection) {
    if(player!=-1 && selection!=-1 && player==G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx)) && selection==ctx[111])return 1;
    return 0;
}
