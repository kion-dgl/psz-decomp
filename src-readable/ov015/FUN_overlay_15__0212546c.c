// FUN_overlay_15__0212546c - readable. matched: src/ov015/FUN_overlay_15__0212546c.c
/* Display a 2-sprite horizontal selection bracket at the given span. */
#define OV_SELF_0212546C
#include "psz_ov015_a.h"

void WifiPlayA_CursorShowPair(int kind, int left, int right, int y) {
    int i;
    WifiPlayA_CursorClear();
    for (i = 0; i < 2; i++) {
        g_WifiPlayA_CursorSprites[i] = WifiPlayB_SpriteCreate(0, g_WifiPlayA_BracketCellIds[kind][i], 1);
        WifiPlayB_SpriteSetPalette(g_WifiPlayA_CursorSprites[i], -1, 1);
    }
    WifiPlayB_SpriteSetPos(g_WifiPlayA_CursorSprites[0], -1, left, y);
    WifiPlayB_SpriteSetPos(g_WifiPlayA_CursorSprites[1], -1, right, y);
}
