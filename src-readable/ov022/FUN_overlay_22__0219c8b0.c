// FUN_overlay_22__0219c8b0 - readable. matched: src/ov022/FUN_overlay_22__0219c8b0.c
/* Allocate and construct the Chaos sub-actor with static 3-part metadata. */
#define OV_SELF_0219C8B0
#include "psz_ov022.h"

void * BossMech_ChaosCreate(void *owner,void *data)
{
    void *p;
    int flags=*(int *)g_BossMech_ChaosInitFlags;
    if(!(flags&1)) {
        ((int *)g_BossMech_ChaosStaticData)[5]=0;
        ((int *)g_BossMech_ChaosStaticData)[6]=3;
        ((int *)g_BossMech_ChaosStaticData)[7]=((unsigned int)g_BossMech_ChaosPartIndices);
        ((int *)g_BossMech_ChaosStaticData)[8]=0;
        *(int *)g_BossMech_ChaosInitFlags=flags|1;
    }
    p=psz_new(228);
    if(p)p=BossMech_ChaosCtor(p,owner,data,OV_VPTR(g_BossMech_ChaosPartDesc));
    return p;
}
