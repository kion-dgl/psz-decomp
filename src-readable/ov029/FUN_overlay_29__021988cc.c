// FUN_overlay_29__021988cc - readable. matched: src/ov029/FUN_overlay_29__021988cc.c
/* Integrate Finjer hoverboard glide velocity, play glide SFX, damp velocity, and sync FX. */
#define OV_SELF_021988CC
#include "psz_ov029.h"

void EnemyArca_FinjerUpdateGlide(EnemyArcaFinjerActor *actor)
{
    int vel_y = actor->glide_vel.y;
    int vel_x = actor->glide_vel.x;
    int vel_z = actor->glide_vel.z;
    long long zz = OV_S64(vel_z) * vel_z;
    long long xx = OV_S64(vel_x) * vel_x;
    long long yy = OV_S64(vel_y) * vel_y;
    int rx = OV_S32(OV_U64(xx + 2048) >> 12);
    int ry = OV_S32(OV_U64(yy + 2048) >> 12);
    int rz = OV_S32(OV_U64(zz + 2048) >> 12);
    int speed_sq = rz + (rx + ry);
    int speed_delta;
    EnemyArcaVec3 step_vel, next_pos;
    EnemyArcaVec3 *cur_pos;

    speed_sq = OV029_VOLATILE_S32_VAL(speed_sq);
    if (OV029_ENUM_BOOL(g_EnemyArca_FinjerGlideParams[1] < speed_sq))
        StageAudio_PlaySfxAtPos(actor, 14, 1, &actor->pos, 0);
    speed_delta = G8EnemyActor_GetSpeed(actor);
    step_vel = actor->glide_vel;
    CurveSpline_ScaleVec3InPlace(&step_vel, &speed_delta);
    cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + step_vel.x, cur_pos->y + step_vel.y, cur_pos->z + step_vel.z);
    G8EnemyActor_SetPos(actor, &next_pos);
    CurveSpline_ScaleVec3InPlace(&actor->glide_vel, g_EnemyArca_FinjerGlideDampRef);
    EnemyArca_FinjerSyncBoostFx(actor);
    actor->boost_cooldown -= speed_delta;
}
