// FUN_overlay_14__02121770 - readable. matched: src/ov014/FUN_overlay_14__02121770.c
/* Construct the main menu scene controller with default state pair and invoke reset. */
#define OV_SELF_02121770
#include "psz_ov014.h"

void *MainMenu_SceneCtor(MainMenuScene *scene)
{
    const MainMenuScenePair *defaults = &g_MainMenu_DefaultScenePair;
    scene->reserved = 0;
    scene->active_panel = 0;
    scene->state_pair = *defaults;
    scene->status_word = 0;
    MainMenu_SceneReset(scene);
    return scene;
}
