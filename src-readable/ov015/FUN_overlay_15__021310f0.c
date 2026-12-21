// FUN_overlay_15__021310f0 - readable. matched: src/ov015/FUN_overlay_15__021310f0.c
/* Allocate scrollbar widget, spawn thumb sprite, and register update task. */
#define OV_SELF_021310F0
#include "psz_ov015_b.h"

void WifiPlayB_CreateScrollBar(int a, int b, int x, int y, int dy)
{
    g_WifiPlayB_ScrollBar = WifiPlayB_HeapCalloc(32, 4);
    g_WifiPlayB_ScrollBar->b1b = OV_U8(a);
    g_WifiPlayB_ScrollBar->b19 = OV_U8(b);
    g_WifiPlayB_ScrollBar->b1a = OV_U8(dy);
    WifiPlayB_PackPoint16(x, y, &g_WifiPlayB_ScrollBar->u10);
    g_WifiPlayB_ScrollBar->spr = WifiPlayB_CreateCellSprite(0, g_WifiPlayB_ScrollThumbCellIds[a], 1);
    WifiPlayB_SetSpritePos(g_WifiPlayB_ScrollBar->spr, -1, x, y + dy);
    WifiPlayB_SetSpritePriority(g_WifiPlayB_ScrollBar->spr, -1, 1);
    g_WifiPlayB_ScrollBar->task = WifiPlayB_SpawnTask(0, WifiPlayB_ScrollBarUpdateTask, 0, 0x80);
}
