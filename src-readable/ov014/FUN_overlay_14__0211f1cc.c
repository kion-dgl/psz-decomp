// FUN_overlay_14__0211f1cc - readable. matched: src/ov014/FUN_overlay_14__0211f1cc.c
/* Move keyboard cursor in the given direction, skipping empty cells until a valid key lands. */
#define OV_SELF_0211F1CC
#include "psz_ov014.h"

int MainMenu_KbMoveCursor(MainMenuKb *kb, unsigned int direction)
{
    int moved = 1;
    for (;;) {
        int col = MainMenu_KbGetActiveCursor(kb)->col;
        int row = MainMenu_KbGetActiveCursor(kb)->row;
        unsigned int key_code;

        switch (direction) {
        case 0:
            if (!MainMenu_KbHandleUpEdge(kb, col, row))
                MainMenu_KbCursorMoveUp(MainMenu_KbGetActiveCursor(kb));
            break;
        case 1:
            if (!MainMenu_KbHandleDownEdge(kb, col, row))
                MainMenu_KbCursorMoveDown(MainMenu_KbGetActiveCursor(kb));
            break;
        case 2:
            MainMenu_KbCursorMoveLeft(MainMenu_KbGetActiveCursor(kb));
            break;
        case 3:
            MainMenu_KbCursorMoveRight(MainMenu_KbGetActiveCursor(kb));
            break;
        default:
            moved = 0;
            break;
        }
        key_code = MainMenu_KbGetSelectedKeyCode(kb);
        if (!moved || MainMenu_KbIsValidKeyCode(kb, key_code))
            break;
    }
    kb->pending_action = 0;
    return moved;
}
