// FUN_overlay_14__0211fef8 - readable. matched: src/ov014/FUN_overlay_14__0211fef8.c
/* Forward cancel/backspace press to the active soft keyboard while the panel is open. */
#define OV_SELF_0211FEF8
#include "psz_ov014.h"

int MainMenu_KbPanelOnCancel(MainMenuKbPanel *panel)
{
    if (!panel->closed) {
        MainMenu_KbBackspaceOrCancel(MainMenu_KbGetInstance());
        return 1;
    }
    return 0;
}
