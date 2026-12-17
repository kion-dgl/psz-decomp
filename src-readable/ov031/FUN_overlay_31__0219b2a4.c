// FUN_overlay_31__0219b2a4 - readable. matched: src/ov031/FUN_overlay_31__0219b2a4.c
/* Trigger phase-2 rage: block center cells, notify HUD event 8, and enrage all blades. */
#define OV_SELF_0219B2A4
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_CoreTriggerRage(BossMotherCoreActor *core)
{
    if (OV031_CPP_BOOL_Z(OV031_BOOL_NEZ(core->phase_flags & 1))) {
        void **hud_mgr;
        core->phase_flags |= 1;
        BossMother_CoreBlockCenterCells(core);
        hud_mgr = g_BossMother_HudMgr;
        if (hud_mgr && hud_mgr[23]) {
            void *hud_child = hud_mgr[23];
            OV031_VCALL21_EVENT(hud_child, 8);
        }
        int idx, count;
        void *pool = OV031_ACTION_POOL();
        count = ActionEntryPool_CountByKey(pool, 1);
        for (idx = 0; idx < count; idx++) {
            unsigned int *record = NetRecordTable_FindNthByKey(pool, 1, idx);
            if (record)
                record[3] = 3;
        }
    }
}
#ifdef __cplusplus
}
#endif
