// FUN_overlay_29__0219b4a4 - readable. matched: src/ov029/FUN_overlay_29__0219b4a4.c
/* Enter Arkzein flinch state: start flinch track. */
#define OV_SELF_0219B4A4
#include "psz_ov029.h"

void EnemyArca_ArkzeinFlinchEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 8, ENEMY_ARCA_FX_ONE, 0);
}
