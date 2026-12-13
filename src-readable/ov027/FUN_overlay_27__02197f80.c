// FUN_overlay_27__02197f80 - readable. matched: src/ov027/FUN_overlay_27__02197f80.c
/* Dispatch an incoming network packet for the Armadillo actor via its handler table. */
#define OV_SELF_02197F80
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_ArmadilloDispatchPacket(EnemyMakaraPacketScope *actor, const signed char *packet)
{
    int kind = packet[8];
    EnemyMakaraPacketAction action;
    if (kind < 0 || kind >= 1)
        return;
    action = g_EnemyMakara_ArmadilloPacketTable[kind];
    if (!action)
        return;
    (actor->*action)(packet);
}

#ifdef __cplusplus
}
#endif
