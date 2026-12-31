// FUN_overlay_30__0219a610 - readable. matched: src/ov030/FUN_overlay_30__0219a610.c
/* Enter Phobos dash state: start dash track 9, copy dash parameters, and compute travel yaw. */
#define OV_SELF_0219A610
#include "psz_ov030.h"

void EnemyShrine_PhobosDashEnter(EnemyShrinePhobosDashState *state)
{
    EnemyShrinePhobosActor *actor = state->actor;
    EnemyShrinePhobosAi *ai = OV_PTR(EnemyShrinePhobosAi *, state->ai_ctrl);
    EnemyShrineVec3 target_pos;
    unsigned short actor_yaw;

    StageEvent_StartTrack(actor, 0, 9, ENEMY_SHRINE_FX_ONE, 0);
    state->duration = ai->pending_dash_dur;
    state->elapsed = g_EnemyShrine_ZeroFx;
    state->dash_mode = ai->pending_dash_mode;
    state->turn_speed = ai->pending_dash_turn;
    state->step = 0;

    actor_yaw = actor->yaw;
    if (EnemyShrine_PhobosAiGetTargetPos(ai, &target_pos)) {
        EnemyShrineVec3 delta_vec;
        const EnemyShrineVec3 *actor_pos = &actor->pos;
        switch (state->dash_mode) {
        case 0: {
            EnemyShrineVec3 to_target;
            G10_Vec3Sub(&to_target, &target_pos, actor_pos);
            delta_vec = to_target;
            break;
        }
        case 1: {
            EnemyShrineVec3 away_from_target;
            G10_Vec3Sub(&away_from_target, actor_pos, &target_pos);
            delta_vec = away_from_target;
            break;
        }
        }
        delta_vec.y = 0;
        G8Vec3_NormalizeInPlace(&delta_vec);
        {
            unsigned short travel_yaw = FX_AcosIdx(delta_vec.z);
            if (delta_vec.x < 0)
                travel_yaw = OV_U16(ENEMY_SHRINE_ANGLE_FULL - travel_yaw);
            state->dash_yaw = travel_yaw;
        }
    } else
        state->dash_yaw = OV_U16(actor_yaw + ENEMY_SHRINE_ANGLE_HALF);
}
