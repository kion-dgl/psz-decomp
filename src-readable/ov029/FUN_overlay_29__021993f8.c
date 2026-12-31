// FUN_overlay_29__021993f8 - readable. matched: src/ov029/FUN_overlay_29__021993f8.c
/* Advance Korse world position along a direction vector scaled by actor speed. */
#define OV_SELF_021993F8
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyArca_KorseMoveByDir(EnemyArcaKorseActor *actor, const EnemyArcaVec3 *move_dir)
{
    EnemyArcaVec3 delta_pos;
    EnemyArcaVec3 next_pos;
    int speed_scale = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&delta_pos, move_dir, &speed_scale);
    const EnemyArcaVec3 *cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + delta_pos.x, cur_pos->y + delta_pos.y, cur_pos->z + delta_pos.z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
