// FUN_overlay_19__021988f8 - readable. matched: src/ov019/FUN_overlay_19__021988f8.c
/* Return 1 if any of Dark Falz's three audio trigger animation flag bits (5, 14, 15) is set. */
#define OV_SELF_021988F8
#include "psz_ov019.h"

int BossDarkFalz_HasAudioTriggerFlag(unsigned int *actor_words)
{
    unsigned int flags = actor_words[53];

    if (flags & 0x20)
        return 1;
    if (flags & 0x4000)
        return 1;
    if (flags & 0x8000)
        return 1;
    return 0;
}
