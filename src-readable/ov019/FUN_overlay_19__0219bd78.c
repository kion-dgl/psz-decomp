// FUN_overlay_19__0219bd78 - readable. matched: src/ov019/FUN_overlay_19__0219bd78.c
/* Trigger up to two pairs of ready perimeter crystals in staggered waves to fire cross-arena beams. */
#define OV_SELF_0219BD78
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void BossDarkFalz_CrystalLaserTriggerPairs(void **state)
{
    void *actor = state[1];
    BossDarkFalzCrystalPairs pair_tbl = g_BossDarkFalz_CrystalPairTable;
    int fired_waves = 0;
    int pair_idx;

    for (pair_idx = 0; pair_idx < 4; pair_idx++) {
        int delay_fx = fired_waves * (50 << 12) + 20;
        BossDarkFalzCrystalTriggerIf *first = OV_PTR(BossDarkFalzCrystalTriggerIf *,
            BossDarkFalz_FindCrystalBySlot(actor, pair_tbl.slot_ids[pair_idx][0]));
        BossDarkFalzCrystalTriggerIf *second;
        if (first)
            first->triggerFire(actor, delay_fx);
        second = OV_PTR(BossDarkFalzCrystalTriggerIf *,
            BossDarkFalz_FindCrystalBySlot(actor, pair_tbl.slot_ids[pair_idx][1]));
        if (second)
            second->triggerFire(actor, delay_fx);
        if (first || second)
            fired_waves++;
        if (fired_waves >= 2)
            break;
    }
}
}
#endif
