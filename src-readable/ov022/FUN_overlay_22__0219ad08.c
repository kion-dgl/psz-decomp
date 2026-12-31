// FUN_overlay_22__0219ad08 - readable. matched: src/ov022/FUN_overlay_22__0219ad08.c
/* Update the XZ offset of this sub-actor's active attack collider slot. */
#define OV_SELF_0219AD08
#include "psz_ov022.h"

int BossMech_SubSetColliderXZ(unsigned int *p,unsigned int a,unsigned int b)
{
    if(p[21]!=g_InvalidColliderSlot) {
        ColliderPool_SetSlotXZ(OV_VPTR(p[1]),p[21],a,b);
        return 1;
    }
    return 0;
}
