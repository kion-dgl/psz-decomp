// FUN_overlay_19__02198c94 - readable. matched: src/ov019/FUN_overlay_19__02198c94.c
/* Resolve a party slot index to a player actor pointer if that player is currently ready for warp. */
#define OV_SELF_02198C94
#include "psz_ov019.h"

void *BossDarkFalz_ResolveWarpablePlayer(void *sub_obj, int party_slot)
{
    void *player;

    if (party_slot == -1)
        return 0;
    {
        int local_id = G10_LocalPlayerGetId();
        if (local_id == party_slot)
            player = g_BossDarkFalz_LocalPlayer;
        else
            player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossDarkFalz_FieldActorMgr, party_slot));
    }
    if (!player)
        return 0;
    if (!G8Actor_IsReadyForWarp(player))
        player = 0;
    return player;
}
