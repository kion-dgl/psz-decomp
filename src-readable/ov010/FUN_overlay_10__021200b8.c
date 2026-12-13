// FUN_overlay_10__021200b8 - readable. matched: src/ov010/FUN_overlay_10__021200b8.c
/* Initialize a panel text canvas from the shared template and advance the tile allocator cursor. */
#define OV_SELF_021200B8
#include "psz_ov010.h"

void WifiMenu_Panel_InitTextCanvas(int *panel, void *canvas, int posX, int posY,
                                   int width, int height, int flags)
{
    WifiMenuCanvasDesc desc = g_WifiMenu_PanelCanvasDesc;
    int tilesX, tilesY;

    desc.words[0] = panel[34];
    desc.words[1] = width;
    desc.words[2] = height;
    desc.words[3] = posX;
    desc.words[4] = posY;
    desc.words[5] = flags;
    TextCanvas_InitFromDesc(canvas, &desc);
    TextBoxCanvas_ClearSurface(canvas, 0);
    tilesX = TextBox_CalcTileSpan(canvas, width, posX);
    tilesY = TextBox_CalcTileSpan(canvas, height, posY);
    panel[34] += tilesX * tilesY;
}
