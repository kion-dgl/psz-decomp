// FUN_overlay_19__021982bc - readable. matched: src/ov019/FUN_overlay_19__021982bc.c
/* Consume the three swoop trail animation trigger bits (7, 12, 9) and report if any were set. */
#define OV_SELF_021982BC
#include "psz_ov019.h"

int BossDarkFalz_ConsumeSwoopTrailFlags(OvVu32 *actor_words)
{
    int triggered = 0;

    triggered |= (actor_words[53] & 128) != 0;
    actor_words[53] &= ~128U;
    triggered |= (actor_words[53] & 4096) != 0;
    actor_words[53] &= ~4096U;
    triggered |= (actor_words[53] & 512) != 0;
    actor_words[53] &= ~512U;
    return triggered;
}
