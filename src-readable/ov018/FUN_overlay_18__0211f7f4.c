// FUN_overlay_18__0211f7f4 - readable. matched: src/ov018/FUN_overlay_18__0211f7f4.c
/* Initialize the scene controller singleton with default transition pair state. */
#define OV_SELF_0211F7F4
#include "psz_ov018.h"

void *WirelessMenu_SceneCtor(unsigned int *scene)
{
    const WirelessMenuPair *default_pair = &g_WirelessMenu_DefaultScenePair;
    scene[0] = 0;
    scene[1] = 0;
    *OV_PTR(WirelessMenuPair *, scene + 2) = *default_pair;
    scene[4] = 0;
    WirelessMenu_SceneReset(scene);
    return scene;
}
