// FUN_overlay_18__02121c18 - readable. matched: src/ov018/FUN_overlay_18__02121c18.c
/* Set the keyboard cursor's column index when within its configured column bound. */
#define OV_SELF_02121C18
#include "psz_ov018.h"

void WirelessMenu_KbCursorSetCol(WirelessMenuKbCursor *cursor, ov_s32 col)
{
    if (col >= 0 && col < cursor->max_col)
        cursor->col = col;
}
