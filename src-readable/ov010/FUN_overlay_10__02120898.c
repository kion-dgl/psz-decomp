// FUN_overlay_10__02120898 - readable. matched: src/ov010/FUN_overlay_10__02120898.c
/* Move the Friend Code 3x6 numeric keypad cursor with wraparound while in entry phase 0. */
#define OV_SELF_02120898
#include "psz_ov010.h"

int WifiMenu_FcInput_MoveCursor(WifiMenuFcInput *fcInput, int unusedArg, unsigned int direction)
{
    int moved;

    if (fcInput->phase)
        return 0;
    moved = 1;
    switch (direction) {
    case 0:
        fcInput->cursorY--;
        if (fcInput->cursorY < 0) {
            fcInput->cursorY = 5;
            moved = 0;
        }
        break;
    case 1:
        fcInput->cursorY++;
        if (fcInput->cursorY >= 6) {
            fcInput->cursorY = 0;
            moved = 0;
        }
        break;
    case 2:
        fcInput->cursorX--;
        if (fcInput->cursorX < 0) {
            fcInput->cursorX = 2;
            moved = 0;
        }
        break;
    case 3:
        fcInput->cursorX++;
        if (fcInput->cursorX >= 3) {
            fcInput->cursorX = 0;
            moved = 0;
        }
        break;
    default:
        moved = 0;
        break;
    }
    return moved;
}
