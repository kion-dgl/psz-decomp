// FUN_overlay_19__0219807c - readable. matched: src/ov019/FUN_overlay_19__0219807c.c
/* Deleting destructor for the Dark Falz boss actor. */
#define OV_SELF_0219807C
#include "psz_ov019.h"

void *BossDarkFalz_DeletingDtor(void *actor)
{
    int *cam_mgr;

    OV_U32_AT(actor, 0) = OV_U32(g_BossDarkFalz_ActorVtable);
    BossDarkFalz_ReleaseAllSubObjs(actor);
    EnemyPoolMgr_UnlockPartyActors(g_BossDarkFalz_EnemyPoolMgr);
    cam_mgr = OV_PTR(int *, g_BossDarkFalz_CameraMgr);
    if (cam_mgr) {
        void *cam_slot = OV_VPTR(cam_mgr[23]);
        if (cam_slot)
            DF_VCALL_INT(cam_slot, 21, 0);
    }
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
