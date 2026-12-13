// FUN_overlay_22__0219f6b8 - readable. matched: src/ov022/FUN_overlay_22__0219f6b8.c
/* Zero all 20 projectile slots and the generation counter in the projectile manager. */
#define OV_SELF_0219F6B8
#include "psz_ov022.h"

void *BossMech_ProjMgrCtor(unsigned int *p)
{
    int i;
    p[20]=0;
    for(i=0;i<20;i++) p[i]=0;
    return p;
}
