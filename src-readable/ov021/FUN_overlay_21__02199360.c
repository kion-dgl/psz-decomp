// FUN_overlay_21__02199360 - readable. matched: src/ov021/FUN_overlay_21__02199360.c
/* Step Octo Diablo's yaw toward a target world position up to the angular step limit. */
#define OV_SELF_02199360
#define OV_ARM_0205C9E4
#include "psz_ov021.h"

int BossOctoDiablo_TurnTowardTarget(unsigned char *p, const int *target, unsigned int step, int relative) {
    int vec[3];
    int done = 0;
    unsigned short current, delta;
    int positive;
    G10_Vec3Sub(vec, target, (const int *)(p + 56));
    if (relative == 0) current = OV_U16_AT(p, 264);
    else current = (unsigned short)(OV_U16_AT(p, 264) + OV_U16_AT(p, 266));
    delta = (unsigned short)(current - AT1_FX_Atan2Idx(vec[0], vec[2]));
    positive = 0;
    if (delta >= 32768) {
        delta = (unsigned short)(65536 - delta);
        positive = 1;
    }
    if (delta < step) {
        step = delta;
        done = 1;
    }
    if (positive) current += step;
    else current -= step;
    if (relative == 0) OV_U16_AT(p, 264) = current;
    else OV_U16_AT(p, 266) = current - OV_U16_AT(p, 264);
    return done;
}
