// FUN_overlay_22__02198908 - readable. matched: src/ov022/FUN_overlay_22__02198908.c
/* Arm each newly stepped-on arena floor-grid cell into pending trap mode. */
#define OV_SELF_02198908
#include "psz_ov022.h"

void BossMech_CoreArmSteppedCells(unsigned char *p,signed char *flags)
{
    int i;
    if(*OV_PTR(signed char *, (p+308))==1)for(i=0;i<9;i++)if(flags[i]&&BOSSMECH_S32_IDX(p, 92, 24 * i)!=2) {
        BossMech_CoreClearGridSlot(p,i);
        BossMech_CoreArmGridSlot(p,i,2,0);
    }
}
