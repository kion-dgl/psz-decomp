// FUN_overlay_19__02198384 - readable. matched: src/ov019/FUN_overlay_19__02198384.c
/* Consume Dark Falz orbit-orb spawn trigger flag bit 3 and return its prior state. */
#define OV_SELF_02198384
#include "psz_ov019.h"

int BossDarkFalz_ConsumeOrbitOrbFlag(OvVu32 *actor_words)
{
    int had_flag = (actor_words[53] & 8) != 0;
    actor_words[53] &= ~8U;
    return had_flag;
}
