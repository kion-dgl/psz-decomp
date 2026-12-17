// FUN_overlay_23__0219c5c4 - readable. matched: src/ov023/FUN_overlay_23__0219c5c4.c
/* Pop the next queued Mother AI state and request its transition. */
#define OV_SELF_0219C5C4
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherQueueDispatch(EnemyTowerQueueDispatchHost *ai_host)
{
    EnemyTowerQueueDispatchSub *queue_sub = &ai_host->sub;
    int *seq_entry, next_step;

    if (OV023_IS_NZ(OV_BOOL_TEST(queue_sub->active_seq != -1))
        && (queue_sub->step_idx == -1 || OV023_IS_NZ(OV_BOOL_TEST(ai_host->cur_state == ai_host->default_state)))) {
        next_step = queue_sub->step_idx + 1;
        queue_sub->step_idx = next_step;
        seq_entry = ai_host->seq_table + queue_sub->active_seq * 2;
        if (next_step < seq_entry[1])
            StageStateMachine_QueueNext(ai_host, OV_PTR(int *, seq_entry[0])[next_step]);
        else {
            queue_sub->active_seq = -1;
            queue_sub->step_idx = -1;
        }
    }
}

#ifdef __cplusplus
}
#endif
