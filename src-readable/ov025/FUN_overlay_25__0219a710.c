// FUN_overlay_25__0219a710 - readable. matched: src/ov025/FUN_overlay_25__0219a710.c
/* Enter the Frog flinch state by starting animation 5. */
#define OV_SELF_0219A710
#include "psz_ov025.h"

void EnemyOzette_FrogFlinchEnter(EnemyOzetteStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_OZETTE_FX_ONE, 0);
}
