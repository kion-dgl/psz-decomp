// FUN_overlay_27__0219ad3c - readable. matched: src/ov027/FUN_overlay_27__0219ad3c.c
/* Update the Bat AI controller: swoop when in range or hover-strafe around the target. */
#define OV_SELF_0219AD3C
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_BatAiUpdate(EnemyMakaraBatAi *ai)
{
    EnemyMakaraVec3 target_delta;
    if (OV_BOOL_TEST(ai->current_state == ai->default_state)) {
        if (StageActor_GetDeltaToTarget(ai->actor, ai->target_handle, &target_delta) == 1) {
            if (EnemyMakara_BatAiCanSwoop(ai, &target_delta) == 1)
                StageStateMachine_QueueNext(ai, ai->state_swoop);
            else
                StageStateMachine_QueueNext(ai, ai->state_hover);
        } else {
            EnemyMakara_BatAiFindTarget(ai);
            StageStateMachine_QueueNext(ai, ai->state_hover);
        }
    }
}

#ifdef __cplusplus
}
#endif
