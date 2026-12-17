// FUN_overlay_19__021983d4 - readable. matched: src/ov019/FUN_overlay_19__021983d4.c
/* Consume Dark Falz even-crystal spawn trigger flag bit 0 and return its prior state. */
#define OV_SELF_021983D4
#include "psz_ov019.h"

int BossDarkFalz_ConsumeEvenCrystalFlag(unsigned int *actor_words)
{
    int had_flag = (actor_words[53] & 1) != 0;
    actor_words[53] &= ~1U;
    return had_flag;
}
