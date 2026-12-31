// FUN_overlay_14__0212049c - readable. matched: src/ov014/FUN_overlay_14__0212049c.c
/* Enable BG1 plane, configure BG1CNT, clear BG1 screen VRAM, and initialize preview text canvas. */
#define OV_SELF_0212049C
#include "psz_ov014.h"

void MainMenu_PreviewSetupTextLayer(MainMenuPreview *preview)
{
    MainMenuCanvasDesc desc;
    G2_SetVisiblePlaneMask(2);
    MainMenu_SetMainBg1Control(0, 0, 4, 4, 0);
    AT1_MI_CpuFillFast(0, G10_GxMainBg1ScrPtr(), 2048);
    desc = g_MainMenu_PreviewCanvasDesc;
    TextCanvas_InitFromDesc(preview->text_canvas, &desc);
    TextBoxCanvas_ClearSurface(preview->text_canvas, 0);
}
