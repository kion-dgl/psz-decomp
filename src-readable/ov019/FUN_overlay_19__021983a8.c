// FUN_overlay_19__021983a8 - readable. matched: src/ov019/FUN_overlay_19__021983a8.c
/* Consume Dark Falz laser-fire trigger flag bit 13 and return its prior state. */
#define OV_SELF_021983A8
#include "psz_ov019.h"

int BossDarkFalz_ConsumeLaserFireFlag(OvVu32 *actor_words)
{
    int had_flag = (actor_words[53] & 0x2000) != 0;
    actor_words[53] &= 0xffffdfff;
    return had_flag;
}
