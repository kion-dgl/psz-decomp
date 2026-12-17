// FUN_overlay_22__0219f760 - readable. matched: src/ov022/FUN_overlay_22__0219f760.c
/* Unregister the base boss projectile and free its memory. */
#define OV_SELF_0219F760
#include "psz_ov022.h"

void *BossMech_ProjBaseDeletingDtor(unsigned int *p)
{
    void *registry;
    p[0]=((unsigned int)g_BossMech_ProjBaseVtable);
    registry=g_BossMech_ProjMgrSingleton;
    if(registry)BossMech_ProjMgrUnregister(registry,p[5]);
    psz_delete(p);
    return p;
}
