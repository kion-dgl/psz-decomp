// FUN_overlay_11__02122574 - readable. matched: src/ov011/FUN_overlay_11__02122574.c
/* Construct the character creation scene controller and immediately run its cleanup reset. */
#define OV_SELF_02122574
#include "psz_ov011.h"

CharCreateSceneState *CharCreate_SceneCtor(CharCreateSceneState *scene)
{
    scene->active_panel_id = 0;
    scene->active_panel = 0;
    scene->transition_pair = g_CharCreate_DefaultScenePair;
    scene->flags = 0;
    CharCreate_SceneCleanup(scene);
    return scene;
}
