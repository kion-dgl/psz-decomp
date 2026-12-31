// FUN_overlay_23__02198100 - readable. matched: src/ov023/FUN_overlay_23__02198100.c
/* Dispatch an incoming Rappy network packet by opcode via member table. */
#define OV_SELF_02198100
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyDispatchPacket(EnemyTowerPacketScope *actor_scope, const signed char *pkt_data)
{
    int opcode = pkt_data[8];
    EnemyTowerPacketAction handler;
    if (opcode < 0 || opcode >= 1)
        return;
    handler = g_EnemyTower_RappyPacketTable[opcode];
    if (!handler)
        return;
    (actor_scope->*handler)(pkt_data);
}

#ifdef __cplusplus
}
#endif
