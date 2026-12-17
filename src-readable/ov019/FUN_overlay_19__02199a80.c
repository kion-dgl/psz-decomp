// FUN_overlay_19__02199a80 - readable. matched: src/ov019/FUN_overlay_19__02199a80.c
/* Destruct an orbiting prison orb and release a trapped local player if this orb captured them. */
#define OV_SELF_02199A80
#define OV019_CUSTOM_LOCAL_PLAYER
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void *BossDarkFalz_OrbitOrbDtor(unsigned int *orb)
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
    return orb;
}
}
#endif
