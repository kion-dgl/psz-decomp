// FUN_overlay_15__0212f914 - readable. matched: src/ov015/FUN_overlay_15__0212f914.c
/* Move the 7-item slot-select cursor in the requested D-pad direction. */
#define OV_SELF_0212F914
#include "psz_ov015_b.h"

void WifiPlayB_MoveSlotSelectCursor(int direction) {
    int changed = 1;
    switch (g_WifiPlayB_SlotMenuCtx.cur) {
    case 0:
        g_WifiPlayB_SlotMenuCtx.sub[28] = 0;
        if (direction == 0) g_WifiPlayB_SlotMenuCtx.cur = 2;
        else if (direction == 2) g_WifiPlayB_SlotMenuCtx.cur = 1;
        else if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = 3;
        else g_WifiPlayB_SlotMenuCtx.cur = 4;
        break;
    case 1:
        g_WifiPlayB_SlotMenuCtx.sub[28] = 1;
        if (direction == 0) g_WifiPlayB_SlotMenuCtx.cur = 0;
        else if (direction == 2) g_WifiPlayB_SlotMenuCtx.cur = 2;
        else if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = 3;
        else g_WifiPlayB_SlotMenuCtx.cur = 5;
        break;
    case 2:
        g_WifiPlayB_SlotMenuCtx.sub[28] = 2;
        if (direction == 0) g_WifiPlayB_SlotMenuCtx.cur = 1;
        else if (direction == 2) g_WifiPlayB_SlotMenuCtx.cur = 0;
        else if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = 3;
        else g_WifiPlayB_SlotMenuCtx.cur = 6;
        break;
    case 3: {
        int row = g_WifiPlayB_SlotMenuCtx.sub[28];
        int row4 = row + 4;
        if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = row4;
        else if (direction == 3) g_WifiPlayB_SlotMenuCtx.cur = row;
        else changed = 0;
        break;
    }
    case 4:
        g_WifiPlayB_SlotMenuCtx.sub[28] = 0;
        if (direction == 0) g_WifiPlayB_SlotMenuCtx.cur = 6;
        else if (direction == 2) g_WifiPlayB_SlotMenuCtx.cur = 5;
        else if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = 0;
        else g_WifiPlayB_SlotMenuCtx.cur = 3;
        break;
    case 5:
        g_WifiPlayB_SlotMenuCtx.sub[28] = 1;
        if (direction == 0) g_WifiPlayB_SlotMenuCtx.cur = 4;
        else if (direction == 2) g_WifiPlayB_SlotMenuCtx.cur = 6;
        else if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = 1;
        else g_WifiPlayB_SlotMenuCtx.cur = 3;
        break;
    case 6:
        g_WifiPlayB_SlotMenuCtx.sub[28] = 2;
        if (direction == 0) g_WifiPlayB_SlotMenuCtx.cur = 5;
        else if (direction == 2) g_WifiPlayB_SlotMenuCtx.cur = 4;
        else if (direction == 1) g_WifiPlayB_SlotMenuCtx.cur = 2;
        else g_WifiPlayB_SlotMenuCtx.cur = 3;
        break;
    }
    if (changed) {
        WifiPlayB_PlaySfx(8);
        WifiPlayB_UpdateSlotCursorRect();
    }
}
