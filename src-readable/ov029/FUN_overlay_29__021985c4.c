// FUN_overlay_29__021985c4 - readable. matched: src/ov029/FUN_overlay_29__021985c4.c
/* Enter Finjer attack state: play attack track and clear circling flag. */
#define OV_SELF_021985C4
#include "psz_ov029.h"

void EnemyArca_FinjerAttackEnter(EnemyArcaStateBase *state)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, state->actor);
    StageEvent_StartTrack(actor, 0, 6, ENEMY_ARCA_FX_ONE, 0);
    actor->is_circling = 0;
}
