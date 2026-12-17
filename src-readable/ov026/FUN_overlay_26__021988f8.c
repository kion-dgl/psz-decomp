// FUN_overlay_26__021988f8 - readable. matched: src/ov026/FUN_overlay_26__021988f8.c
/* Enter Usanny wander state: randomize yaw within +/-135 degrees, start hop animation, and set count. */
#define OV_SELF_021988F8
#include "psz_ov026.h"

void EnemyRioh_UsannyWanderEnter(EnemyRiohTimedState *state)
{
    EnemyRiohBaseActor *actor = OV_PTR(EnemyRiohBaseActor *, state->actor);
    unsigned short heading = actor->yaw;
    actor->yaw = (FieldRand_Mod(24576) - 12288) + heading;
    StageEvent_StartTrack(actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
    state->timer = 2;
}
