// FUN_overlay_27__0219a6a4 - readable. matched: src/ov027/FUN_overlay_27__0219a6a4.c
/* Enter the Mole flinch state by starting track 9. */
#define OV_SELF_0219A6A4
#include "psz_ov027.h"

void EnemyMakara_MoleFlinchEnter(EnemyMakaraStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 9, ENEMY_MAKARA_FX_ONE, 0);
}
