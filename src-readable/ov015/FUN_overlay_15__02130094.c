// FUN_overlay_15__02130094 - readable. matched: src/ov015/FUN_overlay_15__02130094.c
/* Advance the connection-detail menu cursor using the transition table. */
#define OV_SELF_02130094
#include "psz_ov015_b.h"

void WifiPlayB_MoveDetailMenuCursor(int dir)
{
    int b = g_WifiPlayB_DetailMenuCtx.b;
    int next = g_WifiPlayB_DetailNavTable[WifiPlayB_TestUtilityFlag(1)][b][dir];

    if (next != -1) {
        if (next == 0)
            g_WifiPlayB_DetailMenuCtx.a = OV_S8(b);
        if (next == -2)
            g_WifiPlayB_DetailMenuCtx.b = g_WifiPlayB_DetailMenuCtx.a;
        else
            g_WifiPlayB_DetailMenuCtx.b = OV_S8(next);
        WifiPlayB_PlaySfx(8);
        WifiPlayB_SetHighlightBox(
            g_WifiPlayB_DetailBoxLeft[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
            g_WifiPlayB_DetailBoxRight[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
            g_WifiPlayB_DetailBoxTop[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
            g_WifiPlayB_DetailBoxBottom[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0]);
    }
}
