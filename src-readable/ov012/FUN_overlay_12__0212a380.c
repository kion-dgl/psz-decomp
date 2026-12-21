// FUN_overlay_12__0212a380 - readable. matched: src/ov012/FUN_overlay_12__0212a380.c
/* Look up a multiplayer party slot's state/name entry if connected. */
#define OV_SELF_0212A380
#include "psz_ov012_b.h"

void *CityFacB_TradeNet_GetPartyMemberName(int index) {
    if(ItemSlot_IsValid(index)&&G8NetMode_IsMultiplayer(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx))) {
        void *ptr=G9PartySlot_GetState(index);
        if(ptr)return ptr;
    }
    return 0;
}
