// FUN_overlay_6__0211eab8 - readable. matched: src/ov006/FUN_overlay_6__0211eab8.c
/* Activate the credits roll, reset all nine lines, and space their initial vertical positions. */
#define OV_SELF_0211EAB8
#include "psz_ov006.h"

void EndingCredits_RollStart(EndingCreditsRollLayout *roll)
{
    int line_idx;
    float y_rounded;

    roll->active = 1;
    roll->cur_line = 0;
    roll->elapsed = 0;
    roll->default_speed = OV006_DEFAULT_SCROLL_SPEED;
    for (line_idx = 0; line_idx < OV006_LINE_COUNT; line_idx++) {
        EndingCredits_LineReset(&roll->lines[line_idx]);
        if (24 * (line_idx + 1) > 0)
            y_rounded = 0.5f + OV_FLOAT(98304 * (line_idx + 1));
        else
            y_rounded = OV_FLOAT(98304 * (line_idx + 1)) - 0.5f;
        roll->lines[line_idx].pos_y = OV_INT(y_rounded) - 81920;
        roll->lines[line_idx].scroll_speed = roll->default_speed;
    }
}
