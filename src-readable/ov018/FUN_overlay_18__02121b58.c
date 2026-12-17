// FUN_overlay_18__02121b58 - readable. matched: src/ov018/FUN_overlay_18__02121b58.c
/* Move the soft keyboard cursor in the requested direction until landing on a valid key cell. */
#define OV_SELF_02121B58
#include "psz_ov018.h"

int WirelessMenu_KbMoveCursor(int *kb_words, unsigned int direction)
{
    int moved = 1;
    unsigned int key_code;
    do {
        int col = WirelessMenu_KbGetActiveCursor(kb_words)->col;
        int row = WirelessMenu_KbGetActiveCursor(kb_words)->row;
        switch (direction) {
        case 0:
            if (!WirelessMenu_KbHandleUpEdge(kb_words, col, row))
                WirelessMenu_KbCursorMoveUp(WirelessMenu_KbGetActiveCursor(kb_words));
            break;
        case 1:
            if (!WirelessMenu_KbHandleDownEdge(kb_words, col, row))
                WirelessMenu_KbCursorMoveDown(WirelessMenu_KbGetActiveCursor(kb_words));
            break;
        case 2:
            WirelessMenu_KbCursorMoveLeft(WirelessMenu_KbGetActiveCursor(kb_words));
            break;
        case 3:
            WirelessMenu_KbCursorMoveRight(WirelessMenu_KbGetActiveCursor(kb_words));
            break;
        default:
            moved = 0;
            break;
        }
        key_code = WirelessMenu_KbGetSelectedKeyCode(kb_words);
    } while (moved && !WirelessMenu_KbIsValidKeyCode(kb_words, key_code));
    kb_words[41] = 0;
    return moved;
}
