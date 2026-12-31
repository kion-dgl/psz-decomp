// FUN_overlay_22__0219f7ac - readable. matched: src/ov022/FUN_overlay_22__0219f7ac.c
/* Allocate, construct, and activate a heavy orb boss projectile. */
#define OV_SELF_0219F7AC
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_OrbProjSpawn(void *payload,const void *config)
{
    void *manager;
    BossMechProjVtbl *object;
    if(!payload)return -1;
    manager=g_BossMech_ProjMgrSingleton;
    if(!manager)return -1;
    if(!BossMech_ProjMgrHasFreeSlot(manager))return -1;
    object=(BossMechProjVtbl *)psz_new(92);
    if(object)object=(BossMechProjVtbl *)BossMech_OrbProjCtor(object,config);
    if(!object)return -1;
    object->invoke1(payload);
    return ((int *)object)[5];
}

#ifdef __cplusplus
}
#endif
