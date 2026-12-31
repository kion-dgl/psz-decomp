// FUN_overlay_22__0219f788 - readable. matched: src/ov022/FUN_overlay_22__0219f788.c
/* Restore the base projectile vtable and unregister it for derived destructors. */
#define OV_SELF_0219F788
#include "psz_ov022.h"

void *BossMech_ProjBaseRelease(void **self)
{
    self[0]=OV_VPTR(((unsigned int)g_BossMech_ProjBaseVtable));
    if(g_BossMech_ProjMgrSingleton) BossMech_ProjMgrUnregister(g_BossMech_ProjMgrSingleton,self[5]);
    return self;
}
