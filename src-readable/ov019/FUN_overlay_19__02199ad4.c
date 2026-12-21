// FUN_overlay_19__02199ad4 - readable. matched: src/ov019/FUN_overlay_19__02199ad4.c
/* Deleting destructor for a Dark Falz orbiting prison orb. */
#define OV_SELF_02199AD4
#define OV019_CUSTOM_LOCAL_PLAYER
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void *BossDarkFalz_OrbitOrbDeletingDtor(unsigned int *orb)
{
    orb[0] = OV_U32(g_BossDarkFalz_OrbitOrbVtable);
    if (orb[23] == 1) {
        BossDarkFalzPlayerIf *player = g_BossDarkFalz_LocalPlayer;
        if (player) {
            int trapped = OV_BOOL_TEST(player->status_flags & 8);
            if (trapped == 1 && BattlePartyActor_IsDead(player) == 0)
                NetPlayer_SendIdleSync(player);
            player->onOrbRelease();
        }
    }
    psz_delete(orb);
    return orb;
}
}
#endif
