// FUN_overlay_11__0211f674 - readable. matched: src/ov011/FUN_overlay_11__0211f674.c
/* Transition the keyboard cursor between main grid top edge and the action bar on up movement. */
#define OV_SELF_0211F674
#include "psz_ov011.h"

int CharCreate_KbHandleUpEdge(CharCreateKb *kb, int col, int row)
{
    int handled = 0;
    int saved_col;

    switch (kb->active_zone) {
    case 0:
        if (row == 0) {
            if (col >= 0 && col < 5) {
                kb->active_zone = 1;
                CharCreate_KbCursorSetCol(CharCreate_KbGetActiveCursor(kb), 0);
                CharCreate_KbCursorSetRow(CharCreate_KbGetActiveCursor(kb), 0);
                handled = 1;
            } else if (col >= 5 && col < 10) {
                kb->active_zone = 1;
                CharCreate_KbCursorSetCol(CharCreate_KbGetActiveCursor(kb), 1);
                CharCreate_KbCursorSetRow(CharCreate_KbGetActiveCursor(kb), 0);
                handled = 1;
            }
        }
        break;
    case 1:
        if (col == 0) {
            kb->active_zone = 0;
            CharCreate_KbCursorSetRow(CharCreate_KbGetActiveCursor(kb), 4);
            saved_col = CharCreate_KbGetActiveCursor(kb)->col;
            if (saved_col >= 5 && saved_col < 10)
                CharCreate_KbCursorSetCol(CharCreate_KbGetActiveCursor(kb), 0);
            handled = 1;
        } else {
            kb->active_zone = 0;
            CharCreate_KbCursorSetRow(CharCreate_KbGetActiveCursor(kb), 4);
            saved_col = CharCreate_KbGetActiveCursor(kb)->col;
            if (saved_col >= 0 && saved_col < 5)
                CharCreate_KbCursorSetCol(CharCreate_KbGetActiveCursor(kb), 5);
            handled = 1;
        }
        break;
    }
    return handled;
}
