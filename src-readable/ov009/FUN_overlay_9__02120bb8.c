// FUN_overlay_9__02120bb8 - readable. matched: src/ov009/FUN_overlay_9__02120bb8.c
/* Show the error dialog prompt sprite and forward status-icon rendering to the sub-map HUD. */
#include "psz_ov009.h"

int OptionMenu_ErrorDialogUpdate(char *menu, void *out_event)
{
    UiV6_PromptSpriteSetVisible(menu + 112, 0);
    return SubMapHud_RenderStatusIcons(menu, out_event);
}
