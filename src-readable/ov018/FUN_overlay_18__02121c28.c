// FUN_overlay_18__02121c28 - readable. matched: src/ov018/FUN_overlay_18__02121c28.c
/* Set the keyboard cursor's row index when within its configured row bound. */
#define OV_SELF_02121C28
#include "psz_ov018.h"

void WirelessMenu_KbCursorSetRow(WirelessMenuKbCursor *cursor, ov_s32 row)
{
    if (row >= 0 && row < cursor->max_row)
        cursor->row = row;
}
