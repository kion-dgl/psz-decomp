// FUN_overlay_14__0211f268 - readable. matched: src/ov014/FUN_overlay_14__0211f268.c
/* Jump keyboard focus directly to the confirm button on the bottom action bar. */
#define OV_SELF_0211F268
#include "psz_ov014.h"

void MainMenu_KbJumpToConfirm(MainMenuKb *kb)
{
    kb->active_zone = 1;
    MainMenu_KbCursorSetCol(MainMenu_KbGetActiveCursor(kb), 1);
    MainMenu_KbCursorSetRow(MainMenu_KbGetActiveCursor(kb), 0);
}
