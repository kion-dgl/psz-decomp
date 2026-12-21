// FUN_overlay_22__021a0584 - readable. matched: src/ov022/FUN_overlay_22__021a0584.c
/* Return the integer arena tile radius (10 for Chaos&Mobius, 13 for Humilias). */
#define OV_SELF_021A0584
#include "psz_ov022.h"

int BossMech_CtrlGetArenaTileRadius(void **p)
{
    int result = 0;
    void *child = p[1];
    int value = -1;
    if (child) value = ***OV_PTR(signed char ***, (OV_OFF_PTR(child, 20)));
    switch (value) {
        case 63:
        result = 10;
        break;
        case 65:
        result = 13;
        break;
    }
    return result;
}
