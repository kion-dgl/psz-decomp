// FUN_overlay_14__0211eed0 - readable. matched: src/ov014/FUN_overlay_14__0211eed0.c
/* Look up the keycode at the active cursor position, or return 0xFFFF if no grid is active. */
#define OV_SELF_0211EED0
#include "psz_ov014.h"

unsigned int MainMenu_KbGetSelectedKeyCode(void *kb)
{
    MainMenuKbCursor *cursor = MainMenu_KbGetActiveCursor(kb);
    void *grid = MainMenu_KbGetActiveGrid(kb);
    if (grid)
        return MainMenu_KbGridGetCell(grid, cursor->col, cursor->row);
    return MAINMENU_KB_KEY_NONE;
}
