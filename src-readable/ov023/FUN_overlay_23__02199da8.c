// FUN_overlay_23__02199da8 - readable. matched: src/ov023/FUN_overlay_23__02199da8.c
/* Dispatch an incoming Mother network packet via member-function table. */
#define OV_SELF_02199DA8
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherDispatchPacket(EnemyTowerPacketScope *actor_scope, const signed char *pkt_data)
{
    int opcode = pkt_data[8];
    EnemyTowerPacketAction handler;
    if (opcode < 0 || opcode >= 2)
        return;
    handler = g_EnemyTower_MotherPacketTable[opcode];
    if (!handler)
        return;
    (actor_scope->*handler)(pkt_data);
}

#ifdef __cplusplus
}
#endif
