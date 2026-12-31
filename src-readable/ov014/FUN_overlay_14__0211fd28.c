// FUN_overlay_14__0211fd28 - readable. matched: src/ov014/FUN_overlay_14__0211fd28.c
/* Allocate a 2D halfword keycode grid and optionally copy initial cell values. */
#define OV_SELF_0211FD28
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

MainMenuKbGrid *MainMenu_KbGridCtor(MainMenuKbGrid *grid, int width, int height, unsigned short *init_cells)
{
    unsigned int cell_count;
    grid->cells = 0;
    grid->width = width;
    grid->height = height;
    cell_count = OV_U32(width) * OV_U32(height);
    grid->cells = OV_PTR(unsigned short *, psz_new_array(cell_count * 2u));
    if (init_cells) {
        int total = width * height;
        for (int idx = 0; idx < total; idx++)
            grid->cells[idx] = init_cells[idx];
    }
    return grid;
}

#ifdef __cplusplus
}
#endif
