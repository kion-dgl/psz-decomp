// FUN_overlay_22__0219ed94 - readable. matched: src/ov022/FUN_overlay_22__0219ed94.c
/* Store two byte parameters into a 2-byte Chaos command payload. */
#define OV_SELF_0219ED94
#include "psz_ov022.h"

void BossMech_ChaosPackPair(unsigned char *p,int a,int b)
{
    p[0]=a;
    p[1]=b;
}
