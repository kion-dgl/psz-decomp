// FUN_overlay_11__0211f4cc - readable. matched: src/ov011/FUN_overlay_11__0211f4cc.c
/* Move the soft keyboard cursor in the requested direction until landing on a valid key. */
#define OV_SELF_0211F4CC
#include "psz_ov011.h"

int CharCreate_KbMoveCursor(CharCreateKb *kb, unsigned int direction)
{
    int moved_ok = 1;
    for (;;) {
        int col = CharCreate_KbGetActiveCursor(kb)->col;
        int row = CharCreate_KbGetActiveCursor(kb)->row;
        unsigned int key_code;
        switch (direction) {
        case 0:
            if (!CharCreate_KbHandleUpEdge(kb, col, row))
                CharCreate_KbCursorMoveUp(CharCreate_KbGetActiveCursor(kb));
            break;
        case 1:
            if (!CharCreate_KbHandleDownEdge(kb, col, row))
                CharCreate_KbCursorMoveDown(CharCreate_KbGetActiveCursor(kb));
            break;
        case 2:
            CharCreate_KbCursorMoveLeft(CharCreate_KbGetActiveCursor(kb));
            break;
        case 3:
            CharCreate_KbCursorMoveRight(CharCreate_KbGetActiveCursor(kb));
            break;
        default:
            moved_ok = 0;
            break;
        }
        key_code = CharCreate_KbGetSelectedKeyCode(kb);
        if (!moved_ok || CharCreate_KbIsValidKeyCode(kb, key_code))
            break;
    }
    kb->pending_action = 0;
    return moved_ok;
}
