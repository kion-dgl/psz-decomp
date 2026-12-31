// FUN_overlay_10__0211e868 - readable. matched: src/ov010/FUN_overlay_10__0211e868.c
/* Free the allocated halfword buffer of a keyboard key grid and clear its pointer. */
#define OV_SELF_0211E868
#include "psz_ov010.h"

WifiMenuKbKeyGrid *WifiMenu_KbKeyGrid_Dtor(WifiMenuKbKeyGrid *grid)
{
    if (grid->cells) {
        psz_delete_buf(grid->cells);
        grid->cells = 0;
    }
    return grid;
}
