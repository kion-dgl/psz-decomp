// FUN_overlay_22__0219f6cc - readable. matched: src/ov022/FUN_overlay_22__0219f6cc.c
/* Despawn and deleting-destroy a boss projectile by its generation handle. */
#define OV_SELF_0219F6CC
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ProjMgrDespawn(void *payload,unsigned handle)
{
    void *manager=g_BossMech_ProjMgrSingleton;
    if(manager) {
        void *object=BossMech_ProjMgrResolve(manager,handle);
        if(object) {
            ((BossMechProjVtbl *)object)->invoke2(payload);
            if(object)
                if(object)((BossMechProjVtbl *)object)->invoke4();
        }
    }
}

#ifdef __cplusplus
}
#endif
