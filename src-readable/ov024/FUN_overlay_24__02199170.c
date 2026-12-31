// FUN_overlay_24__02199170 - readable. matched: src/ov024/FUN_overlay_24__02199170.c
/* Dispatch an incoming Lion network packet via its member-function action table. */
#define OV_SELF_02199170
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_LionActor_DispatchPacket(EnemyGurhaciaLionDispatch *actor, const signed char *packet)
{
    int opcode = packet[8];
    EnemyGurhaciaLionPacketAction handler;
    if (opcode < 0 || opcode >= 1)
        return;
    handler = g_EnemyGurhacia_LionPacketTable[opcode];
    if (!handler)
        return;
    (actor->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
