// FUN_overlay_24__02198950 - readable. matched: src/ov024/FUN_overlay_24__02198950.c
/* Enter Snake emerge state: return to default if already surfaced, else set flag and emerge. */
#define OV_SELF_02198950
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_SnakeEmergeState_Enter(EnemyGurhaciaStateBase *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    int surfaced = OV_BOOL_TEST(actor->ext_flags & 2u);
    if (surfaced == 1)
        StageStateMachine_QueueDefault(state->ai_ctrl);
    else {
        actor->ext_flags |= 2u;
        StageEvent_StartTrack(actor, 0, 4, ENEMY_GURHACIA_FX_ONE, 0);
    }
}

#ifdef __cplusplus
}
#endif
