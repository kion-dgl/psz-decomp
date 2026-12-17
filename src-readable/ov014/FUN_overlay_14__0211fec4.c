// FUN_overlay_14__0211fec4 - readable. matched: src/ov014/FUN_overlay_14__0211fec4.c
/* Forward directional input to the active soft keyboard while the panel is open. */
#define OV_SELF_0211FEC4
#include "psz_ov014.h"

int MainMenu_KbPanelOnMove(MainMenuKbPanel *panel, unsigned int input_unused, unsigned int direction)
{
    if (!panel->closed) {
        MainMenu_KbMoveCursor(MainMenu_KbGetInstance(), direction);
        return 1;
    }
    return 0;
}
