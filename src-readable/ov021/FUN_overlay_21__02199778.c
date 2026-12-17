// FUN_overlay_21__02199778 - readable. matched: src/ov021/FUN_overlay_21__02199778.c
/* Pack and transmit a 16-byte state value sync packet with opcode 2. */
#define OV_SELF_02199778
#include "psz_ov021.h"

void BossOctoDiablo_SendStateValuePacket(const int *actor, int state_value)
{
    BossOctoNetValMessage msg;
    BossOctoDiablo_InitPacketHeader(&msg);
    BossOctoDiablo_PackSyncHeader(&msg, 2, 16);
    msg.value = -1;
    msg.sender = actor[3];
    msg.value = state_value;
    NetSession_SendPacket(&msg);
}
