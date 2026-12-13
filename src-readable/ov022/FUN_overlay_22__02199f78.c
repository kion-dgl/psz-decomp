// FUN_overlay_22__02199f78 - readable. matched: src/ov022/FUN_overlay_22__02199f78.c
/* Pack four signed command bytes into a 4-byte sub-actor state command buffer. */
#define OV_SELF_02199F78
#include "psz_ov022.h"

void *BossMech_PackCmd4(signed char *p,signed char a,signed char b,signed char c,signed char d)
{
    p[0]=a;
    p[1]=b;
    p[2]=c;
    p[3]=d;
    return p;
}
