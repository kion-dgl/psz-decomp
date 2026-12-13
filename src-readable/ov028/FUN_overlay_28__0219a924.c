// FUN_overlay_28__0219a924 - readable. matched: src/ov028/FUN_overlay_28__0219a924.c
/* Enter Bolix idle state, choosing standard or armored wait track and random duration. */
#define OV_SELF_0219A924
#include "psz_ov028.h"

void EnemyParu_BolixIdleEnter(EnemyParuBolixIdleState *state)
{
    EnemyParuBolixActor *actor = OV_PTR(EnemyParuBolixActor *, state->actor);
    int track_id = 1;
    state->wait_anim = 1;
    state->elapsed = 0;
    state->duration = 0;
    if (actor->armored_mode == 1) {
        track_id = 2;
        state->wait_anim = StageActor_RandRange(actor, 5) == 0;
        state->duration = OV_U32(StageActor_RandRange(actor, 20) + 30);
    }
    if (state->wait_anim == 1 || state->initialized == 0)
        StageEvent_StartTrack(actor, 0, track_id, ENEMY_PARU_FX_ONE, 0);
    state->initialized = 1;
}
