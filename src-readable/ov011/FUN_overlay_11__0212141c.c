// FUN_overlay_11__0212141c - readable. matched: src/ov011/FUN_overlay_11__0212141c.c
/* Allocate and zero-initialize the customization spinner row array with the given count and selection. */
#define OV_SELF_0212141C
#include "psz_ov011.h"

void CharCreate_RowListAlloc(CharCreateRowList *list, int row_count, unsigned int init_selected)
{
    int row_idx;
    if (row_count > 0) {
        list->count = OV_U32(row_count);
        if (list->rows) {
            psz_delete_buf(list->rows);
            list->rows = 0;
        }
        list->rows = OV_PTR(CharCreateSpinner *,
                            G10_HeapAllocArray(list->count, 8, 0,
                                               OV_PTR(CharCreateCtorFn, g_CharCreate_SpinnerCtorThumb), 0));
        for (row_idx = 0; row_idx < OV_S32(list->count); row_idx++) {
            CharCreateSpinner *entry = &list->rows[row_idx];
            entry->value = 0;
            entry->max_val = 0;
        }
        list->selected = init_selected;
    }
}
