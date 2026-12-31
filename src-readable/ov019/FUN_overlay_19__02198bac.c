// FUN_overlay_19__02198bac - readable. matched: src/ov019/FUN_overlay_19__02198bac.c
/* Pack and transmit a Dark Falz sub-event packet (kind 1) over the network session. */
#define OV_SELF_02198BAC
#include "psz_ov019.h"

void BossDarkFalz_SendSubEventPacket(const int *actor_words, const BossDarkFalzActionCmd *cmd)
{
    BossDarkFalzSubEventMsg net_msg;

    BossDarkFalz_NetMsgInitHeader(&net_msg);
    BossDarkFalz_ResetSubEventCmd(&net_msg.payload);
    BossDarkFalz_NetMsgSetKindAndSize(&net_msg, 1, 24);
    BossDarkFalz_ResetSubEventCmd(&net_msg.payload);
    net_msg.sender_id = actor_words[3];
    net_msg.payload.kind = cmd->kind;
    net_msg.payload.immediate = cmd->immediate;
    net_msg.payload.variant = cmd->variant;
    net_msg.payload.reserved = cmd->reserved;
    net_msg.payload.primary_target = cmd->primary_target;
    net_msg.payload.alternate_target = cmd->alternate_target;
    NetSession_SendPacket(&net_msg);
}
