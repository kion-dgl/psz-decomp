// FUN_overlay_30__02199640 - readable. matched: src/ov030/FUN_overlay_30__02199640.c
/* Handle Phobos target-sync packet by forwarding payload target ID to the AI controller. */
#define OV_SELF_02199640
#include "psz_ov030.h"

int EnemyShrine_PhobosHandleNetTarget(EnemyShrinePhobosActor *actor, const unsigned char *packet)
{
    return EnemyShrine_PhobosAiApplySyncTarget(actor->ai_ctrl, OV_S32_AT(packet, 12));
}
