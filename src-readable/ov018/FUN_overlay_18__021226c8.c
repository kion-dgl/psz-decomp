// FUN_overlay_18__021226c8 - readable. matched: src/ov018/FUN_overlay_18__021226c8.c
/* Switch the loaded portrait animation to a different class scene index. */
#define OV_SELF_021226C8
#include "psz_ov018.h"

void WirelessMenu_BackdropSetPortraitFrm(unsigned int *backdrop, int scene_idx)
{
    void *anim = WirelessMenu_AnimGet(backdrop[4]);
    if (anim) {
        WirelessMenu_AnimSelectScene(anim, scene_idx);
        backdrop[6] = scene_idx;
    }
}
