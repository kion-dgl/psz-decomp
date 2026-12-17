// FUN_overlay_11__021216f4 - readable. matched: src/ov011/FUN_overlay_11__021216f4.c
/* Deleting destructor for the appearance customization panel. */
#define OV_SELF_021216F4
#include "psz_ov011.h"

CharCreateCustomizePanel *CharCreate_CustomizeDelDtor(CharCreateCustomizePanel *panel)
{
    panel->vtable = g_CharCreate_CustomizeVtable;
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
    PaletteFade_Reset(panel->text_canvas);
    CharCreate_CustomizeReleaseGraphics(panel);
    CharCreate_RowListDtor(&panel->rows);
    PaletteFade_NullCallback(panel->text_canvas);
    UiV6_TouchMenuBaseDtor(&panel->bg_layer_ctx);
    psz_delete(panel);
    return panel;
}
