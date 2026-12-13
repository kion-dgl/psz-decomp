// FUN_overlay_14__0211fee0 - readable. matched: src/ov014/FUN_overlay_14__0211fee0.c
/* Forward confirm press to the active soft keyboard while the panel is open. */
#define OV_SELF_0211FEE0
#include "psz_ov014.h"

int MainMenu_KbPanelOnConfirm(MainMenuKbPanel *panel)
{
    if (!panel->closed) {
        MainMenu_KbPressSelectedKey(MainMenu_KbGetInstance());
        return 1;
    }
    return 0;
}
