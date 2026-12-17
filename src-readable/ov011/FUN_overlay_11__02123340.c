// FUN_overlay_11__02123340 - readable. matched: src/ov011/FUN_overlay_11__02123340.c
/* Forward directional input from the name entry panel to the active soft keyboard. */
#define OV_SELF_02123340
#include "psz_ov011.h"

int CharCreate_NamePanelOnMove(unsigned int *panel, unsigned int event_unused, unsigned int dir)
{
    if (!panel[1]) {
        panel[2] = 1;
        return CharCreate_KbMoveCursor(CharCreate_KbGetInstance(), dir);
    }
    return 0;
}
