// FUN_overlay_11__0211e868 - readable. matched: src/ov011/FUN_overlay_11__0211e868.c
/* Destruct a keyboard key-code grid and release its cell buffer. */
#define OV_SELF_0211E868
#include "psz_ov011.h"

void *CharCreate_KbGridDtor(CharCreateKbGrid *grid)
{
    if (grid->cells) {
        psz_delete_buf(grid->cells);
        grid->cells = 0;
    }
    return grid;
}
