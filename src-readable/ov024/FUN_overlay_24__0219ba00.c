// FUN_overlay_24__0219ba00 - readable. matched: src/ov024/FUN_overlay_24__0219ba00.c
/* Find and store the nearest valid target ID for the Hyena AI. */
#define OV_SELF_0219BA00
#include "psz_ov024.h"

void EnemyGurhacia_HyenaAi_AcquireTarget(EnemyGurhaciaHyenaAi *ai_ctrl)
{
    EnemyGurhaciaVec3 cur_pos = OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor)->pos;
    ai_ctrl->target_id = EnemyAI_FindNearestTarget(ai_ctrl->actor, &cur_pos);
}
