// FUN_overlay_29__0219a1fc - readable. matched: src/ov029/FUN_overlay_29__0219a1fc.c
/* Update Korse panic state: drift forward while spinning until self-destruct triggers. */
#define OV_SELF_0219A1FC
#include "psz_ov029.h"

void EnemyArca_KorsePanicUpdate(EnemyArcaKorsePanicState *state)
{
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, state->actor);
    EnemyArcaVec3 move_vel;
    int speed_scale;

    if (StageEvent_IsTrackComplete(actor, 0) == 1)
        state->cycle_count++;
    state->frame_count++;
    if (((state->cycle_count >= 6) | (state->frame_count > 300)) == 1) {
        actor->self_destruct_armed = 1;
        CombatActor_NotifyHitV5(actor->actor_id);
    }
    if (state->cycle_count > 0) {
        G8EnemyActor_GetForward(actor, &move_vel);
        speed_scale = g_EnemyArca_KorsePanicSpeed;
        move_vel.x = OV029_FX_MUL_I(move_vel.x, speed_scale);
        move_vel.y = OV029_FX_MUL_I(move_vel.y, speed_scale);
        move_vel.z = OV029_FX_MUL_I(move_vel.z, speed_scale);
        EnemyArca_KorseMoveByDir(actor, &move_vel);
        actor->yaw = OV_U16(state->spin_rate) + actor->yaw;
    }
}
