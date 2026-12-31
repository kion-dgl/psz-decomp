// FUN_overlay_10__0211f5a8 - readable. matched: src/ov010/FUN_overlay_10__0211f5a8.c
/* Transition the keyboard cursor between the main grid and bottom bar on downward movement. */
#define OV_SELF_0211F5A8
#include "psz_ov010.h"

int WifiMenu_Kb_HandleWrapDown(int *kb, int col, int row)
{
    int wrapped = 0;
    int savedCol;

    switch (kb[37]) {
    case 0:
        if (row == 4) {
            if (col >= 0 && col < 5) {
                kb[37] = 1;
                WifiMenu_KbCursor_SetX(WifiMenu_Kb_GetActiveCursor(kb), 0);
                WifiMenu_KbCursor_SetY(WifiMenu_Kb_GetActiveCursor(kb), 0);
                wrapped = 1;
            } else if (col >= 5 && col < 10) {
                kb[37] = 1;
                WifiMenu_KbCursor_SetX(WifiMenu_Kb_GetActiveCursor(kb), 1);
                WifiMenu_KbCursor_SetY(WifiMenu_Kb_GetActiveCursor(kb), 0);
                wrapped = 1;
            }
        }
        break;
    case 1:
        if (col == 0) {
            kb[37] = 0;
            WifiMenu_KbCursor_SetY(WifiMenu_Kb_GetActiveCursor(kb), 0);
            savedCol = WifiMenu_Kb_GetActiveCursor(kb)->curX;
            if (savedCol >= 5 && savedCol < 10)
                WifiMenu_KbCursor_SetX(WifiMenu_Kb_GetActiveCursor(kb), 0);
            wrapped = 1;
        } else {
            kb[37] = 0;
            WifiMenu_KbCursor_SetY(WifiMenu_Kb_GetActiveCursor(kb), 0);
            savedCol = WifiMenu_Kb_GetActiveCursor(kb)->curX;
            if (savedCol >= 0 && savedCol < 5)
                WifiMenu_KbCursor_SetX(WifiMenu_Kb_GetActiveCursor(kb), 5);
            wrapped = 1;
        }
        break;
    }
    return wrapped;
}
