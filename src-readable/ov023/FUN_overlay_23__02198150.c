// FUN_overlay_23__02198150 - readable. matched: src/ov023/FUN_overlay_23__02198150.c
/* Broadcast a Rappy target-assignment packet over the network session. */
#define OV_SELF_02198150
#include "psz_ov023.h"

void EnemyTower_RappySendTargetPkt(const int *actor_obj, int target_id)
{
    EnemyTowerRappyTargetMsg pkt_msg;

    if (ItemSlot_IsValid(target_id)) {
        pkt_msg.length = 1;
        pkt_msg.zero = 0;
        pkt_msg.type = 0;
        pkt_msg.reserved = 0;
        pkt_msg.type = 4;
        pkt_msg.reserved = 0;
        pkt_msg.length = 4;
        pkt_msg.opcode = 0;
        pkt_msg.value = -1;
        pkt_msg.sender = actor_obj[3];
        pkt_msg.value = target_id;
        NetSession_SendPacket(&pkt_msg);
    }
}
