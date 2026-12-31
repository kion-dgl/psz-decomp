// FUN_overlay_22__0219a09c - readable. matched: src/ov022/FUN_overlay_22__0219a09c.c
/* Enable or disable collider slots across all parts in this sub-actor's descriptor. */
#define OV_SELF_0219A09C
#include "psz_ov022.h"

void BossMech_SubSetCollidersActive(unsigned int *p,int flag)
{
    unsigned int *descriptor=OV_PTR(unsigned int *, p[3]);
    if(descriptor[2]) {
        int i;
        for(i=0;i<((int *)p[3])[1];i++)ColliderList_SetSlotActive(OV_VPTR(p[1]),((int *)(OV_PTR(unsigned int *, p[3]))[2])[i],flag);
    }
}
