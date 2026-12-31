// FUN_overlay_22__021a0438 - readable. matched: src/ov022/FUN_overlay_22__021a0438.c
/* Request a transition from the combined Humilias phase into the split phase. */
#define OV_SELF_021A0438
#include "psz_ov022.h"

int BossMech_CtrlRequestSplit(unsigned int *p)
{
    if(p[2] && p[2]==p[27]) {
        p[18]=1;
        return 1;
    }
    return 0;
}
