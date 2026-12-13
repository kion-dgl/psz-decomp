// FUN_overlay_7__0211f364 - readable. matched: src/ov007/FUN_overlay_7__0211f364.c
/* Invoke the indexed cleanup callback from the two-entry result-screen cleanup table if present. */
#define OV_SELF_0211F364
#include "psz_ov007.h"

void ResultScreen_RunCleanupHook(int hook_idx)
{
    if (hook_idx < 2) {
        ResultScreenCleanupFn hook = g_ResultScreen_CleanupTable[hook_idx];
        if (hook)
            hook();
    }
}
