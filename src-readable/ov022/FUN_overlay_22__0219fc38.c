// FUN_overlay_22__0219fc38 - readable. matched: src/ov022/FUN_overlay_22__0219fc38.c
/* Allocate, construct, and activate a bolt boss projectile. */
#define OV_SELF_0219FC38
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_BoltProjSpawn(void *payload,const void *config)
{
    void *manager;
    int *object;
    if(!payload)return -1;
    manager=g_BossMech_ProjMgrSingleton;
    if(!manager)return -1;
    if(!BossMech_ProjMgrHasFreeSlot(manager))return -1;
    object=(int *)psz_new(96);
    if(object)object=(int *)BossMech_BoltProjCtor(object,config);
    if(!object)return -1;
    ((BossMechProjVtbl *)object)->invoke1(payload);
    return object[5];
}

#ifdef __cplusplus
}
#endif
