// FUN_overlay_10__0211f328 - readable. matched: src/ov010/FUN_overlay_10__0211f328.c
/* Step the keyboard cursor in a cardinal direction until it lands on a selectable key. */
#define OV_SELF_0211F328
#include "psz_ov010.h"

int WifiMenu_Kb_MoveCursor(char *kb, unsigned int direction)
{
    int moved = 1;

    for (;;) {
        int col = WifiMenu_Kb_GetActiveCursor(kb)->curX;
        int row = WifiMenu_Kb_GetActiveCursor(kb)->curY;
        unsigned int keyCode;

        switch (direction) {
        case 0:
            if (!WifiMenu_Kb_HandleWrapUp(kb, col, row))
                WifiMenu_KbCursor_MoveUp(WifiMenu_Kb_GetActiveCursor(kb));
            break;
        case 1:
            if (!WifiMenu_Kb_HandleWrapDown(kb, col, row))
                WifiMenu_KbCursor_MoveDown(WifiMenu_Kb_GetActiveCursor(kb));
            break;
        case 2:
            WifiMenu_KbCursor_MoveLeft(WifiMenu_Kb_GetActiveCursor(kb));
            break;
        case 3:
            WifiMenu_KbCursor_MoveRight(WifiMenu_Kb_GetActiveCursor(kb));
            break;
        default:
            moved = 0;
            break;
        }
        keyCode = WifiMenu_Kb_GetSelectedKeyCode(kb);
        if (!moved || WifiMenu_Kb_IsSelectableKey(kb, keyCode))
            break;
    }
    OV_U32_AT(kb, 164) = 0;
    return moved;
}
