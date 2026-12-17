// FUN_overlay_29__021981cc - readable. matched: src/ov029/FUN_overlay_29__021981cc.c
/* Enter Finjer flinch state: play flinch track and clear circling flag. */
#define OV_SELF_021981CC
#include "psz_ov029.h"

void EnemyArca_FinjerFlinchEnter(EnemyArcaStateBase *state)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, state->actor);
    StageEvent_StartTrack(actor, 0, 7, ENEMY_ARCA_FX_ONE, 0);
    actor->is_circling = 0;
}
