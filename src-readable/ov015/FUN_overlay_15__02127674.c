// FUN_overlay_15__02127674 - readable. matched: src/ov015/FUN_overlay_15__02127674.c
/* Update the D-pad cursor sprite graphic and coordinates on the numeric keyboard. */
#define OV_SELF_02127674
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_10
#define OV015A_V_WIFIPLAYB_SPRITEGETOAM_2
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdUpdateCursor(void) {
    int graphic = g_WifiPlayA_NumKbdState->idx <= 11 ? 68 : 69;
    void *entry = WifiPlayB_SpriteGetOam(g_WifiPlayA_NumKbdState->obj, 0);
    int index;
    WifiPlayB_SpriteApplyCell(0, graphic, entry);
    WifiPlayB_SpriteSetPalette(g_WifiPlayA_NumKbdState->obj, -1, 2);
    index = g_WifiPlayA_NumKbdState->idx;
    WifiPlayB_SpriteSetPos(g_WifiPlayA_NumKbdState->obj, -1, g_WifiPlayA_NumKbdCursorCoords[index].x, g_WifiPlayA_NumKbdCursorCoords[index].y);
}
