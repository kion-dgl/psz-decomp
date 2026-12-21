// FUN_overlay_26__0219960c - readable. matched: src/ov026/FUN_overlay_26__0219960c.c
/* Start Hildegigas chase animation track 2. */
#define OV_SELF_0219960C
#include "psz_ov026.h"

void EnemyRioh_HildegigasChaseEnter(EnemyRiohStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
}
