// FUN_overlay_25__0219954c - readable. matched: src/ov025/FUN_overlay_25__0219954c.c
/* Enter the Seal flinch state by starting animation 5. */
#define OV_SELF_0219954C
#include "psz_ov025.h"

void EnemyOzette_SealFlinchEnter(EnemyOzetteStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_OZETTE_FX_ONE, 0);
}
