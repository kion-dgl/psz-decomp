// FUN_overlay_24__0219860c - readable. matched: src/ov024/FUN_overlay_24__0219860c.c
/* Enter Snake submerge state: return to default if already underground, else play submerge. */
#define OV_SELF_0219860C
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_SnakeSubmergeState_Enter(EnemyGurhaciaStateBase *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    int already_under = OV_BOOL_TEST((actor->ext_flags & 2u) == 0);
    if (already_under == 1)
        StageStateMachine_QueueDefault(state->ai_ctrl);
    else {
        actor->ext_flags &= ~2u;
        StageEvent_StartTrack(actor, 0, 5, ENEMY_GURHACIA_FX_ONE, 0);
    }
}

#ifdef __cplusplus
}
#endif
