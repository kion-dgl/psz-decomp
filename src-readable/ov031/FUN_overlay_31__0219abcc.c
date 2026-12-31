// FUN_overlay_31__0219abcc - readable. matched: src/ov031/FUN_overlay_31__0219abcc.c
/* Enter Mother Core death state: disable hits, play death anim, notify HUD and blades. */
#define OV_SELF_0219ABCC
#include "psz_ov031.h"

void BossMother_CoreDeathEnter(BossMotherTimedState *state)
{
    void *core = state->actor;
    void **hud_mgr, *pool;
    int count, idx;

    G9EnemyPart_SetHitFlag(core, 0, 0);
    StageEvent_StartTrack(core, 0, 5, BOSS_MOTHER_FX_ONE, 0);
    hud_mgr = g_BossMother_HudMgr;
    if (hud_mgr && hud_mgr[22]) {
        void *hud_child = hud_mgr[22];
        OV031_VCALL22_EVENT(hud_child, 9);
    }
    pool = OV031_ACTION_POOL();
    count = ActionEntryPool_CountByKey(pool, 1);
    for (idx = 0; idx < count; idx++) {
        unsigned int *record = NetRecordTable_FindNthByKey(pool, 1, idx);
        if (record)
            CombatActor_NotifyHitV5(record[0]);
    }
    state->timer = 0;
}
