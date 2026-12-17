// FUN_overlay_14__02120718 - readable. matched: src/ov014/FUN_overlay_14__02120718.c
/* Disable the delete-hint text mode and clear the preview text canvas. */
#define OV_SELF_02120718
#include "psz_ov014.h"

void MainMenu_PreviewHideDeleteHint(MainMenuPreview *preview)
{
    preview->delete_hint_mode = 0;
    TextBoxCanvas_ClearSurface(preview->text_canvas, 0);
}
