// FUN_overlay_15__02124f28 - readable. matched: src/ov015/FUN_overlay_15__02124f28.c
/* Reposition all bottom button banner sprites to a vertical offset. */
#define OV_SELF_02124F28
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_5
#include "psz_ov015_a.h"

void WifiPlayA_FooterBarSetY(int y) {
    int count = g_WifiPlayA_FooterBarBtnCounts[g_WifiPlayA_FooterBarState->mode];
    int i;
    WifiPlayB_SpriteSetPos(g_WifiPlayA_FooterBarState->arr[2], -1, 0, y);
    for (i = 0; i < count; i++) {
        WifiPlayA_State_02124F28 *st = g_WifiPlayA_FooterBarState;
        int index = g_WifiPlayA_FooterBarBtnCoords[st->mode][i];
        int x = g_WifiPlayA_FooterBarBtnOffsets[index].x;
        WifiPlayB_SpriteSetPos(st->arr[i], -1, x, y + 4);
    }
}
