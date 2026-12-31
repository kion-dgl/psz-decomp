// FUN_overlay_21__021993ec - readable. matched: src/ov021/FUN_overlay_21__021993ec.c
/* Step Octo Diablo's yaw back toward zero heading by the given angular step. */
#define OV_SELF_021993EC
#include "psz_ov021.h"

int BossOctoDiablo_ReturnYawToZero(char *p, unsigned int step) {
    int reached = 0;
    unsigned int distance = OV_U16_AT(p, 0x10a);
    int negative = 0;
    if (distance >= 0x8000) {
        distance = (unsigned short)(0x10000 - distance);
        negative = 1;
    }
    if (distance < step) {
        step = distance;
        reached = 1;
    }
    if (negative) OV_U16_AT(p, 0x10a) += step;
    else OV_U16_AT(p, 0x10a) -= step;
    return reached;
}
