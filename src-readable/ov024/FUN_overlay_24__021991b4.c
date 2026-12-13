// FUN_overlay_24__021991b4 - readable. matched: src/ov024/FUN_overlay_24__021991b4.c
/* Handle a Lion target-sync packet by forwarding its target ID to the Lion AI. */
#define OV_SELF_021991B4
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_OnTargetPacket(EnemyGurhaciaLionActor *actor, const int *packet)
{
    OV024_CALL_LION_SET_SYNCED_TARGET(actor->ai_ctrl, packet[3]);
}
