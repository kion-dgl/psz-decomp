// FUN_overlay_19__02198360 - readable. matched: src/ov019/FUN_overlay_19__02198360.c
/* Consume Dark Falz burst-effect trigger flag bit 4 and return its prior state. */
#define OV_SELF_02198360
#include "psz_ov019.h"

int BossDarkFalz_ConsumeBurstFxFlag(OvVu32 *actor_words)
{
    int had_flag = (actor_words[53] & 16) != 0;
    actor_words[53] &= ~16U;
    return had_flag;
}
