// FUN_overlay_22__0219894c - readable. matched: src/ov022/FUN_overlay_22__0219894c.c
/* Detonate armed arena floor-grid cells in unison and clear the active trap flag. */
#define OV_SELF_0219894C
#include "psz_ov022.h"

void BossMech_CoreDetonateGridCells(unsigned char *p,signed char *states)
{
    int i;
    if(*OV_PTR(signed char *, (p+308))==1) {
        BossMech_SubPlayCueAtPlayer(p,22);
        for(i=0;i<9;i++)if(states[i]==3) {
            BossMech_CoreClearGridSlot(p,i);
            BossMech_CoreArmGridSlot(p,i,states[i],0);
        }
        p[308]=0;
    }
}
