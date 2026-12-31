// FUN_overlay_19__02198a80 - readable. matched: src/ov019/FUN_overlay_19__02198a80.c
/* Update Dark Falz's active-orbs flag and notify the local player when orbs are cleared. */
#define OV_SELF_02198A80
#include "psz_ov019.h"

void BossDarkFalz_SetOrbsActive(unsigned int *actor_words, unsigned int active)
{
    void *local_player;

    actor_words[95] = active;
    if (!actor_words[95]) {
        local_player = g_BossDarkFalz_LocalPlayer;
        if (local_player)
            DF_VCALL_VOID(local_player, 46);
    }
}
