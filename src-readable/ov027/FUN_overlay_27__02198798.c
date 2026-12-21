// FUN_overlay_27__02198798 - readable. matched: src/ov027/FUN_overlay_27__02198798.c
/* Enter the Armadillo uncurl state: start track 7, clear part offset, and reset timers. */
#define OV_SELF_02198798
#include "psz_ov027.h"

void EnemyMakara_ArmadilloUncurlEnter(EnemyMakaraTimedState *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 7, ENEMY_MAKARA_FX_ONE, 0);
    ModelPartList_SetPartOffset(actor, 0, &g_EnemyMakara_ZeroVec);
    state->timer = g_EnemyMakara_ZeroFx;
    state->phase = 0;
}
