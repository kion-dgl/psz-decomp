// FUN_overlay_15__0212fa58 - readable. matched: src/ov015/FUN_overlay_15__0212fa58.c
/* Swap the selected slot clear-button sprite to its highlighted frame. */
#define OV_SELF_0212FA58
#include "psz_ov015_b.h"

void WifiPlayB_HighlightSlotEraseBtn(void)
{
    int idx = g_WifiPlayB_SlotMenuCtx.sel - 4;
    WifiPlayB_CopyCellToOam(0, 50, WifiPlayB_GetSpriteOamEntry(g_WifiPlayB_SlotMenuCtx.owner->c[idx], 0));
    WifiPlayB_SetSpritePos(
        g_WifiPlayB_SlotMenuCtx.owner->c[idx],
        -1,
        g_WifiPlayB_SlotIconCoords[(idx + 3) * 2],
        g_WifiPlayB_SlotIconCoordsY[(idx + 3) * 2]);
    WifiPlayB_SetSpritePriority(g_WifiPlayB_SlotMenuCtx.owner->c[idx], -1, 3);
}
