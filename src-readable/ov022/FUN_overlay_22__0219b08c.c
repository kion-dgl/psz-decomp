// FUN_overlay_22__0219b08c - readable. matched: src/ov022/FUN_overlay_22__0219b08c.c
/* Allocate and construct the Mobius sub-actor with static 4-part metadata. */
#define OV_SELF_0219B08C
#include "psz_ov022.h"

void * BossMech_MobiusCreate(void *owner,void *data)
{
    void *p;
    int flags=*g_BossMech_MobiusInitFlags;
    if(!(flags&1)) {
        g_BossMech_MobiusStaticData[21]=1;
        g_BossMech_MobiusStaticData[22]=4;
        g_BossMech_MobiusStaticData[23]=((unsigned int)g_BossMech_MobiusPartIndices);
        g_BossMech_MobiusStaticData[24]=0;
        *g_BossMech_MobiusInitFlags=flags|1;
    }
    p=psz_new(112);
    if(p)p=BossMech_MobiusCtor(p,owner,data,g_BossMech_MobiusPartDesc);
    return p;
}
