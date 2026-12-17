// FUN_overlay_22__0219f568 - readable. matched: src/ov022/FUN_overlay_22__0219f568.c
/* Allocate and initialize the 20-slot BossMech projectile manager singleton. */
#define OV_SELF_0219F568
#include "psz_ov022.h"

void *BossMech_ProjMgrCreate(void *unused_receiver)
{
    void *p=g_BossMech_ProjMgrSingleton;
    if(!p) {
        p=psz_new(84);
        if(p)p=BossMech_ProjMgrCtor(p);
        g_BossMech_ProjMgrSingleton=p;
    }
    return p;
}
