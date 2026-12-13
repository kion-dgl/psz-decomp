// FUN_overlay_11__02123398 - readable. matched: src/ov011/FUN_overlay_11__02123398.c
/* Forward cancel/backspace input from the name entry panel to the active soft keyboard. */
#define OV_SELF_02123398
#include "psz_ov011.h"

int CharCreate_NamePanelOnCancel(unsigned int *panel)
{
    if (!panel[1]) {
        panel[2] = 1;
        return CharCreate_KbBackspaceOrCancel(CharCreate_KbGetInstance());
    }
    return 0;
}
