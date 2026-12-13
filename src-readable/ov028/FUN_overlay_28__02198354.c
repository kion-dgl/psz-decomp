// FUN_overlay_28__02198354 - readable. matched: src/ov028/FUN_overlay_28__02198354.c
/* Advance Pobomma world position by its active hop velocity vector. */
#define OV_SELF_02198354
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_PobommaStepHop(EnemyParuPobommaHopActorCpp *actor)
{
    EnemyParuVec3Cpp next_pos;
    const EnemyParuVec3Cpp &cur_pos = actor->get_pos();
    vec3_set(&next_pos, cur_pos.x + actor->hop_dx, cur_pos.y + actor->hop_dy, cur_pos.z + actor->hop_dz);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
