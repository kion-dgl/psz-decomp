// FUN_overlay_26__02199ac4 - readable. matched: src/ov026/FUN_overlay_26__02199ac4.c
/* Handle Hildegigas hit event: flinch at HP thresholds or counter-rush when eligible. */
#define OV_SELF_02199AC4
#include "psz_ov026.h"

void EnemyRioh_HildegigasAiOnHit(EnemyRiohHildegigasAi *ai_ctrl)
{
    EnemyRiohBaseActor *actor = OV_PTR(EnemyRiohBaseActor *, ai_ctrl->actor);
    int current_hp = actor->current_hp;
    int threshold = 3 * actor->hp_threshold_unit;
    if (2 * current_hp > threshold) {
        if (!(ai_ctrl->hp_trigger_mask & 1)) {
            ai_ctrl->hp_trigger_mask |= 1;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
            return;
        }
    } else if (current_hp > threshold) {
        if (!(ai_ctrl->hp_trigger_mask & 2)) {
            ai_ctrl->hp_trigger_mask |= 2;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
            return;
        }
    }
    if (EnemyRioh_HildegigasAiShouldCounterRush(ai_ctrl) == 1)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_rush);
}
