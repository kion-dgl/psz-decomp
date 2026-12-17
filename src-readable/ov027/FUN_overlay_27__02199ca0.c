// FUN_overlay_27__02199ca0 - readable. matched: src/ov027/FUN_overlay_27__02199ca0.c
/* Dispatch an incoming network packet for the Mole actor via its handler table. */
#define OV_SELF_02199CA0
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_MoleDispatchPacket(EnemyMakaraPacketScope *actor, const signed char *packet)
{
    int kind = packet[8];
    EnemyMakaraPacketAction action;
    if (kind < 0 || kind >= 1)
        return;
    action = g_EnemyMakara_MolePacketTable[kind];
    if (!action)
        return;
    (actor->*action)(packet);
}

#ifdef __cplusplus
}
#endif
