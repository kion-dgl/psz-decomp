// FUN_overlay_11__02122598 - readable. matched: src/ov011/FUN_overlay_11__02122598.c
/* Destruct the character creation scene controller by tearing down its active panel. */
#define OV_SELF_02122598
#include "psz_ov011.h"

CharCreateSceneState *CharCreate_SceneDtor(CharCreateSceneState *scene)
{
    CharCreate_SceneCleanup(scene);
    return scene;
}
