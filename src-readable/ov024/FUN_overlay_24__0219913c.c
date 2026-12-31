// FUN_overlay_24__0219913c - readable. matched: src/ov024/FUN_overlay_24__0219913c.c
/* Serialize the Lion AI's current target ID into a sync buffer. */
#define OV_SELF_0219913C
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_WriteSyncTarget(EnemyGurhaciaLionActor *actor, int *out_target)
{
    EnemyGurhaciaLionAi *ai_ctrl = OV_PTR(EnemyGurhaciaLionAi *, actor->ai_ctrl);
    *out_target = ai_ctrl->target_id;
}
