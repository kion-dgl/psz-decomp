// FUN_overlay_18__02120e94 - readable. matched: src/ov018/FUN_overlay_18__02120e94.c
/* Move the keyboard cursor left one column, wrapping to the rightmost column from column 0. */
#define OV_SELF_02120E94
#include "psz_ov018.h"

void WirelessMenu_KbCursorMoveLeft(WirelessMenuKbCursor *cursor)
{
    if (cursor->col > 0)
        cursor->col = cursor->col - 1;
    else
        cursor->col = cursor->max_col - 1;
}
