// FUN_overlay_14__02120cf4 - readable. matched: src/ov014/FUN_overlay_14__02120cf4.c
/* Clear sub-BG1 screen VRAM and initialize the confirmation dialog text canvas from template. */
#define OV_SELF_02120CF4
#include "psz_ov014.h"

void MainMenu_ConfirmPanelSetupBg(MainMenuConfirmPanel *panel)
{
    MainMenuCanvasDesc desc;
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    desc = g_MainMenu_ConfirmCanvasDesc;
    TextCanvas_InitFromDesc(panel->text_canvas, &desc);
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
}
