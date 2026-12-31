// FUN_overlay_22__0219a070 - readable. matched: src/ov022/FUN_overlay_22__0219a070.c
/* Set or clear hit flags across all model part indices in this sub-actor's descriptor. */
#define OV_SELF_0219A070
#include "psz_ov022.h"

void BossMech_SubSetHitFlags(unsigned int *p,int flag)
{
    unsigned int *descriptor=OV_PTR(unsigned int *, p[3]);
    if(descriptor[2]) {
        int i;
        for(i=0;i<((int *)p[3])[1];i++)G9EnemyPart_SetHitFlag(OV_VPTR(p[1]),((int *)(OV_PTR(unsigned int *, p[3]))[2])[i],flag);
    }
}
