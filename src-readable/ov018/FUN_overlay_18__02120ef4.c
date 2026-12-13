// FUN_overlay_18__02120ef4 - readable. matched: src/ov018/FUN_overlay_18__02120ef4.c
/* Release the heap-allocated cell array owned by a keyboard grid. */
#define OV_SELF_02120EF4
#include "psz_ov018.h"

void *WirelessMenu_KbGridDtor(WirelessMenuKbGrid *grid)
{
    if (grid->cells) {
        psz_delete_buf(grid->cells);
        grid->cells = 0;
    }
    return grid;
}
