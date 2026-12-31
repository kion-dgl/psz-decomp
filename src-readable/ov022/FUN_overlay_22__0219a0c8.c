// FUN_overlay_22__0219a0c8 - readable. matched: src/ov022/FUN_overlay_22__0219a0c8.c
/* Set or clear guard flags across all parts in this sub-actor's descriptor. */
#define OV_SELF_0219A0C8
#include "psz_ov022.h"

void BossMech_SubSetGuardFlags(unsigned int *p,int flag)
{
    unsigned int *descriptor=OV_PTR(unsigned int *, p[3]);
    if(descriptor[2]) {
        int i;
        for(i=0;i<((int *)p[3])[1];i++)G9EnemyPart_SetGuardFlag(OV_VPTR(p[1]),((int *)(OV_PTR(unsigned int *, p[3]))[2])[i],flag);
    }
}
