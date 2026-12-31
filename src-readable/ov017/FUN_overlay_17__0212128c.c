// FUN_overlay_17__0212128c - readable. matched: src/ov017/FUN_overlay_17__0212128c.c
/* Destroy all four weather/effect sprite handles owned by the effect controller and reset them to -1. */
#define OV_SELF_0212128C
#include "psz_ov017.h"

void *StoryEffect_ClearAll(unsigned int *effect_ctrl)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        if (effect_ctrl[slot_idx] != ~0U) {
            StorySpritePool_DestroyEntry(effect_ctrl[slot_idx]);
            effect_ctrl[slot_idx] = ~0U;
        }
    }
    return effect_ctrl;
}
