// FUN_overlay_14__0211f374 - readable. matched: src/ov014/FUN_overlay_14__0211f374.c
/* Handle Up navigation transitions between the main key grid top row and bottom action bar. */
#define OV_SELF_0211F374
#include "psz_ov014.h"

int MainMenu_KbHandleUpEdge(MainMenuKb *kb, int col_idx, int row_idx)
{
    int transitioned = 0;
    int prev_col;

    switch (kb->active_zone) {
    case 0:
        if (row_idx == 0) {
            if (col_idx >= 0 && col_idx < 5) {
                kb->active_zone = 1;
                MainMenu_KbCursorSetCol(MainMenu_KbGetActiveCursor(kb), 0);
                MainMenu_KbCursorSetRow(MainMenu_KbGetActiveCursor(kb), 0);
                transitioned = 1;
            } else if (col_idx >= 5 && col_idx < 10) {
                kb->active_zone = 1;
                MainMenu_KbCursorSetCol(MainMenu_KbGetActiveCursor(kb), 1);
                MainMenu_KbCursorSetRow(MainMenu_KbGetActiveCursor(kb), 0);
                transitioned = 1;
            }
        }
        break;
    case 1:
        if (col_idx == 0) {
            kb->active_zone = 0;
            MainMenu_KbCursorSetRow(MainMenu_KbGetActiveCursor(kb), 4);
            prev_col = MainMenu_KbGetActiveCursor(kb)->col;
            if (prev_col >= 5 && prev_col < 10)
                MainMenu_KbCursorSetCol(MainMenu_KbGetActiveCursor(kb), 0);
            transitioned = 1;
        } else {
            kb->active_zone = 0;
            MainMenu_KbCursorSetRow(MainMenu_KbGetActiveCursor(kb), 4);
            prev_col = MainMenu_KbGetActiveCursor(kb)->col;
            if (prev_col >= 0 && prev_col < 5)
                MainMenu_KbCursorSetCol(MainMenu_KbGetActiveCursor(kb), 5);
            transitioned = 1;
        }
        break;
    }
    return transitioned;
}
