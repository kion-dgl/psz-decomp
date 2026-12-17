// FUN_overlay_14__02121794 - readable. matched: src/ov014/FUN_overlay_14__02121794.c
/* Destruct the main menu scene controller by resetting its preview stage and child panel. */
#define OV_SELF_02121794
#include "psz_ov014.h"

void *MainMenu_SceneDtor(void *scene)
{
    MainMenu_SceneReset(scene);
    return scene;
}
