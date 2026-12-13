// FUN_overlay_28__0219b7dc - readable. matched: src/ov028/FUN_overlay_28__0219b7dc.c
/* Enter Izmaela death state, disabling hit part 0 and starting death track 9. */
#define OV_SELF_0219B7DC
#include "psz_ov028.h"

void EnemyParu_IzmaelaDeathEnter(EnemyParuStateBase *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 9, ENEMY_PARU_FX_ONE, 0);
}
