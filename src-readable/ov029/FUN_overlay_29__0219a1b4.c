// FUN_overlay_29__0219a1b4 - readable. matched: src/ov029/FUN_overlay_29__0219a1b4.c
/* Enter Korse panic state: start spin track and randomize angular spin and heading. */
#define OV_SELF_0219A1B4
#include "psz_ov029.h"

void EnemyArca_KorsePanicEnter(EnemyArcaKorsePanicState *state)
{
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, state->actor);
    int spin_step;
    StageEvent_StartTrack(actor, 0, 4, ENEMY_ARCA_FX_ONE, 0);
    state->cycle_count = 0;
    state->frame_count = 0;
    spin_step = StageActor_RandRange(actor, 512u);
    if (spin_step % 2)
        spin_step = -spin_step;
    state->spin_rate = spin_step;
    actor->yaw = StageActor_RandRange(actor, ENEMY_ARCA_ANGLE_FULL);
}
