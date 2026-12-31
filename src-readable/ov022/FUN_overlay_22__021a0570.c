// FUN_overlay_22__021a0570 - readable. matched: src/ov022/FUN_overlay_22__021a0570.c
/* Read the shared split/combine anchor XZ coordinates and yaw from the controller. */
#define OV_SELF_021A0570
#include "psz_ov022.h"

unsigned int BossMech_CtrlGetAnchor(char *p,unsigned int *a,unsigned int *b,unsigned short *c)
{
    unsigned int value;
    *a=*OV_PTR(unsigned int *, (p+ 84));
    *b=*OV_PTR(unsigned int *, (p+ 88));
    value=*OV_PTR(unsigned short *, (p+ 92));
    *c=value;
    return value;
}
