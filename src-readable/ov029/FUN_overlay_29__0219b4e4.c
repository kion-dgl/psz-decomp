// FUN_overlay_29__0219b4e4 - readable. matched: src/ov029/FUN_overlay_29__0219b4e4.c
/* Enter Arkzein death state: disable hit flag and start death animation track. */
#define OV_SELF_0219B4E4
#include "psz_ov029.h"

void EnemyArca_ArkzeinDeathEnter(EnemyArcaStateBase *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 9, ENEMY_ARCA_FX_ONE, 0);
}
