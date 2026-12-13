// FUN_overlay_31__0219b80c - readable. matched: src/ov031/FUN_overlay_31__0219b80c.c
/* Rotate Mother Core's yaw toward target_yaw by at most turn_speed scaled by frame delta. */
#define OV_SELF_0219B80C
#include "psz_ov031.h"

unsigned short BossMother_CoreTurnTowardYaw(BossMotherCoreActor *core, unsigned short target_yaw, unsigned int turn_speed)
{
    unsigned short delta = target_yaw - core->yaw;
    int reverse = 0;

    if (delta >= BOSS_MOTHER_ANGLE_HALF) {
        delta = BOSS_MOTHER_ANGLE_FULL - delta;
        reverse = 1;
    }
    turn_speed = OV031_FX_MUL_U16(turn_speed, G8EnemyActor_GetSpeed(core));
    if (turn_speed > delta)
        turn_speed = delta;
    if (reverse)
        target_yaw = core->yaw - turn_speed;
    else
        target_yaw = turn_speed + core->yaw;
    core->yaw = target_yaw;
    return target_yaw;
}
