// FUN_overlay_28__02199544 - readable. matched: src/ov028/FUN_overlay_28__02199544.c
/* Dispatch an incoming network packet for the Frunaked actor via its handler table. */
#define OV_SELF_02199544
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_FrunakedDispatchPacket(EnemyParuPacketScope *actor, const signed char *packet)
{
    int opcode = packet[8];
    EnemyParuPacketAction handler;
    if (opcode < 0 || opcode >= 1)
        return;
    handler = g_EnemyParu_FrunakedPacketTable[opcode];
    if (!handler)
        return;
    (actor->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
