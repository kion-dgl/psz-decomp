// FUN_overlay_18__02120eb8 - readable. matched: src/ov018/FUN_overlay_18__02120eb8.c
/* Construct a 2D keyboard cell grid and optionally copy initial cell key codes. */
#define OV_SELF_02120EB8
#include "psz_ov018.h"

#ifdef __cplusplus
extern "C" {
#endif

WirelessMenuKbGrid *WirelessMenu_KbGridCtor(WirelessMenuKbGrid *grid, int width, int height,
                                            unsigned short *initial_cells)
{
    grid->cells = 0;
    grid->width = width;
    grid->height = height;
    unsigned int total_cells = OV_U32(width) * OV_U32(height);
    grid->cells = OV_PTR(unsigned short *, psz_new_array(total_cells * 2));
    if (initial_cells) {
        int cell_count = width * height;
        for (int cell_idx = 0; cell_idx < cell_count; cell_idx++)
            grid->cells[cell_idx] = initial_cells[cell_idx];
    }
    return grid;
}

#ifdef __cplusplus
}
#endif
