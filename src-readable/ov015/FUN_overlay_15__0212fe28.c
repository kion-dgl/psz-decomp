// FUN_overlay_15__0212fe28 - readable. matched: src/ov015/FUN_overlay_15__0212fe28.c
/* Handle touch rects, confirm/cancel, and D-pad navigation in detail menu. */
#define OV_SELF_0212FE28
#include "psz_ov015_b.h"

void WifiPlayB_PollDetailMenuInput(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (WifiPlayB_IsTouchTrigInRect(g_WifiPlayB_DetailHitRects[WifiPlayB_TestUtilityFlag(1)][i])) {
            WifiPlayB_SetMenuDecision(1);
            g_WifiPlayB_DetailMenuCtx.b = OV_S8(i);
            WifiPlayB_SetHighlightBox(
                g_WifiPlayB_DetailBoxLeft[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
                g_WifiPlayB_DetailBoxRight[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
                g_WifiPlayB_DetailBoxTop[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0],
                g_WifiPlayB_DetailBoxBottom[WifiPlayB_TestUtilityFlag(1)][g_WifiPlayB_DetailMenuCtx.b][0]);
            return;
        }
    }
    if (WifiPlayB_IsKeyTriggered(1)) {
        WifiPlayB_SetMenuDecision(1);
        return;
    }
    if (WifiPlayB_IsKeyTriggered(2)) {
        WifiPlayB_SetMenuDecision(0);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x40)) {
        WifiPlayB_MoveDetailMenuCursor(1);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x80)) {
        WifiPlayB_MoveDetailMenuCursor(3);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x20)) {
        WifiPlayB_MoveDetailMenuCursor(0);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x10))
        WifiPlayB_MoveDetailMenuCursor(2);
}
