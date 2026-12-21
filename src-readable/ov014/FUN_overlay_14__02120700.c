// FUN_overlay_14__02120700 - readable. matched: src/ov014/FUN_overlay_14__02120700.c
/* Enable the delete-hint text mode and mark preview info dirty on first request. */
#define OV_SELF_02120700
#include "psz_ov014.h"

void MainMenu_PreviewShowDeleteHint(MainMenuPreview *preview)
{
    if (!preview->delete_hint_mode) {
        preview->delete_hint_mode = 1;
        preview->info_dirty = 1;
    }
}
