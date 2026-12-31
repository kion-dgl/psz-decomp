// FUN_overlay_25__0219a8bc - readable. matched: src/ov025/FUN_overlay_25__0219a8bc.c
/* Enter the Frog hop state by starting animation 3. */
#define OV_SELF_0219A8BC
#include "psz_ov025.h"

void EnemyOzette_FrogHopEnter(EnemyOzetteStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_OZETTE_FX_ONE, 0);
}
