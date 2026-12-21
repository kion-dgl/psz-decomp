// FUN_overlay_24__021991c0 - readable. matched: src/ov024/FUN_overlay_24__021991c0.c
/* Build and transmit a Lion target-selection sync packet over the network session. */
#define OV_SELF_021991C0
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_SendTargetSync(const EnemyGurhaciaLionActor *actor, int target_id)
{
    EnemyGurhaciaTargetSyncMsg msg;
    msg.length = 1;
    msg.zero = 0;
    msg.type = 0;
    msg.reserved = 0;
    msg.type = 4;
    msg.reserved = 0;
    msg.length = 4;
    msg.opcode = 0;
    msg.value = ENEMY_GURHACIA_HANDLE_NONE;
    msg.sender = actor->actor_id;
    msg.value = target_id;
    NetSession_SendPacket(&msg);
}
