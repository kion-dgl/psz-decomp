// FUN_overlay_5__0211e7b0 - readable. matched: src/ov005/FUN_overlay_5__0211e7b0.c
/* Tick each boot-logo screen track whenever its screen fade is idle. */
#include "psz_ov_boot.h"

void BootLogos_Update(void *logos)
{
    if (OvBoot_IsFadeIdle(1))
        BootLogos_UpdateMainTrack(logos);
    if (OvBoot_IsFadeIdle(2))
        BootLogos_UpdateSubTrack(logos);
}
