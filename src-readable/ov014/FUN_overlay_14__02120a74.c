// FUN_overlay_14__02120a74 - readable. matched: src/ov014/FUN_overlay_14__02120a74.c
/* Destruct the confirmation dialog panel and release its embedded text canvas. */
#define OV_SELF_02120A74
#include "psz_ov014.h"

void *MainMenu_ConfirmPanelDtor(MainMenuConfirmPanel *panel)
{
    panel->vtable = OV_U32(g_MainMenu_ConfirmPanelVtable);
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
    PaletteFade_Reset(panel->text_canvas);
    PaletteFade_NullCallback(panel->text_canvas);
    return panel;
}
