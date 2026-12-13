// FUN_overlay_25__0219a4c8 - readable. matched: src/ov025/FUN_overlay_25__0219a4c8.c
/* Update the Frog decision state: pick spit, tongue, hop, or turn based on target range, angle, and variant. */
#define OV_SELF_0219A4C8
#include "psz_ov025.h"

void EnemyOzette_FrogDecideUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteFrogActor *actor = OV_PTR(EnemyOzetteFrogActor *, state->actor);
    EnemyOzetteFrogAi *ai_ctrl = OV_PTR(EnemyOzetteFrogAi *, state->ai_ctrl);
    EnemyOzetteVec3 origin = actor->pos;
    EnemyOzetteVec3 target_pos, delta_vec;
    unsigned int heading_diff;
    int dist_spit_a, dist_tongue_a, dist_tongue_b, dist_spit_b, dist_tongue_c, dist_spit_c, dt;

    if (!EnemyOzette_FrogAiGetTargetPos(ai_ctrl, &target_pos)) {
        StageStateMachine_QueueDefault(state->ai_ctrl);
        goto advance_timer; /* note: shared timer epilogue matches twin branch layout */
    }
    {
        delta_vec.x = target_pos.x - origin.x;
        delta_vec.y = target_pos.y - origin.y;
        delta_vec.z = target_pos.z - origin.z;
        heading_diff = EnemyOzette_FrogCalcHeadingDiff(actor, &delta_vec);
        if (actor->variant == 0) {
            if (state->extra > state->timer) {
                if (ai_ctrl->move_count >= 2) {
                    G10_Vec3Length(&dist_spit_a, &delta_vec);
                    if (OV025_ENUM_BOOL(dist_spit_a < g_EnemyOzette_FrogTongueRangeSq[2]) &&
                        !OV025_ENUM_BOOL(actor->spit_state)) {
                        ai_ctrl->next_action = 1;
                        StageStateMachine_QueueDefault(ai_ctrl);
                        goto advance_timer; /* note: shared timer epilogue */
                    }
                }
                if (heading_diff > 0x2000u) {
                    ai_ctrl->next_action = 4;
                    StageStateMachine_QueueDefault(ai_ctrl);
                    goto advance_timer; /* note: shared timer epilogue */
                }
                if (FieldRand_Mod(3) < 1u) {
                    G10_Vec3Length(&dist_tongue_a, &delta_vec);
                    if (OV025_ENUM_BOOL(dist_tongue_a < g_EnemyOzette_FrogTongueRangeSq[0])) {
                        ai_ctrl->next_action = 2;
                        StageStateMachine_QueueDefault(ai_ctrl);
                        goto advance_timer; /* note: shared timer epilogue */
                    }
                }
                ai_ctrl->next_action = 3;
                StageStateMachine_QueueDefault(ai_ctrl);
            }
        } else if (actor->variant == 1) {
            if (ai_ctrl->move_count || state->extra > state->timer) {
                if (ai_ctrl->move_count < 3) {
                    G10_Vec3Length(&dist_tongue_b, &delta_vec);
                    if (OV025_ENUM_BOOL(dist_tongue_b < g_EnemyOzette_FrogTongueRangeSq[0]) &&
                        ai_ctrl->move_count > 1 && heading_diff <= 0x2000u) {
                        ai_ctrl->next_action = 2;
                        StageStateMachine_QueueDefault(ai_ctrl);
                        ai_ctrl->move_count = 0;
                        goto advance_timer; /* note: shared timer epilogue */
                    }
                    G10_Vec3Length(&dist_spit_b, &delta_vec);
                    if (OV025_ENUM_BOOL(dist_spit_b < g_EnemyOzette_FrogTongueRangeSq[2]) &&
                        ai_ctrl->move_count > 1 && !OV025_ENUM_BOOL(actor->spit_state)) {
                        ai_ctrl->next_action = 1;
                        StageStateMachine_QueueDefault(ai_ctrl);
                        ai_ctrl->move_count = 0;
                        goto advance_timer; /* note: shared timer epilogue */
                    }
                    if (heading_diff > 0x2000u) {
                        ai_ctrl->next_action = 4;
                        StageStateMachine_QueueDefault(ai_ctrl);
                        goto advance_timer; /* note: shared timer epilogue */
                    }
                    ai_ctrl->next_action = 3;
                    StageStateMachine_QueueDefault(ai_ctrl);
                } else {
                    G10_Vec3Length(&dist_tongue_c, &delta_vec);
                    if (OV025_ENUM_BOOL(dist_tongue_c < g_EnemyOzette_FrogTongueRangeSq[0]) &&
                        heading_diff <= 0x2000u) {
                        ai_ctrl->next_action = 2;
                        StageStateMachine_QueueDefault(ai_ctrl);
                    } else {
                        G10_Vec3Length(&dist_spit_c, &delta_vec);
                        if (OV025_ENUM_BOOL(dist_spit_c < g_EnemyOzette_FrogTongueRangeSq[2]) &&
                            !OV025_ENUM_BOOL(actor->spit_state)) {
                            ai_ctrl->next_action = 1;
                            StageStateMachine_QueueDefault(state->ai_ctrl);
                        } else
                            StageStateMachine_QueueDefault(state->ai_ctrl);
                    }
                    ai_ctrl->move_count = 0;
                }
            }
        }
    }
advance_timer: /* note: shared timer epilogue */
    dt = G8EnemyActor_GetSpeed(state->actor);
    state->extra += dt;
}
