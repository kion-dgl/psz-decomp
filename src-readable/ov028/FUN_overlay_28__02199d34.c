// FUN_overlay_28__02199d34 - readable. matched: src/ov028/FUN_overlay_28__02199d34.c
/* Enter Frunaked charge-attack state and choose difficulty-scaled hold time and variant. */
#define OV_SELF_02199D34
#include "psz_ov028.h"

void EnemyParu_FrunakedChargeEnter(EnemyParuFrunakedChargeState *state)
{
    void *actor = state->actor;
    int base_frames;
    int difficulty;
    unsigned int hold_ticks;

    StageEvent_StartTrack(actor, 0, 4, ENEMY_PARU_FX_ONE, 0);
    base_frames = 60;
    difficulty = StageQuest_GetDifficulty(actor);
    if (difficulty == 0)
        base_frames = 60;
    else if (difficulty == 1)
        base_frames = 45;
    else if (difficulty == 2)
        base_frames = 30;
    if (OV_U32(StageActor_RandRange(actor, 3)) < 1) {
        base_frames += 15;
        state->variant = 0;
        hold_ticks = OV_U32(StageActor_RandRange(actor, base_frames) + 15) << 12;
    } else {
        state->variant = 1;
        hold_ticks = OV_U32(base_frames) << 12;
    }
    state->hold_limit = hold_ticks;
    state->phase = 0;
    state->elapsed = 0;
}
