// FUN_overlay_26__0219953c - readable. matched: src/ov026/FUN_overlay_26__0219953c.c
/* Start Reyhound flinch animation track 6. */
#define OV_SELF_0219953C
#include "psz_ov026.h"

void EnemyRioh_ReyhoundFlinchEnter(EnemyRiohStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_RIOH_FX_ONE, 0);
}
