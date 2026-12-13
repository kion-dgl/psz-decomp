// FUN_overlay_29__0219a0f8 - readable. matched: src/ov029/FUN_overlay_29__0219a0f8.c
/* Enter Korse flinch state: start flinch track. */
#define OV_SELF_0219A0F8
#include "psz_ov029.h"

void EnemyArca_KorseFlinchEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_ARCA_FX_ONE, 0);
}
