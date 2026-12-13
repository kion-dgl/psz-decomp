// FUN_overlay_30__0219964c - readable. matched: src/ov030/FUN_overlay_30__0219964c.c
/* Broadcast a 16-byte network packet syncing Phobos's newly selected target ID. */
#define OV_SELF_0219964C
#include "psz_ov030.h"

void EnemyShrine_PhobosSendTargetPacket(const EnemyShrinePhobosActor *actor, int target_id)
{
    EnemyShrineNetTargetMsg packet;
    packet.length = 1;
    packet.zero = 0;
    packet.type = 0;
    packet.reserved = 0;
    packet.type = 4;
    packet.reserved = 0;
    packet.length = 4;
    packet.opcode = 0;
    packet.value = ENEMY_SHRINE_HANDLE_NONE;
    packet.sender = actor->actor_id;
    packet.value = target_id;
    NetSession_SendPacket(&packet);
}
