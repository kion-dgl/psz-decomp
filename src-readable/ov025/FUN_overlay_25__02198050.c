// FUN_overlay_25__02198050 - readable. matched: src/ov025/FUN_overlay_25__02198050.c
/* Enter the Roc circling state: start flight animation, choose duration, and pick orbit direction. */
#define OV_SELF_02198050
#include "psz_ov025.h"

void EnemyOzette_RocCircleEnter(EnemyOzetteTimedState *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = (FieldRand_Mod(61) + 60) << 12;
    state->extra = FieldRand_Mod(101) < 50;
}
