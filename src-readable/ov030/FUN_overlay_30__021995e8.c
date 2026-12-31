// FUN_overlay_30__021995e8 - readable. matched: src/ov030/FUN_overlay_30__021995e8.c
/* Pack Phobos AI target ID into the outgoing network sync buffer. */
#define OV_SELF_021995E8
#include "psz_ov030.h"

void EnemyShrine_PhobosPackNetTarget(EnemyShrinePhobosActor *actor, int *out_target)
{
    EnemyShrinePhobosAi *ai = OV_PTR(EnemyShrinePhobosAi *, actor->ai_ctrl);
    *out_target = ai->target_id;
}
