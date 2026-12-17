// FUN_overlay_18__0211f25c - readable. matched: src/ov018/FUN_overlay_18__0211f25c.c
/* Invoke the registered stage teardown callback for the given scene state index. */
#define OV_SELF_0211F25C
#include "psz_ov018.h"

void WirelessMenu_DispatchStageCleanup(int stage_kind)
{
    if (stage_kind < 4) {
        WirelessMenuVoidFn cleanup_fn = g_WirelessMenu_StageCleanupTable[stage_kind];
        if (cleanup_fn)
            cleanup_fn();
    }
}
