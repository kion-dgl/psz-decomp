// FUN_overlay_6__0211eb40 - readable. matched: src/ov006/FUN_overlay_6__0211eb40.c
/* Store a new default scroll speed on the credits roll and apply it to all nine lines. */
#define OV_SELF_0211EB40
#include "psz_ov006.h"

void EndingCredits_RollSetSpeed(unsigned int *roll_words, unsigned int scroll_speed)
{
    int line_idx;

    roll_words[651] = scroll_speed;
    for (line_idx = 0; line_idx < OV006_LINE_COUNT; line_idx++)
        OV_PTR(EndingCreditsRollSpeedSlot *, roll_words)[line_idx].scroll_speed = roll_words[651];
}
