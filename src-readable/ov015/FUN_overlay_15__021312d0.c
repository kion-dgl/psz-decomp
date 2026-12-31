// FUN_overlay_15__021312d0 - readable. matched: src/ov015/FUN_overlay_15__021312d0.c
/* Track stylus drag on the scrollbar, clamp thumb offset, and update audio. */
#define OV_SELF_021312D0
#include "psz_ov015_b.h"

void WifiPlayB_UpdateScrollBarDrag(void)
{
    unsigned short pos[2];

    if (WifiPlayB_IsTouchHeldInRect(g_WifiPlayB_FullScreenTouchRect)) {
        WifiPlayB_GetTouchPos(pos);
        if (pos[0] >= g_WifiPlayB_ScrollBar->u10 - 30) {
            int val = g_WifiPlayB_ScrollBar->b18 + (pos[1] - g_WifiPlayB_ScrollBar->ov_u16);
            if (val < 0)
                val = 0;
            else {
                int max = g_WifiPlayB_ScrollBar->b19 - g_WifiPlayB_ScrollThumbHeights[g_WifiPlayB_ScrollBar->b1b];
                if (val >= max)
                    val = max;
            }
            WifiPlayB_UpdateScrollDragAudio(val);
            WifiPlayB_MoveScrollThumb(val);
            g_WifiPlayB_ScrollBar->b1d = 2;
            return;
        }
    }
    WifiPlayB_StopSfx();
    g_WifiPlayB_ScrollBar->b1c = 0;
    g_WifiPlayB_ScrollBar->b1d = 3;
}
