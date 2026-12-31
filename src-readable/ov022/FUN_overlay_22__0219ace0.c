// FUN_overlay_22__0219ace0 - readable. matched: src/ov022/FUN_overlay_22__0219ace0.c
/* Allocate an attack collider slot for this sub-actor if none is currently held. */
#define OV_SELF_0219ACE0
#include "psz_ov022.h"

int BossMech_SubAllocCollider(unsigned int *p,unsigned int a,unsigned int b)
{
    if(p[21]==g_InvalidColliderSlot) {
        p[21]=EffectPool_AllocSlot(OV_VPTR(p[1]),a,0,b);
        return 1;
    }
    return 0;
}
