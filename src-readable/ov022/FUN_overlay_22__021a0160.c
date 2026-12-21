// FUN_overlay_22__021a0160 - readable. matched: src/ov022/FUN_overlay_22__021a0160.c
/* Copy 6 bytes of difficulty-indexed boss tuning parameters. */
#define OV_SELF_021A0160
#include "psz_ov022.h"

void *BossMech_CtrlCopyParams6(signed char *p,const signed char *in)
{
    p[0]=in[0];
    p[1]=in[1];
    p[2]=in[2];
    p[3]=in[3];
    p[4]=in[4];
    p[5]=in[5];
    return p;
}
