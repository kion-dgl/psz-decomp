// FUN_overlay_15__0212f47c - readable. matched: src/ov015/FUN_overlay_15__0212f47c.c
/* Create status and clear-button sprites for all three connection slots. */
#define OV_SELF_0212F47C
#include "psz_ov015_b.h"

void WifiPlayB_CreateSlotStatusIcons(void) {
    int i;
    const WifiPlayB_0212F47C_Coord_15 *c = g_WifiPlayB_SlotIconCoords;
    for (i = 0; i < 3; i++, c++) {
        int st = WifiPlayB_GetProfileSlotStatus(i);
        if (st == 0xff)
            st = 3;
        else {
            int j = i + 3;
            g_WifiPlayB_SlotMenuCtx.state->b[i] = WifiPlayB_CreateCellSprite(0, 17, 1);
            WifiPlayB_SetSpritePos(g_WifiPlayB_SlotMenuCtx.state->b[i], -1, g_WifiPlayB_SlotIconCoords[j].x, g_WifiPlayB_SlotIconCoords[j].y);
            WifiPlayB_SetSpritePriority(g_WifiPlayB_SlotMenuCtx.state->b[i], -1, 3);
        }
        g_WifiPlayB_SlotMenuCtx.state->a[i] = WifiPlayB_CreateCellSprite(0, g_WifiPlayB_SlotStatusCellIds[st], 1);
        WifiPlayB_SetSpritePos(g_WifiPlayB_SlotMenuCtx.state->a[i], -1, c->x, c->y);
        WifiPlayB_SetSpritePriority(g_WifiPlayB_SlotMenuCtx.state->a[i], -1, 3);
    }
}
