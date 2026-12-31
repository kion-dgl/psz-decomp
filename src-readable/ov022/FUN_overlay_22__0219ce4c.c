// FUN_overlay_22__0219ce4c - readable. matched: src/ov022/FUN_overlay_22__0219ce4c.c
/* Spawn a ground hazard ring effect in slot 0 or 1 at the given world position. */
#define OV_SELF_0219CE4C
#include "psz_ov022.h"

int BossMech_ChaosSpawnRingSlot(unsigned char *p, int index, const BossMechVec3 *position, int state) {
    if (index >= 0 && index < 2) {
        unsigned char *slot;
        BossMech_ChaosClearRingSlot(p, index);
        slot = p + 116 + index * 20;
        *(int *)slot = state;
        *(int *)(slot + 4) = BossMech_SubSpawnEffect(p, 17, 1, position);
        *(BossMechVec3 *)(slot + 8) = *position;
        return 1;
    }
    return 0;
}
