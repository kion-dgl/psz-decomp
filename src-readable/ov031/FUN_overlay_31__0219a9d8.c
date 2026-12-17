// FUN_overlay_31__0219a9d8 - readable. matched: src/ov031/FUN_overlay_31__0219a9d8.c
/* Pack and transmit a Mother Core network action command packet. */
#define OV_SELF_0219A9D8
#include "psz_ov031.h"

void BossMother_CoreSendNetCmd(const BossMotherCoreActor *core, int cmd, int arg, int yaw)
{
    BossMotherCoreNetPkt pkt;

    pkt.length = 1;
    pkt.zero = 0;
    pkt.type = 0;
    pkt.reserved = 0;
    pkt.cmd = 0;
    pkt.arg = 0;
    pkt.yaw = 0;
    pkt.type = 4;
    pkt.reserved = 0;
    pkt.length = 4;
    pkt.opcode = 0;
    pkt.sender_id = core->actor_id;
    pkt.cmd = cmd;
    pkt.arg = arg;
    pkt.yaw = yaw;
    NetSession_SendPacket(&pkt);
}
