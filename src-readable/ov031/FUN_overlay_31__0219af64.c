// FUN_overlay_31__0219af64 - readable. matched: src/ov031/FUN_overlay_31__0219af64.c
/* Construct Mother Trinity / Heaven's Mother core actor, embedded grid, and HUD event. */
#define OV_SELF_0219AF64
#include "psz_ov031.h"

BossMotherCoreActor *BossMother_CoreCtor(BossMotherCoreActor *core, int actor_id, int res_id)
{
    void **hud_mgr;

    EnemyActor_Ctor(core, actor_id, res_id);
    core->vtable = g_BossMother_CoreVtable;
    core->phase_flags = 0;
    BossMother_GridCtor(&core->grid);
    core->combo_id = 6;
    core->barrier_handle = BOSS_MOTHER_HANDLE_NONE;
    G9EnemyPart_SetHitFlag(core, 0, 0);
    G9EnemyPart_SetHitFlag(core, 1, 0);
    G9EnemyPart_SetHitFlag(core, 2, 0);
    G9EnemyPart_SetHitFlag(core, 3, 0);
    G9EnemyPart_SetHitFlag(core, 4, 0);
    G9EnemyPart_SetHitFlag(core, 5, 0);
    core->lock_kind = 128;
    hud_mgr = g_BossMother_HudMgr;
    if (hud_mgr) {
        void *hud_child = hud_mgr[23];
        if (hud_child)
            OV031_VCALL21_EVENT(hud_child, 7);
    }
    return core;
}
