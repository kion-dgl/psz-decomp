// FUN_overlay_15__0212fbb8 - readable. matched: src/ov015/FUN_overlay_15__0212fbb8.c
/* Apply pressed palette and status-icon highlight for the chosen slot. */
#define OV_SELF_0212FBB8
#include "psz_ov015_b.h"

void WifiPlayB_HighlightSelectedSlot(void) {
    unsigned char first[4] = {3, 4, 5, 7};
    unsigned char second[4] = {10, 9, 11, 6};
    int selection = g_WifiPlayB_SlotMenuCtx.sel;
    if (OV_U32(selection) <= 3) {
        int palette = first[selection];
        WifiPlayB_QueuePalSlotTransfer(*OV015B_VPPTR(g_WifiPlayB_SlotMenuCtx.ptr), palette, palette);
        selection = g_WifiPlayB_SlotMenuCtx.sel;
        if (selection != 3) {
            int status = WifiPlayB_GetProfileSlotStatus(selection);
            if (status > 2)
                status = 3;
            WifiPlayB_SetSpriteBlendAndPal(*OV015B_VPPTR((g_WifiPlayB_SlotMenuCtx.ptr + 4 + g_WifiPlayB_SlotMenuCtx.sel * 4)), -1, 0, second[status]);
        }
    }
}
