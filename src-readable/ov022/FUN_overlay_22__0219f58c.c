// FUN_overlay_22__0219f58c - readable. matched: src/ov022/FUN_overlay_22__0219f58c.c
/* Despawn all active boss projectiles and free the projectile manager singleton. */
#define OV_SELF_0219F58C
#include "psz_ov022.h"

void BossMech_ProjMgrDestroy(void *self)
{
    int i;
    int **p;
    if(g_BossMech_ProjMgrSingleton) {
        for(i=0;i<20;i++) {
            int *entry=(g_BossMech_ProjMgrSingleton)[i];
            if(entry)BossMech_ProjMgrDespawn(self,entry[5]);
        }
        p=g_BossMech_ProjMgrSingleton;
        if(p) {
            if(p)psz_delete(p);
            g_BossMech_ProjMgrSingleton=0;
        }
    }
}
