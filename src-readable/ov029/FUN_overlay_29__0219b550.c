// FUN_overlay_29__0219b550 - readable. matched: src/ov029/FUN_overlay_29__0219b550.c
/* Enter Arkzein rear attack state: start spin-sweep track. */
#define OV_SELF_0219B550
#include "psz_ov029.h"

void EnemyArca_ArkzeinRearAttackEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_ARCA_FX_ONE, 0);
}
