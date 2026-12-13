// FUN_overlay_29__02199c34 - readable. matched: src/ov029/FUN_overlay_29__02199c34.c
/* Enter Korse aim state: start aim/idle animation track. */
#define OV_SELF_02199C34
#include "psz_ov029.h"

void EnemyArca_KorseAimEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_ARCA_FX_ONE, 0);
}
