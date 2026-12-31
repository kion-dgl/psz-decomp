// FUN_overlay_17__0211fdf0 - readable. matched: src/ov017/FUN_overlay_17__0211fdf0.c
/* Queue a deferred background transition to bg_id with fade-out enabled. */
#define OV_SELF_0211FDF0
#include "psz_ov017.h"

void StoryBg_QueueBackground(unsigned int *bg_ctrl, unsigned int bg_id)
{
    bg_ctrl[2] = 1;
    bg_ctrl[3] = bg_id;
    bg_ctrl[4] = 0;
}
