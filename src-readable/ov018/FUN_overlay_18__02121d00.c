// FUN_overlay_18__02121d00 - readable. matched: src/ov018/FUN_overlay_18__02121d00.c
/* Transition cursor focus between the top row of the main grid and the bottom action bar on Up. */
#define OV_SELF_02121D00
#include "psz_ov018.h"

int WirelessMenu_KbHandleUpEdge(char *kb, int col, int row)
{
    int transitioned = 0, cur_col;
    switch (OV_S32_AT(kb, 148)) {
    case 0:
        if (row == 0) {
            if (col >= 0 && col < 5) {
                OV_S32_AT(kb, 148) = 1;
                WirelessMenu_KbCursorSetCol(WirelessMenu_KbGetActiveCursor(kb), 0);
                WirelessMenu_KbCursorSetRow(WirelessMenu_KbGetActiveCursor(kb), 0);
                transitioned = 1;
            } else if (col >= 5 && col < 10) {
                OV_S32_AT(kb, 148) = 1;
                WirelessMenu_KbCursorSetCol(WirelessMenu_KbGetActiveCursor(kb), 1);
                WirelessMenu_KbCursorSetRow(WirelessMenu_KbGetActiveCursor(kb), 0);
                transitioned = 1;
            }
        }
        break;
    case 1:
        if (col == 0) {
            OV_S32_AT(kb, 148) = 0;
            WirelessMenu_KbCursorSetRow(WirelessMenu_KbGetActiveCursor(kb), 4);
            cur_col = WirelessMenu_KbGetActiveCursor(kb)->col;
            if (cur_col >= 5 && cur_col < 10)
                WirelessMenu_KbCursorSetCol(WirelessMenu_KbGetActiveCursor(kb), 0);
            transitioned = 1;
        } else {
            OV_S32_AT(kb, 148) = 0;
            WirelessMenu_KbCursorSetRow(WirelessMenu_KbGetActiveCursor(kb), 4);
            cur_col = WirelessMenu_KbGetActiveCursor(kb)->col;
            if (cur_col >= 0 && cur_col < 5)
                WirelessMenu_KbCursorSetCol(WirelessMenu_KbGetActiveCursor(kb), 5);
            transitioned = 1;
        }
        break;
    }
    return transitioned;
}
