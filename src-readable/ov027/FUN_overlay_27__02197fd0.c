// FUN_overlay_27__02197fd0 - readable. matched: src/ov027/FUN_overlay_27__02197fd0.c
/* Build and send a target-sync network packet for the Armadillo actor. */
#define OV_SELF_02197FD0
#include "psz_ov027.h"

void EnemyMakara_ArmadilloSendTargetPacket(const EnemyMakaraActorBase *actor, int target_id)
{
    EnemyMakaraTargetPacket message;
    message.length = 1;
    message.zero = 0;
    message.type = 0;
    message.reserved = 0;
    message.type = 4;
    message.reserved = 0;
    message.length = 4;
    message.opcode = 0;
    message.value = ENEMY_MAKARA_HANDLE_NONE;
    message.sender = actor->actor_id;
    message.value = target_id;
    NetSession_SendPacket(&message);
}
