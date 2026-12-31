// FUN_overlay_27__0219be34 - readable. matched: src/ov027/FUN_overlay_27__0219be34.c
/* Enter the Tiger death state: disable hit flag, start death track 7, and reset phase. */
#define OV_SELF_0219BE34
#include "psz_ov027.h"

void EnemyMakara_TigerDeathEnter(EnemyMakaraTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 7, ENEMY_MAKARA_FX_ONE, 0);
    state->phase = 0;
}
