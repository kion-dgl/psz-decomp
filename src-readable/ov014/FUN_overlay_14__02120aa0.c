// FUN_overlay_14__02120aa0 - readable. matched: src/ov014/FUN_overlay_14__02120aa0.c
/* Deleting destructor for the confirmation dialog panel. */
#define OV_SELF_02120AA0
#include "psz_ov014.h"

void *MainMenu_ConfirmPanelDelDtor(MainMenuConfirmPanel *panel)
{
    panel->vtable = OV_U32(g_MainMenu_ConfirmPanelVtable);
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
    PaletteFade_Reset(panel->text_canvas);
    PaletteFade_NullCallback(panel->text_canvas);
    psz_delete(panel);
    return panel;
}
