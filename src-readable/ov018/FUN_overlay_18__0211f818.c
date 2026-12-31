// FUN_overlay_18__0211f818 - readable. matched: src/ov018/FUN_overlay_18__0211f818.c
/* Destroy the scene controller singleton by resetting its active sub-panel and stage. */
#define OV_SELF_0211F818
#include "psz_ov018.h"

char *WirelessMenu_SceneDtor(char *scene)
{
    WirelessMenu_SceneReset(scene);
    return scene;
}
