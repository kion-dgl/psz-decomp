// FUN_overlay_26__0219aeb0 - readable. matched: src/ov026/FUN_overlay_26__0219aeb0.c
/* Start Stagg flinch animation track 7. */
#define OV_SELF_0219AEB0
#include "psz_ov026.h"

void EnemyRioh_StaggFlinchEnter(EnemyRiohStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_RIOH_FX_ONE, 0);
}
