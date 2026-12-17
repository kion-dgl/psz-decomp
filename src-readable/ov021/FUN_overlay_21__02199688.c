// FUN_overlay_21__02199688 - readable. matched: src/ov021/FUN_overlay_21__02199688.c
/* Pack and transmit an Octo Diablo multiplayer command packet with opcode 0. */
#define OV_SELF_02199688
#include "psz_ov021.h"

void BossOctoDiablo_SendCommandPacketA(const int *actor, const BossOctoNetPayload *payload)
{
    BossOctoNetCmdMessage msg;
    BossOctoDiablo_InitPacketHeader(&msg);
    Mem_FillZeroBytes(&msg.value, 0, 8);
    msg.value.words[0] = -1;
    BossOctoDiablo_PackSyncHeader(&msg, 0, 20);
    Mem_FillZeroBytes(&msg.value, 0, 8);
    msg.value.words[0] = -1;
    msg.sender = actor[3];
    msg.value.bytes[0] = payload->bytes[0];
    msg.value.bytes[1] = payload->bytes[1];
    msg.value.bytes[2] = payload->bytes[2];
    msg.value.bytes[3] = payload->bytes[3];
    msg.value.words[0] = payload->words[0];
    NetSession_SendPacket(&msg);
}
