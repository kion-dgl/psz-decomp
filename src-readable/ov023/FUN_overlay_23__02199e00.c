// FUN_overlay_23__02199e00 - readable. matched: src/ov023/FUN_overlay_23__02199e00.c
/* Broadcast a Mother target and stance packet over the network. */
#define OV_SELF_02199E00
#include "psz_ov023.h"

void EnemyTower_MotherSendTargetPkt(const int *actor_obj, int target_id, int stance_id)
{
    EnemyTowerMotherTargetMsg pkt_msg;

    EnemyTower_MotherInitPktHeader(&pkt_msg);
    EnemyTower_MotherFillPktMeta(&pkt_msg, 0, 20);
    pkt_msg.value = -1;
    pkt_msg.selector = -1;
    pkt_msg.zero[0] = 0;
    pkt_msg.zero[1] = 0;
    pkt_msg.zero[2] = 0;
    pkt_msg.sender = actor_obj[3];
    pkt_msg.value = target_id;
    pkt_msg.selector = stance_id;
    NetSession_SendPacket(&pkt_msg);
}
