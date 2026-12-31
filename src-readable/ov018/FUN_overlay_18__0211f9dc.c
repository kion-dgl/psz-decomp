// FUN_overlay_18__0211f9dc - readable. matched: src/ov018/FUN_overlay_18__0211f9dc.c
/* Select an animation scene by index and copy its layer quad commands into the command buffer. */
#define OV_SELF_0211F9DC
#include "psz_ov018.h"

void WirelessMenu_AnimSelectScene(int *player, int scene_idx)
{
    if (scene_idx >= 0) {
        player[2793] = 1;
        player[229] = 0;
        player[2792] = 0;
        player[230] = 0;
        player[228] = scene_idx;
        player[227] = (OV_PTR(int *, player[226]) + player[228])[1];
        WirelessMenu_AnimCopySceneCmds(player, OV_OFF_PTR(player, 928), OV_VPTR(player[227]));
    }
}
