// FUN_overlay_29__0219b708 - readable. matched: src/ov029/FUN_overlay_29__0219b708.c
/* Drive Arkzein forward at charge speed with tread SFX until seven rush cycles finish. */
#define OV_SELF_0219B708
#include "psz_ov029.h"

void EnemyArca_ArkzeinChargeRush(EnemyArcaArkzeinChargeState *state)
{
    EnemyArcaArkzeinActor *actor = OV_PTR(EnemyArcaArkzeinActor *, state->actor);
    EnemyArcaVec3 rush_vel;
    EnemyArcaVec3 actor_pos;
    int rush_speed;

    rush_vel.x = 0;
    rush_vel.y = 0;
    rush_vel.z = 0;
    G8EnemyActor_GetForward(actor, &rush_vel);
    rush_speed = g_EnemyArca_ArkzeinChargeSpeed;
    rush_vel.x = OV029_FX_MUL_I(rush_vel.x, rush_speed);
    rush_vel.y = OV029_FX_MUL_I(rush_vel.y, rush_speed);
    rush_vel.z = OV029_FX_MUL_I(rush_vel.z, rush_speed);
    EnemyArca_ArkzeinMoveByDir(actor, &rush_vel);
    actor_pos = actor->pos;
    StageAudio_PlaySfxAtPos(actor, 15, 1, &actor_pos, 0);
    if (StageEvent_IsTrackComplete(state->actor, 0)) {
        state->rush_cycles++;
        if (state->rush_cycles > 6) {
            state->phase = 2;
            StageEvent_StartTrack(state->actor, 0, 4, ENEMY_ARCA_FX_ONE, 0);
        }
    }
}
