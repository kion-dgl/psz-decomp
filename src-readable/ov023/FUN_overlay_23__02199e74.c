// FUN_overlay_23__02199e74 - readable. matched: src/ov023/FUN_overlay_23__02199e74.c
/* Broadcast a Mother movement/action command packet over the network. */
#define OV_SELF_02199E74
#include "psz_ov023.h"

void EnemyTower_MotherSendMovePkt(const int *actor_obj, const EnemyTowerMovePayload *cmd_payload)
{
    EnemyTowerMotherMoveMsg pkt_msg;

    EnemyTower_MotherInitPktHeader(&pkt_msg);
    EnemyTower_MotherFillPktMeta(&pkt_msg, 1, 36);
    pkt_msg.words[0] = 0;
    pkt_msg.words[1] = 0;
    pkt_msg.words[2] = 0;
    pkt_msg.words[3] = 0;
    pkt_msg.words[4] = 0;
    pkt_msg.bytes[0] = 0;
    pkt_msg.bytes[1] = 0;
    pkt_msg.bytes[2] = 0;
    pkt_msg.bytes[3] = 0;
    pkt_msg.sender = actor_obj[3];
    pkt_msg.words[0] = cmd_payload->words[0];
    pkt_msg.words[1] = cmd_payload->words[1];
    pkt_msg.words[2] = cmd_payload->words[2];
    pkt_msg.words[3] = cmd_payload->words[3];
    pkt_msg.words[4] = cmd_payload->words[4];
    pkt_msg.bytes[0] = cmd_payload->bytes[0];
    pkt_msg.bytes[1] = cmd_payload->bytes[1];
    pkt_msg.bytes[2] = cmd_payload->bytes[2];
    pkt_msg.bytes[3] = cmd_payload->bytes[3];
    NetSession_SendPacket(&pkt_msg);
}
