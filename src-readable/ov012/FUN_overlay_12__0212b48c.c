// FUN_overlay_12__0212b48c - readable. matched: src/ov012/FUN_overlay_12__0212b48c.c
/* Check whether the active trade partner slot is still online in the session. */
#define OV_SELF_0212B48C
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_IsPartnerConnected(int *ctx) {
    if(ctx[111]!=-1 && !ctx[117] && G9PartySlot_GetState(ctx[111]))return NetSession_IsPartySlotActive(ctx[111]);
    return 0;
}
