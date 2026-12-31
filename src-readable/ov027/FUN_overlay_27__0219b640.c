// FUN_overlay_27__0219b640 - readable. matched: src/ov027/FUN_overlay_27__0219b640.c
/* Steer the Tiger actor yaw smoothly toward a speed-scaled direction vector. */
#define OV_SELF_0219B640
#include "psz_ov027.h"

void EnemyMakara_TigerSteerByDir(void *actor, const EnemyMakaraVec3 *dir)
{
    int frame_dt = G8EnemyActor_GetSpeed(actor);
    EnemyMakaraVec3 scaled;
    CurveVec3_ScaleFx32(&scaled, dir, &frame_dt);
    StageActor_SteerTowardDirV5(actor, &scaled);
}
