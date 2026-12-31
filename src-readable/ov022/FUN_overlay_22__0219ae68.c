// FUN_overlay_22__0219ae68 - readable. matched: src/ov022/FUN_overlay_22__0219ae68.c
/* Spawn a field prop/effect handle at a given world position and return its handle. */
#define OV_SELF_0219AE68
#include "psz_ov022.h"

int BossMech_SubSpawnEffect(void **p,int id,int mode,const BossMechVec3 *v)
{
    int fx_handle=FieldPropMgr_SpawnActor(p[1],id,mode,0);
    if(fx_handle!=g_InvalidPropHandle) {
        char *r=HandleTable_ResolveObject(p[1],fx_handle);
        if(r)*(BossMechVec3 *)(r+92)=*v;
    }
    return fx_handle;
}
