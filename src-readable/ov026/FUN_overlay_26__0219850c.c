// FUN_overlay_26__0219850c - readable. matched: src/ov026/FUN_overlay_26__0219850c.c
/* Start Usanny flinch animation track 4. */
#define OV_SELF_0219850C
#include "psz_ov026.h"

void EnemyRioh_UsannyFlinchEnter(EnemyRiohStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_RIOH_FX_ONE, 0);
}
