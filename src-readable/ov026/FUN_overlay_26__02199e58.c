// FUN_overlay_26__02199e58 - readable. matched: src/ov026/FUN_overlay_26__02199e58.c
/* Start Hildegigas flinch animation track 7. */
#define OV_SELF_02199E58
#include "psz_ov026.h"

void EnemyRioh_HildegigasFlinchEnter(EnemyRiohStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_RIOH_FX_ONE, 0);
}
