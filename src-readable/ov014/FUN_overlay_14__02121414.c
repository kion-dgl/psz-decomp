// FUN_overlay_14__02121414 - readable. matched: src/ov014/FUN_overlay_14__02121414.c
/* Destroy preview stage and active child panel, reset state pair to defaults, and clear status. */
#define OV_SELF_02121414
#define OV014_PREVIEW_DESTROY_ARG
#include "psz_ov014.h"

void MainMenu_SceneReset(MainMenuScene *scene)
{
    void *child;

    MainMenu_PreviewDestroy(scene);
    child = scene->active_panel;
    if (child) {
        if (child)
            OV014_VCALL_SLOT(child, 5);
        scene->active_panel = 0;
    }
    G8PairSlot_Copy8(&scene->state_pair, &g_MainMenu_DefaultScenePair);
    scene->status_word = 0;
}
