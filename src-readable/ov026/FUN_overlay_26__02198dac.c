// FUN_overlay_26__02198dac - readable. matched: src/ov026/FUN_overlay_26__02198dac.c
/* Test Reyhound animation event bit 0 flag bit (mask 1u). */
#define OV_SELF_02198DAC
#include "psz_ov026.h"

int EnemyRioh_ReyhoundHasEventBit0(EnemyRiohWolfActor *actor)
{
    if (actor->anim_event_flags & 1u)
        return 1;
    return 0;
}
