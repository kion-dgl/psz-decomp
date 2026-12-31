// FUN_overlay_11__0211e82c - readable. matched: src/ov011/FUN_overlay_11__0211e82c.c
/* Construct a keyboard key-code grid, allocating its cell buffer and optionally copying initial cells. */
#define OV_SELF_0211E82C
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

CharCreateKbGrid *CharCreate_KbGridCtor(CharCreateKbGrid *grid, int width, int height,
                                        unsigned short *init_cells)
{
    grid->cells = 0;
    grid->width = width;
    grid->height = height;
    unsigned int total_cells = OV_U32(width) * OV_U32(height);
    grid->cells = OV_PTR(unsigned short *, psz_new_array(total_cells * 2u));
    if (init_cells) {
        int count = width * height;
        for (int idx = 0; idx < count; idx++)
            grid->cells[idx] = init_cells[idx];
    }
    return grid;
}

#ifdef __cplusplus
}
#endif
