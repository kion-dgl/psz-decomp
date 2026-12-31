// FUN_overlay_17__0211fdfc - readable. matched: src/ov017/FUN_overlay_17__0211fdfc.c
/* Destroy the active background sprite slot if valid and reset the handle to -1. */
#define OV_SELF_0211FDFC
#include "psz_ov017.h"

void StoryBg_ClearBackground(unsigned int *bg_ctrl)
{
    if (*bg_ctrl != ~0U) {
        StorySpritePool_DestroyEntry(*bg_ctrl);
        *bg_ctrl = ~0U;
    }
}
