// FUN_overlay_19__021987c4 - readable. matched: src/ov019/FUN_overlay_19__021987c4.c
/* Rotate Dark Falz smoothly toward a target direction using its current turn acceleration. */
#define OV_SELF_021987C4
#include "psz_ov019.h"

void BossDarkFalz_TurnTowardDir(int *actor_words, void *target_dir)
{
    BossDarkFalzVec3 next_dir, cur_forward;
    unsigned int turn_scaled;

    next_dir.x = 0;
    next_dir.y = 0;
    next_dir.z = 0;
    G8EnemyActor_GetForward(actor_words, &cur_forward);
    turn_scaled = OV_U32(actor_words[102]) * 192u;
    StageActor_ClampTurnDirV5(actor_words, &next_dir, &cur_forward, target_dir,
                              OV_U16(OV_S32(turn_scaled) / DF_FX_ONE));
    StageActor_SetYawFromVec(actor_words, &next_dir);
    actor_words[103] = 1;
}
