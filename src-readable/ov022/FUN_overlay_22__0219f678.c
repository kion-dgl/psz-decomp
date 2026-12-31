// FUN_overlay_22__0219f678 - readable. matched: src/ov022/FUN_overlay_22__0219f678.c
/* Return 1 if the 20-slot boss projectile manager has an empty slot. */
#define OV_SELF_0219F678
#include "psz_ov022.h"

int BossMech_ProjMgrHasFreeSlot(unsigned int *p)
{
    int i;
    for(i=0;i<20;i++)if(!p[i])return 1;
    return 0;
}
