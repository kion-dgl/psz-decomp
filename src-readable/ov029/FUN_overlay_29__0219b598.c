// FUN_overlay_29__0219b598 - readable. matched: src/ov029/FUN_overlay_29__0219b598.c
/* Enter Arkzein homing orb attack state: start orb-launch track. */
#define OV_SELF_0219B598
#include "psz_ov029.h"

void EnemyArca_ArkzeinOrbShotEnter(EnemyArcaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_ARCA_FX_ONE, 0);
}
