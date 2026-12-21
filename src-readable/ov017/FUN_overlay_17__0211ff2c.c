// FUN_overlay_17__0211ff2c - readable. matched: src/ov017/FUN_overlay_17__0211ff2c.c
/* Configure a linear scroll on the active event picture along axis by delta over frames. */
#define OV_SELF_0211FF2C
#include "psz_ov017.h"

void StoryBg_StartEventScroll(int *bg_ctrl, int scroll_axis, int scroll_delta, int frames)
{
    int start_pos;

    if (frames <= 0)
        frames = 1;
    start_pos = scroll_axis == 0 ? bg_ctrl[6] : bg_ctrl[7];
    bg_ctrl[5] = scroll_axis;
    bg_ctrl[8] = start_pos + scroll_delta;
    if (scroll_delta < 0)
        bg_ctrl[9] = (scroll_delta + 1) / frames - 1;
    else
        bg_ctrl[9] = (scroll_delta - 1) / frames + 1;
}
