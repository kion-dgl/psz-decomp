// FUN_overlay_31__0219b724 - readable. matched: src/ov031/FUN_overlay_31__0219b724.c
/* Collect all active Blade actors from the shared action pool into slots 0..2. */
#define OV_SELF_0219B724
#include "psz_ov031.h"

void BossMother_CoreCollectBlades(void *core, unsigned char **out_blades)
{
    int idx;
    int count;
    char *pool;

    for (idx = 0; idx < BOSS_MOTHER_BLADE_COUNT; idx++)
        out_blades[idx] = 0;
    pool = g_BossMother_ActionMgr + 116;
    count = ActionEntryPool_CountByKey(pool, 1);
    for (idx = 0; idx < count; idx++) {
        int *record = OV_PTR(int *, NetRecordTable_FindNthByKey(pool, 1, idx));
        if (record) {
            int actor_id = record[0];
            if (FieldActorId_IsValid(actor_id)) {
                unsigned char *blade = FieldActorSlot_GetActor(FieldActorMgr_FindSlot(g_BossMother_FieldActorMgr, actor_id));
                out_blades[OV_S32_AT(blade, 216)] = blade;
            }
        }
    }
}
