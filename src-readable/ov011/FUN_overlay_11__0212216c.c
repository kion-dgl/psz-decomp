// FUN_overlay_11__0212216c - readable. matched: src/ov011/FUN_overlay_11__0212216c.c
/* Run the active panel's scene exit hook, virtually destroy the active panel, and reset transition state. */
#define OV_SELF_0212216C
#include "psz_ov011.h"

void CharCreate_SceneCleanup(CharCreateSceneState *scene)
{
    void *panel;

    CharCreate_RunSceneExitHook(scene->active_panel_id);
    panel = scene->active_panel;
    if (panel) {
        if (panel)
            OV011_VCALL_SLOT(panel, 5);
        scene->active_panel = 0;
    }
    G8PairSlot_Copy8(&scene->transition_pair, &g_CharCreate_DefaultScenePair);
    scene->flags = 0;
}
