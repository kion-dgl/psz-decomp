// FUN_overlay_21__0219b424 - readable. matched: src/ov021/FUN_overlay_21__0219b424.c
/* Step the tentacle heading smoothly toward its current tracked target. */
#define OV_SELF_0219B424
#include "psz_ov021.h"

int BossOctoDiablo_TentacleTrackTarget(unsigned char *tentacle)
{
    int aligned = 0;
    unsigned short heading = 0;
    unsigned short diff;
    int side;
    unsigned short step;

    if (OV_S32_AT(tentacle, 124) != -1 && BossOctoDiablo_TentacleCalcTargetYaw(tentacle, &heading)) {
        diff = OV_U16(OV_U16_AT(tentacle, 76) + OV_U16_AT(OV_PTR_AT(unsigned char *, tentacle, 4), 264) - heading);
        side = 0;
        if (diff >= 32768) {
            diff = OV_U16(65536 - diff);
            side = 1;
        }
        if (OV_S32_AT(tentacle, 88) != side)
            OV_U16_AT(tentacle, 82) = 0;
        OV_S32_AT(tentacle, 88) = side;
        if (OV_U16_AT(tentacle, 82) < 182)
            OV_U16_AT(tentacle, 82) += 6;
        step = OV_U16_AT(tentacle, 82);
        if (step > diff) {
            step = diff;
            aligned = 1;
        }
        if (side)
            OV_U16_AT(tentacle, 76) += step;
        else
            OV_U16_AT(tentacle, 76) -= step;
        OV_S32_AT(tentacle, 92) = 1;
    } else {
        if (OV_S32_AT(tentacle, 92)) {
            int half;
            diff = OV_U16(OV_U16_AT(tentacle, 78) - OV_U16_AT(tentacle, 76));
            side = 0;
            if (diff >= 32768) {
                diff = OV_U16(65536 - diff);
                side = 1;
            }
            if (OV_S32_AT(tentacle, 88) != side)
                OV_U16_AT(tentacle, 82) = 0;
            OV_S32_AT(tentacle, 88) = side;
            if (OV_U16_AT(tentacle, 82) < 182)
                OV_U16_AT(tentacle, 82) += 6;
            step = OV_U16_AT(tentacle, 82);
            half = OV_S32(OV_U32(OV_U16_AT(tentacle, 86)) >> 1);
            if (half < OV_S32(diff) + OV_S32(step)) {
                step = OV_U16(half - diff);
                OV_U16_AT(tentacle, 82) = 0;
            }
            if (side)
                OV_U16_AT(tentacle, 76) += step;
            else
                OV_U16_AT(tentacle, 76) -= step;
        }
        BossOctoDiablo_TentacleSelectTarget(tentacle);
    }
    return aligned;
}
