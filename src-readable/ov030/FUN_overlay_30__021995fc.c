// FUN_overlay_30__021995fc - readable. matched: src/ov030/FUN_overlay_30__021995fc.c
/* Dispatch an incoming Phobos network packet via its member-function table. */
#define OV_SELF_021995FC
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyShrine_PhobosDispatchNetPacket(EnemyShrinePhobosNetActor *actor, const signed char *packet)
{
    int opcode = packet[8];
    EnemyShrinePhobosNetAction handler;
    if (opcode < 0 || opcode >= 1)
        return;
    handler = g_EnemyShrine_PhobosNetActionTable[opcode];
    if (!handler)
        return;
    (actor->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
