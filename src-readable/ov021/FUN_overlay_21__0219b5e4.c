// FUN_overlay_21__0219b5e4 - readable. matched: src/ov021/FUN_overlay_21__0219b5e4.c
/* Return the tentacle's local yaw smoothly toward its neutral center angle. */
#define OV_SELF_0219B5E4
#include "psz_ov021.h"

int BossOctoDiablo_TentacleStepYawToCenter(BossOctoTentacleAngles *angles)
{
    int reached = 0;
    unsigned short distance = angles->cur_yaw - angles->target_yaw;
    int negative = 0;
    unsigned short step;

    if (distance >= BOSS_OCTO_ANGLE_HALF) {
        distance = 0x10000 - distance;
        negative = 1;
    }
    if (angles->yaw_step < 182)
        angles->yaw_step += 6;
    step = angles->yaw_step;
    if (step > distance) {
        step = distance;
        angles->yaw_step = 0;
        reached = 1;
    }
    if (negative)
        angles->cur_yaw += step;
    else
        angles->cur_yaw -= step;
    return reached;
}
