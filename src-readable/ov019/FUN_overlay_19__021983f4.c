// FUN_overlay_19__021983f4 - readable. matched: src/ov019/FUN_overlay_19__021983f4.c
/* Consume Dark Falz odd-crystal spawn trigger flag bit 1 and return its prior state. */
#define OV_SELF_021983F4
#include "psz_ov019.h"

int BossDarkFalz_ConsumeOddCrystalFlag(OvVu32 *actor_words)
{
    int had_flag = (actor_words[53] & 2) != 0;
    actor_words[53] &= ~2U;
    return had_flag;
}
