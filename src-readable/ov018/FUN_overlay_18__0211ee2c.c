// FUN_overlay_18__0211ee2c - readable. matched: src/ov018/FUN_overlay_18__0211ee2c.c
/* Clear sub BG1 screen data and initialize the customization value text canvas. */
#define OV_SELF_0211EE2C
#include "psz_ov018.h"

void WirelessMenu_CustomizeInitCanvas(char *panel, int pos_x, int pos_y, int width, int height)
{
    WirelessMenuTextCanvasDesc canvas_cfg;
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    canvas_cfg = g_WirelessMenu_CustomizeCanvasDesc;
    canvas_cfg.words[1] = pos_x;
    canvas_cfg.words[2] = pos_y;
    canvas_cfg.words[3] = width;
    canvas_cfg.words[4] = height;
    TextCanvas_InitFromDesc(panel + 8, &canvas_cfg);
    TextBoxCanvas_ClearSurface(panel + 8, 0);
}
