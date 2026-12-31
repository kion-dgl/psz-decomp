// FUN_overlay_24__02198410 - readable. matched: src/ov024/FUN_overlay_24__02198410.c
/* Tick the Snake idle countdown and queue submerge once the timer expires. */
#define OV_SELF_02198410
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_SnakeIdleState_Update(EnemyGurhaciaTimerState *state)
{
    int expired = OV_BOOL_TEST(g_EnemyGurhacia_ZeroFx >= state->value);
    if (expired) {
        EnemyGurhaciaSnakeAi *ai_ctrl = OV_PTR(EnemyGurhaciaSnakeAi *, state->ai_ctrl);
        ai_ctrl->next_action = 5;
        StageStateMachine_QueueDefault(ai_ctrl);
    }
    state->value -= G8EnemyActor_GetSpeed(state->actor);
}

#ifdef __cplusplus
}
#endif
