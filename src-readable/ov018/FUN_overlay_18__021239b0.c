// FUN_overlay_18__021239b0 - readable. matched: src/ov018/FUN_overlay_18__021239b0.c
/* Static initializer that constructs the scene singleton and registers its atexit destructor. */
#define OV_SELF_021239B0
#include "psz_ov018.h"

void WirelessMenu_SceneStaticInit(void)
{
    WirelessMenu_SceneCtor(g_WirelessMenu_SceneInstance);
    crt_register_atexit(g_WirelessMenu_SceneInstance, g_WirelessMenu_SceneDtorThumb,
                        g_WirelessMenu_SceneAtExitNode);
}
