// FUN_overlay_7__0211fb84 - readable. matched: src/ov007/FUN_overlay_7__0211fb84.c
/* Initialize a text canvas from the action menu template and advance the backing tile cursor. */
#define OV_SELF_0211FB84
#include "psz_ov007.h"

void ResultScreen_ActionMenuInitCanvas(int *menu, void *canvas, int pos_x, int pos_y, int width, int height, int flags)
{
    ResultScreenTextDesc desc = g_ResultScreen_MenuTextDesc;
    int tile_cols;
    int tile_rows;

    desc.words[0] = menu[37];
    desc.words[1] = width;
    desc.words[2] = height;
    desc.words[3] = pos_x;
    desc.words[4] = pos_y;
    desc.words[5] = flags;
    TextCanvas_InitFromDesc(canvas, &desc);
    TextBoxCanvas_ClearSurface(canvas, 0);
    tile_cols = TextBox_CalcTileSpan(canvas, width, pos_x);
    tile_rows = TextBox_CalcTileSpan(canvas, height, pos_y);
    menu[37] += tile_cols * tile_rows;
}
