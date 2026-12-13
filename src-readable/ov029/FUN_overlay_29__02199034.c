// FUN_overlay_29__02199034 - readable. matched: src/ov029/FUN_overlay_29__02199034.c
/* Select the next Finjer AI state whenever the machine returns to its default state. */
#define OV_SELF_02199034
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyArca_FinjerAiDecideState(EnemyArcaFinjerAi *ai)
{
    int at_default = OV_BOOL_TEST(ai->current_state == ai->default_state);
    if (at_default) {
        switch (ai->next_action) {
        case 0:
            EnemyArca_FinjerAiAcquireTarget(ai);
            StageStateMachine_QueueNext(ai, ai->state_idle);
            break;
        case 1:
            StageStateMachine_QueueNext(ai, ai->state_charge);
            break;
        case 2:
            StageStateMachine_QueueNext(ai, ai->state_attack);
            break;
        case 3:
            StageStateMachine_QueueNext(ai, ai->state_orbit);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
