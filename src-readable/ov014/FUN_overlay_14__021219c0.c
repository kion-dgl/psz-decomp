// FUN_overlay_14__021219c0 - readable. matched: src/ov014/FUN_overlay_14__021219c0.c
/* Static initializer constructing the global main menu scene singleton and registering atexit cleanup. */
#define OV_SELF_021219C0
#include "psz_ov014.h"

void MainMenu_SceneStaticInit(void)
{
    MainMenu_SceneCtor(g_MainMenu_SceneInstance);
    crt_register_atexit(g_MainMenu_SceneInstance, g_MainMenu_SceneDtorThumb, g_MainMenu_SceneAtExitNode);
}
