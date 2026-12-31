// FUN_overlay_27__0219a200 - readable. matched: src/ov027/FUN_overlay_27__0219a200.c
/* Enter the Mole emerge state: play emerge animation and unlock actor visibility flags. */
#define OV_SELF_0219A200
#include "psz_ov027.h"

void EnemyMakara_MoleEmergeEnter(EnemyMakaraStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_MAKARA_FX_ONE, 0);
    StageActor_UnlockFxBit(actor, 1);
    StageActor_SetStateFlagBit3(actor);
}
