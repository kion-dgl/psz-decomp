// FUN_overlay_12__02134550 - readable. matched: src/ov012/FUN_overlay_12__02134550.c
/* Resolve the category sub-table in the shop price NARC for a given 4-byte item key. */
#define OV_SELF_02134550
#include "psz_ov012_c.h"

void *CityFacC_ShopStock_FindPriceCategory(unsigned char *self, unsigned char *key)
{
    int in_col_bounds, col_non_neg, in_row_bounds;
    Table *table;
    int row, column;
    if (*(Table **)(self + 20)) {
        int category = key[0];
        if (category >= 0 && category <= 3) {
            column = key[1];
            row = CityFacC_ShopStock_IsSpecialWeapon(key) ? 0 : key[3];
            table = *(Table **)(self + 20) + category;
            in_col_bounds = 0;
            col_non_neg = 0;
            in_row_bounds = 0;
            if (row < 0) goto bounds_done; /* note: measured branch layout */
            if (row >= table->rows) goto bounds_done; /* note: measured branch layout */
            in_row_bounds = 1;
        bounds_done: /* note: measured branch layout */
            if (in_row_bounds && column >= 0) col_non_neg = 1;
            if (col_non_neg && column < table->columns) in_col_bounds = 1;
            if (in_col_bounds) return table->entries + 8 * (row * table->columns + column);
        }
    }
    return g_CityFacC_PriceCatFallback;
}
