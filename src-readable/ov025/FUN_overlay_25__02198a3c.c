// FUN_overlay_25__02198a3c - readable. matched: src/ov025/FUN_overlay_25__02198a3c.c
/* Enter the Roc attack state: choose close or wide attack animation by heading difference, or abort if target lost. */
#define OV_SELF_02198A3C
#include "psz_ov025.h"

void EnemyOzette_RocAttackEnter(EnemyOzetteStateBase *state)
{
    EnemyOzetteRocAi *ai_ctrl = OV_PTR(EnemyOzetteRocAi *, state->ai_ctrl);
    EnemyOzetteRocActor *actor;
    EnemyOzetteVec3 target_pos, actor_pos, delta_vec;

    if (!EnemyOzette_RocAiGetTargetPos(ai_ctrl, &target_pos)) {
        ai_ctrl->next_action = 0;
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    actor = OV_PTR(EnemyOzetteRocActor *, state->actor);
    actor_pos = actor->pos;
    delta_vec.x = target_pos.x - actor_pos.x;
    delta_vec.y = target_pos.y - actor_pos.y;
    delta_vec.z = target_pos.z - actor_pos.z;
    if (EnemyOzette_RocCalcHeadingDiff(actor, &delta_vec) < 6144)
        StageEvent_StartTrack(state->actor, 0, 3, ENEMY_OZETTE_FX_ONE, 0);
    else
        StageEvent_StartTrack(state->actor, 0, 4, ENEMY_OZETTE_FX_ONE, 0);
}
