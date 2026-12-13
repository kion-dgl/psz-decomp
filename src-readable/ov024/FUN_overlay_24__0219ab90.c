// FUN_overlay_24__0219ab90 - readable. matched: src/ov024/FUN_overlay_24__0219ab90.c
/* Advance the Vulture actor position along a frame-speed-scaled direction vector. */
#define OV_SELF_0219AB90
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_VultureActor_MoveScaled(EnemyGurhaciaActorCommon *actor,
                                           const EnemyGurhaciaVec3 *dir)
{
    EnemyGurhaciaVec3 delta;
    EnemyGurhaciaVec3 next_pos;
    int speed = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&delta, dir, &speed);
    const EnemyGurhaciaVec3 *cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + delta.x, cur_pos->y + delta.y, cur_pos->z + delta.z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
