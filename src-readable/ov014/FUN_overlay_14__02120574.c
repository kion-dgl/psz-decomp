// FUN_overlay_14__02120574 - readable. matched: src/ov014/FUN_overlay_14__02120574.c
/* Clear the staged character slot to -1 and reset the staged summary record. */
#define OV_SELF_02120574
#include "psz_ov014.h"

void MainMenu_PreviewClearStaged(MainMenuPreview *preview)
{
    preview->staged_slot = -1;
    MainMenu_CharRecClear(&preview->staged_record);
}
