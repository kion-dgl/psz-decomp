// FUN_overlay_28__0219a1c8 - readable. matched: src/ov028/FUN_overlay_28__0219a1c8.c
/* Translate the Bolix actor along a direction scaled by its fixed-point speed. */
#define OV_SELF_0219A1C8
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_BolixMoveByDir(EnemyParuBolixActor *actor, const EnemyParuVec3Cpp *move_dir)
{
    EnemyParuVec3Cpp disp;
    EnemyParuVec3Cpp next_pos;
    int speed_dt = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&disp, move_dir, &speed_dt);
    const EnemyParuVec3Cpp *cur_pos = OV_PTR(const EnemyParuVec3Cpp *, &actor->pos);
    vec3_set(&next_pos, cur_pos->x + disp.x, cur_pos->y + disp.y, cur_pos->z + disp.z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
