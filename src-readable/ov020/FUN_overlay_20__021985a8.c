// FUN_overlay_20__021985a8 - readable. matched: src/ov020/FUN_overlay_20__021985a8.c
/* Serialize and send a 60-byte BossReyburn AI action command packet over the network. */
#define OV_SELF_021985A8
#include "psz_ov020.h"

void BossReyburn_SendActionPacket(int *actor_words, BossReyburnPayload *input_cmd)
{
    BossReyburnActionPacket packet;
    BossReyburn_PacketInitBase(&packet);
    BossReyburn_PacketSetHeader(&packet, 0, 60);
    Mem_FillZeroBytes(&packet.payload, 0, 48);
    OV020_VOL_PAYLOAD(&packet.payload)->target_id = -1;
    OV020_VOL_PAYLOAD(&packet.payload)->action = -1;
    packet.header[1] = actor_words[3];
    packet.payload.flags = input_cmd->flags;
    packet.payload.action = input_cmd->action;
    packet.payload.sub_a = input_cmd->sub_a;
    packet.payload.sub_b = input_cmd->sub_b;
    packet.payload.target_id = input_cmd->target_id;
    packet.payload.param_h0 = input_cmd->param_h0;
    packet.payload.param_h1 = input_cmd->param_h1;
    OV020_COPY4_AT(packet.payload.bytes4, 0) = OV020_CONST_COPY4_AT(input_cmd->bytes4, 0);
    OV020_COPY8_AT(packet.payload.bytes8, 0) = OV020_CONST_COPY8_AT(input_cmd->bytes8, 0);
    packet.payload.param_h2 = input_cmd->param_h2;
    packet.payload.param_h3 = input_cmd->param_h3;
    OV020_COPY4_AT(packet.payload.more4, 0) = OV020_CONST_COPY4_AT(input_cmd->more4, 0);
    packet.payload.param_h4 = input_cmd->param_h4;
    packet.payload.param_h5 = input_cmd->param_h5;
    packet.payload.vector = input_cmd->vector;
    NetSession_SendPacket(&packet);
}
