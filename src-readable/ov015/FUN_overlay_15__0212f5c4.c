// FUN_overlay_15__0212f5c4 - readable. matched: src/ov015/FUN_overlay_15__0212f5c4.c
/* Handle touch hit-tests, confirm/cancel buttons, and D-pad cursor moves. */
#define OV_SELF_0212F5C4
#include "psz_ov015_b.h"

void WifiPlayB_PollSlotSelectInput(void)
{
    unsigned int i;
    const char *p = g_WifiPlayB_SlotHitRects;

    for (i = 0; i < 7; i++, p += 8) {
        if (WifiPlayB_IsTouchTrigInRect(p)) {
            WifiPlayB_SetMenuDecision(1);
            g_WifiPlayB_SlotMenuCtx = OV_U8(i);
            WifiPlayB_UpdateSlotCursorRect();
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
        WifiPlayB_MoveSlotSelectCursor(1);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x80)) {
        WifiPlayB_MoveSlotSelectCursor(3);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x20)) {
        WifiPlayB_MoveSlotSelectCursor(0);
        return;
    }
    if (WifiPlayB_IsKeyRepeated(0x10))
        WifiPlayB_MoveSlotSelectCursor(2);
}
