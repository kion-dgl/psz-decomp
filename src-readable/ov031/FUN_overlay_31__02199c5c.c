// FUN_overlay_31__02199c5c - readable. matched: src/ov031/FUN_overlay_31__02199c5c.c
/* Poll the shared action pool for a phase-2 rage trigger and shatter the orb if set. */
#define OV_SELF_02199C5C
#include "psz_ov031.h"

void BossMother_BladeSyncRageState(BossMotherBladeActor *blade)
{
    int *record = NetRecordTable_FindByPair(OV031_ACTION_POOL(), blade->actor_id, 1);

    if (record) {
        int *cmd_slot = &record[3];
        if (*cmd_slot && *cmd_slot == 3) {
            blade->phase_flags |= 1;
            BossMother_OrbPartDestroy(&blade->orb);
            ColliderList_SetSlotActive(blade, blade->hit_group, 0);
            *cmd_slot = 0;
        }
    }
}
