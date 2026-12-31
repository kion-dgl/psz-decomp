// FUN_overlay_25__02198868 - readable. matched: src/ov025/FUN_overlay_25__02198868.c
/* Handle Roc hit events by queuing the flinch state once per HP threshold band. */
#define OV_SELF_02198868
#include "psz_ov025.h"

void EnemyOzette_RocAiOnHit(EnemyOzetteRocAi *ai_ctrl)
{
    EnemyOzetteRocActor *actor = OV_PTR(EnemyOzetteRocActor *, ai_ctrl->actor);
    int hp_now = actor->current_hp;
    int threshold = actor->hp_threshold_unit * 3;

    if (hp_now > threshold) {
        if (!(ai_ctrl->hp_trigger_mask & 1u)) {
            ai_ctrl->hp_trigger_mask |= 1u;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
        }
    } else if (hp_now * 2 > threshold) {
        if (!(ai_ctrl->hp_trigger_mask & 2u)) {
            ai_ctrl->hp_trigger_mask |= 2u;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
        }
    }
}
