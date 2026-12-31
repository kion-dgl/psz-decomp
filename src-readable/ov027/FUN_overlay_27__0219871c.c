// FUN_overlay_27__0219871c - readable. matched: src/ov027/FUN_overlay_27__0219871c.c
/* Enter the Armadillo death state: reset part offset and start death track. */
#define OV_SELF_0219871C
#include "psz_ov027.h"

void EnemyMakara_ArmadilloDeathEnter(EnemyMakaraStateBase *state)
{
    void *actor = state->actor;
    ModelPartList_SetPartOffset(actor, 0, &g_EnemyMakara_ZeroVec);
    StageEvent_StartTrack(actor, 0, 4, ENEMY_MAKARA_FX_ONE, 0);
}
