// FUN_overlay_17__0211ff70 - readable. matched: src/ov017/FUN_overlay_17__0211ff70.c
/* Destroy the active event picture sprite slot if valid and reset the handle to -1. */
#define OV_SELF_0211FF70
#include "psz_ov017.h"

void StoryBg_ClearEventPicture(unsigned int *bg_ctrl)
{
    if (*bg_ctrl != ~0U) {
        StorySpritePool_DestroyEntry(*bg_ctrl);
        *bg_ctrl = ~0U;
    }
}
