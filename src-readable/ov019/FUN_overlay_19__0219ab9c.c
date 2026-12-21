// FUN_overlay_19__0219ab9c - readable. matched: src/ov019/FUN_overlay_19__0219ab9c.c
/* Arm a ready perimeter crystal to fire its cross-arena beam after the specified delay. */
#define OV_SELF_0219AB9C
#include "psz_ov019.h"

void *BossDarkFalz_CrystalTriggerFire(unsigned int *crystal, unsigned int actor_unused, unsigned int delay_fx)
{
    if (crystal[9] == 1) {
        crystal[8] = 0;
        crystal[19] = delay_fx;
        crystal[9] = 2;
    }
    return crystal;
}
