// FUN_overlay_27__0219bdf4 - readable. matched: src/ov027/FUN_overlay_27__0219bdf4.c
/* Enter the Tiger flinch state by starting track 6. */
#define OV_SELF_0219BDF4
#include "psz_ov027.h"

void EnemyMakara_TigerFlinchEnter(EnemyMakaraStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_MAKARA_FX_ONE, 0);
}
