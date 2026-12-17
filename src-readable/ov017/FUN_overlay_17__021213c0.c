// FUN_overlay_17__021213c0 - readable. matched: src/ov017/FUN_overlay_17__021213c0.c
/* Destroy the active snow weather sprite and reset its slot handle to -1. */
#define OV_SELF_021213C0
#include "psz_ov017.h"

void StoryEffect_EndSnow(int *effect_ctrl)
{
    StorySpritePool_DestroyEntry(effect_ctrl[3]);
    effect_ctrl[3] = -1;
}
