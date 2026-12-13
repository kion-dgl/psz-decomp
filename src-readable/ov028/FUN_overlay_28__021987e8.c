// FUN_overlay_28__021987e8 - readable. matched: src/ov028/FUN_overlay_28__021987e8.c
/* Dispatch an incoming network packet for the Pobomma actor via its handler table. */
#define OV_SELF_021987E8
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_PobommaDispatchPacket(EnemyParuPacketScope *actor, const signed char *packet)
{
    int opcode = packet[8];
    EnemyParuPacketAction handler;
    if (opcode < 0 || opcode >= 1)
        return;
    handler = g_EnemyParu_PobommaPacketTable[opcode];
    if (!handler)
        return;
    (actor->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
