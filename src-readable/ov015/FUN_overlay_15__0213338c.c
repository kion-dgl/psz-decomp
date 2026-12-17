// FUN_overlay_15__0213338c - readable. matched: src/ov015/FUN_overlay_15__0213338c.c
/* Swap a popup button sprite to its pressed graphic and position. */
#define OV_SELF_0213338C
#include "psz_ov015_b.h"

void WifiPlayB_HighlightPopupButton(int slot) {
    int k;
    int v = WifiPlayB_GetSpriteOamEntry(g_WifiPlayB_DialogCtx->arr[slot], 0);
    WifiPlayB_CopyCellToOam(0, g_WifiPlayB_PopupBtnCellIds[g_WifiPlayB_DialogCtx->idx][slot] + 1, v);
    k = g_WifiPlayB_PopupBtnPosIdx[g_WifiPlayB_DialogCtx->idx][slot];
    WifiPlayB_SetSpritePos(
        g_WifiPlayB_DialogCtx->arr[slot],
        -1,
        g_WifiPlayB_PopupBtnCoords[g_WifiPlayB_DialogCtx->idx][k].x,
        g_WifiPlayB_PopupBtnCoords[g_WifiPlayB_DialogCtx->idx][k].y
    );
    WifiPlayB_SetSpritePriority(g_WifiPlayB_DialogCtx->arr[slot], -1, 0);
}
