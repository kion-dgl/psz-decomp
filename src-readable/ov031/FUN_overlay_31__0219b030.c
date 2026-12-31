// FUN_overlay_31__0219b030 - readable. matched: src/ov031/FUN_overlay_31__0219b030.c
/* Deleting destructor for the Mother Core actor. */
#define OV_SELF_0219B030
#include "psz_ov031.h"

void *BossMother_CoreDelDtor(BossMotherCoreActor *core)
{
    void *col_mgr;

    core->vtable = g_BossMother_CoreVtable;
    col_mgr = G8ColMgr_GetInstance();
    if (col_mgr) {
        G9TriggerMgr_RemoveBox(col_mgr, core->barrier_handle);
        core->barrier_handle = BOSS_MOTHER_HANDLE_NONE;
    }
    BossMother_GridDtor(&core->grid);
    StageActor_BaseDtorV5(core);
    psz_delete(core);
    return core;
}
