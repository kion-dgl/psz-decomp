// FUN_overlay_21__0219960c - readable. matched: src/ov021/FUN_overlay_21__0219960c.c
/* Dispatch an incoming multiplayer packet through Octo Diablo's three-entry member table. */
#define OV_SELF_0219960C
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_DispatchNetPacket(BossOctoNetScope *actor, const signed char *packet)
{
    int kind = packet[8];
    BossOctoNetAction action;
    if (kind < 0 || kind >= 3)
        return;
    action = g_BossOctoDiablo_NetPacketDispatchTable[kind];
    if (!action)
        return;
    (actor->*action)(packet);
}
#ifdef __cplusplus
}
#endif
