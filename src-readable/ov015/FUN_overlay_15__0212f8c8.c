// FUN_overlay_15__0212f8c8 - readable. matched: src/ov015/FUN_overlay_15__0212f8c8.c
/* Position the highlight box or small cursor for the selected slot item. */
#define OV_SELF_0212F8C8
#include "psz_ov015_b.h"

void WifiPlayB_UpdateSlotCursorRect(void) {
    unsigned int state = g_WifiPlayB_SlotMenuCtx;
    if (state < 4)
        WifiPlayB_SetHighlightBox(g_WifiPlayB_SlotCursorRects[state].x, g_WifiPlayB_SlotCursorRects[state].w, g_WifiPlayB_SlotCursorRects[state].y, g_WifiPlayB_SlotCursorRects[state].h);
    else
        WifiPlayB_SetSmallCursorRect(0, g_WifiPlayB_SlotCursorRects[state].x, g_WifiPlayB_SlotCursorRects[state].w, g_WifiPlayB_SlotCursorRects[state].y);
}
