// FUN_overlay_15__02135f98 - readable. matched: src/ov015/FUN_overlay_15__02135f98.c
/* Allocate BG0 char canvas storage, map screen tiles, and start flush task. */
#define OV_SELF_02135F98
#include "psz_ov015_b.h"

void *WifiPlayB_CreateBgTextCanvas(int screen, int font) {
    unsigned char *self = g_WifiPlayB_TextCanvasMgr + 1552 + screen * 0x30;
    int height = g_WifiPlayB_BgCanvasHeights[screen * 2];
    int width = g_WifiPlayB_BgCanvasWidths[screen * 2];
    unsigned char *fnt;
    void *map;
    *OV015B_VPPTR((self + 40)) = WifiPlayB_HeapCalloc((width * height) << 5, 32);
    if (screen == 1) {
        (*OV015B_REG_SUB_BG0CNT_PTR) &= ~0x40;
        (*OV015B_REG_SUB_BG0CNT_PTR) = ((*OV015B_REG_SUB_BG0CNT_PTR) & 0x43) | 0xc00;
    } else {
        (*OV015B_REG_MAIN_BG0CNT_PTR) &= ~0x40;
        (*OV015B_REG_MAIN_BG0CNT_PTR) = ((*OV015B_REG_MAIN_BG0CNT_PTR) & 0x43) | 0xc00;
    }
    G10_G2dCharCanvasInit(self, *OV015B_VPPTR((self + 40)), width, height, 4);
    fnt = g_WifiPlayB_TextCanvasMgr + font * 8;
    *OV015B_VPPTR((self + 24)) = self;
    *OV015B_VPPTR((self + 28)) = fnt;
    *OV_S32PTR((self + 32)) = 1;
    *OV_S32PTR((self + 36)) = 1;
    map = screen == 1 ? G10_GxSubBg0ScrPtr() : G10_GxMainBg0ScrPtr();
    G10_G2dMapScrToCharText(map, width, height, 0, 0, 32, g_WifiPlayB_BgCanvasBaseTiles[screen], 15);
    WifiPlayB_ClearTextCanvas(self, 0);
    *OV015B_VPPTR((self + 44)) = WifiPlayB_SpawnTask(1, WifiPlayB_FlushBgTextCanvasTask, g_WifiPlayB_TextCanvasMgr + 1660 + screen, 200);
    return self;
}
