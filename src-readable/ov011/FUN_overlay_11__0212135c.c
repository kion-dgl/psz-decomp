// FUN_overlay_11__0212135c - readable. matched: src/ov011/FUN_overlay_11__0212135c.c
/* Invoke the scene teardown hook for the active panel selector (0..3) if non-null. */
#define OV_SELF_0212135C
#include "psz_ov011.h"

void CharCreate_RunSceneExitHook(int selector)
{
    if (selector < 4) {
        CharCreateVoidFn hook_fn = g_CharCreate_SceneExitHooks[selector];
        if (hook_fn)
            hook_fn();
    }
}
