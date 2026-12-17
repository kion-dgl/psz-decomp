// FUN_overlay_19__02198b10 - readable. matched: src/ov019/FUN_overlay_19__02198b10.c
/* Pack and broadcast a Dark Falz AI action command packet and apply it locally if online host. */
#define OV_SELF_02198B10
#include "psz_ov019.h"

void BossDarkFalz_BroadcastActionCmd(const int *actor_words, const BossDarkFalzVolatileCmd *cmd)
{
    BossDarkFalzNetMsg net_msg;

    BossDarkFalz_NetMsgInitHeader(&net_msg);
    Mem_FillZeroBytes(&net_msg.payload, 0, 12);
    net_msg.payload.words[0] = -1;
    net_msg.payload.words[1] = -1;
    BossDarkFalz_NetMsgSetKindAndSize(&net_msg, 0, 24);
    Mem_FillZeroBytes(&net_msg.payload, 0, 12);
    net_msg.payload.words[0] = -1;
    net_msg.payload.words[1] = -1;
    net_msg.sender_id = actor_words[3];
    net_msg.payload.bytes[0] = cmd->bytes[0];
    net_msg.payload.bytes[1] = cmd->bytes[1];
    net_msg.payload.bytes[2] = cmd->bytes[2];
    net_msg.payload.bytes[3] = cmd->bytes[3];
    net_msg.payload.words[0] = cmd->words[0];
    net_msg.payload.words[1] = cmd->words[1];
    NetSession_SendPacket(&net_msg);
    BossDarkFalz_ApplyLocalActionPacket(OV_VPTR(actor_words), &net_msg);
}
