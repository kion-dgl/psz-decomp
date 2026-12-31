// FUN_overlay_11__021216b4 - readable. matched: src/ov011/FUN_overlay_11__021216b4.c
/* Destruct the appearance customization panel, releasing canvas, graphics, rows, and BG layer. */
#define OV_SELF_021216B4
#include "psz_ov011.h"

CharCreateCustomizePanel *CharCreate_CustomizeDtor(CharCreateCustomizePanel *panel)
{
    panel->vtable = g_CharCreate_CustomizeVtable;
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
    PaletteFade_Reset(panel->text_canvas);
    CharCreate_CustomizeReleaseGraphics(panel);
    CharCreate_RowListDtor(&panel->rows);
    PaletteFade_NullCallback(panel->text_canvas);
    UiV6_TouchMenuBaseDtor(&panel->bg_layer_ctx);
    return panel;
}
