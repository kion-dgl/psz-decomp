// FUN_overlay_21__0219b56c - readable. matched: src/ov021/FUN_overlay_21__0219b56c.c
/* Advance the tentacle's local yaw toward a requested target angle. */
#define OV_SELF_0219B56C
#include "psz_ov021.h"

int BossOctoDiablo_TentacleStepYawToAngle(BossOctoTentacleAngles *angles, unsigned short target)
{
    int reached = 0;
    unsigned short distance = angles->base_yaw - target;
    int negative = 0;
    unsigned short step;

    if (distance >= BOSS_OCTO_ANGLE_HALF) {
        distance = 0x10000 - distance;
        negative = 1;
    }
    if (angles->yaw_step < 910)
        angles->yaw_step += 30;
    step = angles->yaw_step;
    if (step > distance) {
        step = distance;
        angles->yaw_step = 0;
        reached = 1;
    }
    if (negative)
        angles->base_yaw += step;
    else
        angles->base_yaw -= step;
    return reached;
}
