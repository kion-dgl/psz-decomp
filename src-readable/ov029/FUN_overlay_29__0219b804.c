// FUN_overlay_29__0219b804 - readable. matched: src/ov029/FUN_overlay_29__0219b804.c
/* Enter Arkzein missile salvo state: start missile launch track. */
#define OV_SELF_0219B804
#include "psz_ov029.h"

void EnemyArca_ArkzeinMissileEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_ARCA_FX_ONE, 0);
}
