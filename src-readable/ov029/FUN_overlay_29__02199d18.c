// FUN_overlay_29__02199d18 - readable. matched: src/ov029/FUN_overlay_29__02199d18.c
/* Enter Korse strafe state: pick random strafe angle and select formation animation. */
#define OV_SELF_02199D18
#include "psz_ov029.h"

void EnemyArca_KorseStrafeEnter(EnemyArcaKorseStrafeState *state)
{
    void *actor = state->actor;
    void *ai = state->ai_ctrl;
    unsigned int roll;

    state->elapsed = 0;
    state->strafe_angle = 0;
    roll = StageActor_RandRange(actor, 4u);
    switch (roll) {
    case 0:
        state->strafe_angle = ENEMY_ARCA_ANGLE_QUARTER;
        break;
    case 1:
        state->strafe_angle = ENEMY_ARCA_ANGLE_THREE_QUARTER;
        break;
    }
    if (EnemyArca_KorseAiIsFollower(ai) == 1 && g_EnemyArca_KorseOrder.command == 1)
        StageEvent_StartTrack(actor, 0, 1, ENEMY_ARCA_FX_ONE, 0);
    else
        StageEvent_StartTrack(actor, 0, 2, ENEMY_ARCA_FX_ONE, 0);
}
