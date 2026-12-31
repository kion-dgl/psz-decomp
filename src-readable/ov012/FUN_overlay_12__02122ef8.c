// FUN_overlay_12__02122ef8 - readable. matched: src/ov012/FUN_overlay_12__02122ef8.c
/* Read a keycode halfword from a bounds-checked (x, y) grid cell. */
#define OV_SELF_02122EF8
#include "psz_ov012_a.h"

unsigned short CityFacA_KeyGridGetCell(CityFacA_Grid_02122EF8 *g, int x, int y) {
    unsigned short *p = g->data;
    if (p == 0) return 0xffff;
    if (x >= 0 && x <= g->w && y >= 0 && y <= g->h)
        return p[(unsigned short)(x + y * g->w)];
    return 0xffff;
}
