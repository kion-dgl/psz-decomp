// FUN_overlay_29__02198614 - readable. matched: src/ov029/FUN_overlay_29__02198614.c
/* Enter Finjer idle state: broadcast leader formation command or pick solo follow-up. */
#define OV_SELF_02198614
#include "psz_ov029.h"

void EnemyArca_FinjerIdleEnter(EnemyArcaTimedState *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_ARCA_FX_ONE, 0);
    if (EnemyArca_FinjerIsActiveLeader(state) == 1) {
        void *registry = OV_OFF_PTR(g_EnemyArca_FieldStateMgr, 116);
        int follower_count = ActionEntryPool_CountByKey(registry, 1);
        int slot_idx;
        if (FieldRand_Mod(4u) < 2u) {
            for (slot_idx = 0; slot_idx < follower_count; slot_idx++) {
                EnemyArcaNetRecord *rec = OV_PTR(EnemyArcaNetRecord *, NetRecordTable_FindNthByKey(registry, 1, slot_idx));
                if (rec)
                    rec->payload = 1;
            }
            state->timer = 3;
        } else {
            for (slot_idx = 0; slot_idx < follower_count; slot_idx++) {
                EnemyArcaNetRecord *rec = OV_PTR(EnemyArcaNetRecord *, NetRecordTable_FindNthByKey(registry, 1, slot_idx));
                if (rec)
                    rec->payload = 2;
            }
            state->timer = 1;
        }
        state->extra = (FieldRand_Mod(21u) + 10u) << 12;
    } else {
        state->timer = FieldRand_Mod(10u) < 5u ? 1 : 3;
        state->extra = (FieldRand_Mod(41u) + 30u) << 12;
    }
}
