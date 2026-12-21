// FUN_overlay_25__02199fe0 - readable. matched: src/ov025/FUN_overlay_25__02199fe0.c
/* Dispatch an incoming packet to the Frog actor member-function table by packet kind byte. */
#define OV_SELF_02199FE0
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_FrogDispatchPacket(EnemyOzettePacketScope *actor, const signed char *packet)
{
    int pkt_kind = packet[8];
    EnemyOzettePacketAction handler;
    if (pkt_kind < 0 || pkt_kind >= 1)
        return;
    handler = g_EnemyOzette_FrogPacketTable[pkt_kind];
    if (!handler)
        return;
    (actor->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
