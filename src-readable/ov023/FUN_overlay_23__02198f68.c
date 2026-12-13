// FUN_overlay_23__02198f68 - readable. matched: src/ov023/FUN_overlay_23__02198f68.c
/* Dispatch an incoming Booma network packet via member-function table. */
#define OV_SELF_02198F68
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_BoomaDispatchPacket(EnemyTowerPacketScope *actor_scope, const signed char *pkt_data)
{
    int opcode = pkt_data[8];
    EnemyTowerPacketAction handler;
    if (opcode < 0 || opcode >= 1)
        return;
    handler = g_EnemyTower_BoomaPacketTable[opcode];
    if (!handler)
        return;
    (actor_scope->*handler)(pkt_data);
}

#ifdef __cplusplus
}
#endif
