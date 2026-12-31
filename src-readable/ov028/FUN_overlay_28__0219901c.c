// FUN_overlay_28__0219901c - readable. matched: src/ov028/FUN_overlay_28__0219901c.c
/* Enter Pobomma forward-hop state by playing animation track 3. */
#define OV_SELF_0219901C
#include "psz_ov028.h"

void EnemyParu_PobommaHopFwdEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_PARU_FX_ONE, 0);
}
