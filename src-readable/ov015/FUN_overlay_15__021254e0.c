// FUN_overlay_15__021254e0 - readable. matched: src/ov015/FUN_overlay_15__021254e0.c
/* Display a 4-corner selection highlight box around a rectangle. */
#define OV_SELF_021254E0
#include "psz_ov015_a.h"

void WifiPlayA_CursorShowBox(int left, int right, int top, int bottom) {
    int id = 6;
    int i;
    WifiPlayA_CursorClear();
    for (i = 0; i < 4; i++, id++) {
        g_WifiPlayA_CursorSprites[i] = WifiPlayB_SpriteCreate(0, id, 1);
        WifiPlayB_SpriteSetPalette(g_WifiPlayA_CursorSprites[i], -1, 1);
    }
    WifiPlayB_SpriteSetPos(g_WifiPlayA_CursorSprites[0], -1, left, top);
    WifiPlayB_SpriteSetPos(g_WifiPlayA_CursorSprites[1], -1, right, top);
    WifiPlayB_SpriteSetPos(g_WifiPlayA_CursorSprites[2], -1, left, bottom);
    WifiPlayB_SpriteSetPos(g_WifiPlayA_CursorSprites[3], -1, right, bottom);
}
