// FUN_overlay_27__0219aff0 - readable. matched: src/ov027/FUN_overlay_27__0219aff0.c
/* Enter the Bat death state: compute knockback away from killer and start track 4. */
#define OV_SELF_0219AFF0
#include "psz_ov027.h"

void EnemyMakara_BatDeathEnter(EnemyMakaraBatDeathState *state)
{
    void *actor = state->actor;
    EnemyMakaraBatAi *ai = OV_PTR(EnemyMakaraBatAi *, state->ai_ctrl);
    int killer_id = ai->target_handle;
    int knock_speed;
    EnemyMakaraVec3 dir, knock_vel;
    dir.x = 0;
    dir.y = 0;
    dir.z = 0;
    if (StageActor_GetDeltaToTarget(actor, killer_id, &dir) == 1) {
        if (dir.x || dir.y || dir.z)
            StageVec3_NormalizeHw(&dir, &dir);
        Math_RotateVecY(&dir, ENEMY_MAKARA_ANGLE_HALF);
    }
    knock_speed = g_EnemyMakara_BatDeathSpeed;
    knock_vel.x = OV027_FX_MUL_I(dir.x, knock_speed);
    knock_vel.y = OV027_FX_MUL_I(dir.y, knock_speed);
    knock_vel.z = OV027_FX_MUL_I(dir.z, knock_speed);
    state->knockback_vel = knock_vel;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 4, ENEMY_MAKARA_FX_ONE, 0);
    state->phase = 0;
}
