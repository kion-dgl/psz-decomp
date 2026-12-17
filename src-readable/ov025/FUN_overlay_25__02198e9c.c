// FUN_overlay_25__02198e9c - readable. matched: src/ov025/FUN_overlay_25__02198e9c.c
/* Dispatch an incoming packet to the Seal actor member-function table by packet kind byte. */
#define OV_SELF_02198E9C
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_SealDispatchPacket(EnemyOzettePacketScope *actor, const signed char *packet)
{
    int pkt_kind = packet[8];
    EnemyOzettePacketAction handler;
    if (pkt_kind < 0 || pkt_kind >= 1)
        return;
    handler = g_EnemyOzette_SealPacketTable[pkt_kind];
    if (!handler)
        return;
    (actor->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
