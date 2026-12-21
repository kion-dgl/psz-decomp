// FUN_overlay_17__02120f58 - readable. matched: src/ov017/FUN_overlay_17__02120f58.c
/* Trigger a thunder visual effect via the effect controller if present. */
#define OV_SELF_02120F58
#include "psz_ov017.h"

void StoryEventMgr_PlayThunder(void **mgr, unsigned int dir_mode)
{
    void *effect_ctrl = mgr[5];

    if (effect_ctrl)
        StoryEffect_PlayThunder(effect_ctrl, dir_mode);
}
