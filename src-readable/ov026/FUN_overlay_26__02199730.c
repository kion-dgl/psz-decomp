// FUN_overlay_26__02199730 - readable. matched: src/ov026/FUN_overlay_26__02199730.c
/* Scale a velocity vector by Hildegigas actor speed and apply position update. */
#define OV_SELF_02199730
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyRioh_HildegigasStepMove(EnemyRiohBaseActor *actor, const EnemyRiohVec3 *dir)
{
    EnemyRiohVec3 delta;
    EnemyRiohVec3 next_pos;
    int scale = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&delta, dir, &scale);
    const EnemyRiohVec3 *cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + delta.x, cur_pos->y + delta.y, cur_pos->z + delta.z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
