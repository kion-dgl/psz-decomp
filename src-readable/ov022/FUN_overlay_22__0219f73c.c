// FUN_overlay_22__0219f73c - readable. matched: src/ov022/FUN_overlay_22__0219f73c.c
/* Unregister the base boss projectile from the projectile manager. */
#define OV_SELF_0219F73C
#include "psz_ov022.h"

void *BossMech_ProjBaseDtor(unsigned int *p)
{
    void *registry;
    p[0]=((unsigned int)g_BossMech_ProjBaseVtable);
    registry=g_BossMech_ProjMgrSingleton;
    if(registry)BossMech_ProjMgrUnregister(registry,p[5]);
    return p;
}
