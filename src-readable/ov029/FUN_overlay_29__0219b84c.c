// FUN_overlay_29__0219b84c - readable. matched: src/ov029/FUN_overlay_29__0219b84c.c
/* Enter Arkzein idle state: start idle track. */
#define OV_SELF_0219B84C
#include "psz_ov029.h"

void EnemyArca_ArkzeinIdleEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_ARCA_FX_ONE, 0);
}
