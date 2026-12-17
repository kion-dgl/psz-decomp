// FUN_overlay_12__0212d320 - readable. matched: src/ov012/FUN_overlay_12__0212d320.c
/* Test a specific item's discovered bit inside a category catalog grid. */
#define OV_SELF_0212D320
#include "psz_ov012_b.h"

int CityFacB_Catalog_TestGridBit(const unsigned char (*ctx)[3], const struct Rec *record) {
    unsigned char bit = record->bit;
    unsigned int row = record->row;
    unsigned int col = bit / 8U;
    if (col < 3 && row < 4) {
        unsigned char b = ctx[row][col];
        if ((b & OV_U8((1 << (bit & 7)))) == 0) return 0;
        return 1;
    }
    return 0;
}
