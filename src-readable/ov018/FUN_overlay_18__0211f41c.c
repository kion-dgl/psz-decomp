// FUN_overlay_18__0211f41c - readable. matched: src/ov018/FUN_overlay_18__0211f41c.c
/* Tear down the active sub-panel, run stage cleanup, and restore default scene pair state. */
#define OV_SELF_0211F41C
#include "psz_ov018.h"

void WirelessMenu_SceneReset(void **scene)
{
    void *active_panel;
    WirelessMenu_DispatchStageCleanup(scene[0]);
    active_panel = scene[1];
    if (active_panel) {
        if (active_panel)
            OV018_VCALL_SLOT(active_panel, 5);
        scene[1] = 0;
    }
    G8PairSlot_Copy8(scene + 2, &g_WirelessMenu_DefaultScenePair);
    scene[4] = 0;
}
