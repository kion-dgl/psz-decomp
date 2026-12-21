// FUN_overlay_28__0219a6c4 - readable. matched: src/ov028/FUN_overlay_28__0219a6c4.c
/* Enter Bolix uncurl state, leaving armored mode and binding the slot 4 uncurl animation. */
#define OV_SELF_0219A6C4
#include "psz_ov028.h"

void EnemyParu_BolixUncurlEnter(EnemyParuBolixUncurlState *state)
{
    EnemyParuBolixActor *actor = OV_PTR(EnemyParuBolixActor *, state->actor);
    actor->armored_mode = 0;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_PARU_FX_ONE, 0);
    G9EnemyPart_SetHitFlag(actor, 1, 0);
    state->anim_time = 0;
    StageActorTable_BindSlotAnim(actor, 0, 4, 0, 0);
}
