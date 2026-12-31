// FUN_overlay_22__02197fe8 - readable. matched: src/ov022/FUN_overlay_22__02197fe8.c
/* Initialize an 8-byte Humilias core state command packet with default sentinel fields. */
#define OV_SELF_02197FE8
#include "psz_ov022.h"

void *BossMech_CoreCmdInit(signed char *p)
{
    p[0]=0;
    p[1]=-1;
    p[2]=0;
    p[3]=0;
    p[4]=0;
    p[5]=0;
    p[6]=0;
    p[7]=0;
    return p;
}
