// FUN_overlay_25__0219a470 - readable. matched: src/ov025/FUN_overlay_25__0219a470.c
/* Enter the Frog decision state: start idle animation and compute a difficulty-scaled wait delay. */
#define OV_SELF_0219A470
#include "psz_ov025.h"

void EnemyOzette_FrogDecideEnter(EnemyOzetteTimedState *state)
{
    EnemyOzetteFrogActor *actor = OV_PTR(EnemyOzetteFrogActor *, state->actor);
    unsigned int delay_frames;

    StageEvent_StartTrack(actor, 0, 1, ENEMY_OZETTE_FX_ONE, 0);
    if (!StageQuest_GetDifficulty(actor))
        delay_frames = FieldRand_Mod(30) + 30;
    else if (!actor->variant)
        delay_frames = FieldRand_Mod(15) + 15;
    else
        delay_frames = FieldRand_Mod(30);
    if (actor->variant == 1)
        delay_frames += 30;
    state->timer = delay_frames << 12;
    state->extra = 0;
}
