// FUN_overlay_30__021995f0 - readable. matched: src/ov030/FUN_overlay_30__021995f0.c
/* Apply an incoming network sync target ID to the Phobos AI controller. */
#define OV_SELF_021995F0
#include "psz_ov030.h"

void EnemyShrine_PhobosUnpackNetTarget(EnemyShrinePhobosActor *actor, int *packet_data)
{
    OV030_CALL_APPLY_SYNC_TARGET(actor->ai_ctrl, packet_data[0]);
}
