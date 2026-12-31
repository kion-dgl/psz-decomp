// FUN_overlay_30__0219934c - readable. matched: src/ov030/FUN_overlay_30__0219934c.c
/* Dispatch next Eulad AI state when idle in the default state. */
#define OV_SELF_0219934C
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyShrine_EuladAiUpdate(EnemyShrineSimpleAiCpp *ai)
{
    if (OV030_CPP_BOOL_NZ(ai->cur_state == ai->default_state)) {
        if (ai->target_id == ENEMY_SHRINE_HANDLE_NONE)
            ai->next_action = 0;
        switch (ai->next_action) {
        case 0:
            if (ai->actor)
                ai->target_id = EnemyAI_FindNearestTarget(ai->actor, &ai->actor->pos);
            StageStateMachine_QueueNext(ai, ai->idle_state);
            break;
        case 1:
            StageStateMachine_QueueNext(ai, ai->move_state);
            break;
        case 2:
            StageStateMachine_QueueNext(ai, ai->attack_state);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
