// FUN_overlay_19__0219833c - readable. matched: src/ov019/FUN_overlay_19__0219833c.c
/* Consume Dark Falz meteor volley trigger flag bit 2 and return its prior state. */
#define OV_SELF_0219833C
#include "psz_ov019.h"

int BossDarkFalz_ConsumeMeteorFlag(OvVu32 *actor_words)
{
    int had_flag = (actor_words[53] & 4) != 0;
    actor_words[53] &= ~4U;
    return had_flag;
}
