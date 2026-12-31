// FUN_overlay_26__02199c34 - readable. matched: src/ov026/FUN_overlay_26__02199c34.c
/* Return 1 if Hildegigas can trigger a counter-rush from chase or idle state. */
#define OV_SELF_02199C34
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_HildegigasAiShouldCounterRush(EnemyRiohHildegigasAi *ai_ctrl)
{
    void *current = ai_ctrl->current_state;
    EnemyRiohGorillaActor *actor;
    if (OV026_CPP_FALSE(ai_ctrl->state_chase == current) && OV026_CPP_FALSE(ai_ctrl->state_idle == current))
        return 0;
    actor = OV_PTR(EnemyRiohGorillaActor *, ai_ctrl->actor);
    if (OV026_CPP_ONE(actor->variant == 2))
        return 0;
    if (StageActor_RandRange(actor, 3))
        return 0;
    ai_ctrl->target_handle = EnemyAI_SelectBestTarget(actor);
    return 1;
}

#ifdef __cplusplus
}
#endif
