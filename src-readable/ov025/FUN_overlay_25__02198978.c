// FUN_overlay_25__02198978 - readable. matched: src/ov025/FUN_overlay_25__02198978.c
/* Update the Roc spawn descent altitude until the spawn animation completes. */
#define OV_SELF_02198978
#define OV025_ZERO_FX_VOLATILE
#include "psz_ov025.h"

void EnemyOzette_RocSpawnUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteRocActor *actor = OV_PTR(EnemyOzetteRocActor *, state->actor);
    EnemyOzetteVec3 actor_pos;
    int altitude, clamped;

    Fx32_MulToDst(&altitude, &g_EnemyOzette_RocSpawnDescentRate, &state->timer);
    clamped = !(g_EnemyOzette_ZeroFx <= altitude);
    if (clamped)
        altitude = g_EnemyOzette_ZeroFx;
    actor_pos = actor->pos;
    actor_pos.y = altitude;
    actor->pos = actor_pos;
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    state->timer -= G8EnemyActor_GetSpeed(actor);
}
