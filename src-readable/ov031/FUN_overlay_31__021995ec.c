// FUN_overlay_31__021995ec - readable. matched: src/ov031/FUN_overlay_31__021995ec.c
/* Return the 5x5 BossMother arena grid singleton, lazily initializing it once. */
#define OV_SELF_021995EC
#include "psz_ov031.h"

void *BossMother_GridGetInstance(void)
{
    void *grid = g_BossMother_GridInstance;

    if (!grid) {
        if (!(g_BossMother_GridInitGuard & 1)) {
            BossMother_GridCtor(g_BossMother_GridStorage);
            crt_register_atexit(g_BossMother_GridStorage, g_BossMother_GridDtorThumb, g_BossMother_GridAtExitNodeB);
            g_BossMother_GridInitGuard |= 1;
        }
        grid = g_BossMother_GridStorage;
    }
    return grid;
}
