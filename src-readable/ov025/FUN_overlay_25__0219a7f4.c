// FUN_overlay_25__0219a7f4 - readable. matched: src/ov025/FUN_overlay_25__0219a7f4.c
/* Enter the Frog tongue attack state by starting animation 7. */
#define OV_SELF_0219A7F4
#include "psz_ov025.h"

void EnemyOzette_FrogTongueEnter(EnemyOzetteStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_OZETTE_FX_ONE, 0);
}
