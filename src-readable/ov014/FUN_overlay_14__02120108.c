// FUN_overlay_14__02120108 - readable. matched: src/ov014/FUN_overlay_14__02120108.c
/* Destruct the character preview stage, clearing text, actors, VRAM, and BG layer. */
#define OV_SELF_02120108
#include "psz_ov014.h"

void *MainMenu_PreviewDtor(MainMenuPreview *preview)
{
    TextBoxCanvas_ClearSurface(preview->text_canvas, 0);
    PaletteFade_Reset(preview->text_canvas);
    MainMenu_PreviewDestroyActors(preview);
    MainMenu_PreviewReleaseVram(preview);
    PaletteFade_NullCallback(preview->text_canvas);
    UiV6_TouchMenuBaseDtor(&preview->bg_layer_ctx);
    return preview;
}
