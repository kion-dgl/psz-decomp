// FUN_overlay_20__0219868c - readable. matched: src/ov020/FUN_overlay_20__0219868c.c
/* Send a 16-byte network packet synchronizing Reyburn's selected target player ID. */
#define OV_SELF_0219868C
#include "psz_ov020.h"

void BossReyburn_SendTargetPacket(const int *actor_words, int target_id)
{
    BossReyburnTargetMsg msg;
    BossReyburn_PacketInitBase(&msg);
    BossReyburn_PacketSetHeader(&msg, 1, 16);
    msg.target_id = -1;
    msg.sender = actor_words[3];
    msg.target_id = target_id;
    NetSession_SendPacket(&msg);
}
