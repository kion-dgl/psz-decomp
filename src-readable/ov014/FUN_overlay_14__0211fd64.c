// FUN_overlay_14__0211fd64 - readable. matched: src/ov014/FUN_overlay_14__0211fd64.c
/* Free the keycode grid cell array if allocated and clear its pointer. */
#define OV_SELF_0211FD64
#include "psz_ov014.h"

void *MainMenu_KbGridDtor(MainMenuKbGrid *grid)
{
    if (grid->cells) {
        psz_delete_buf(grid->cells);
        grid->cells = 0;
    }
    return grid;
}
