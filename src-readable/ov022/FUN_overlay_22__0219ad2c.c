// FUN_overlay_22__0219ad2c - readable. matched: src/ov022/FUN_overlay_22__0219ad2c.c
/* Release this sub-actor's active attack collider slot if allocated. */
#define OV_SELF_0219AD2C
#include "psz_ov022.h"

void BossMech_SubReleaseCollider(unsigned int *p)
{
    unsigned int empty=g_InvalidColliderSlot;
    if(p[21]!=empty) {
        ColliderPool_ReleaseSlot(OV_VPTR(p[1]),p[21]);
        p[21]=empty;
    }
}
