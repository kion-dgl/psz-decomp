// FUN_overlay_11__0212146c - readable. matched: src/ov011/FUN_overlay_11__0212146c.c
/* Return a pointer to the customization spinner row at index, clamping index to valid bounds. */
#define OV_SELF_0212146C
#include "psz_ov011.h"

CharCreateSpinner *CharCreate_RowListGetRow(CharCreateRowList *list, int row_idx)
{
    if (row_idx < 0)
        row_idx = 0;
    else if (row_idx >= OV_S32(list->count))
        row_idx = OV_S32(list->count) - 1;
    return &list->rows[row_idx];
}
