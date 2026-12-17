// FUN_overlay_27__0219aac4 - readable. matched: src/ov027/FUN_overlay_27__0219aac4.c
/* Advance the Bat actor position along a scaled direction vector. */
#define OV_SELF_0219AAC4
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_BatMoveByDir(EnemyMakaraBatActor *actor, const EnemyMakaraVec3 *dir)
{
    EnemyMakaraVec3 delta;
    EnemyMakaraVec3 next_pos;
    int frame_dt = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&delta, dir, &frame_dt);
    const EnemyMakaraVec3 *cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + delta.x, cur_pos->y + delta.y, cur_pos->z + delta.z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
