// FUN_overlay_30__021989c0 - readable. matched: src/ov030/FUN_overlay_30__021989c0.c
/* Enter Eulad attack state: play cast track 3 and mark move as the next action. */
#define OV_SELF_021989C0
#include "psz_ov030.h"

void EnemyShrine_EuladAttackEnter(EnemyShrineStateBase *state)
{
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_SHRINE_FX_ONE, 0);
    ai->next_action = 1;
}
