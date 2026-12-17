// FUN_overlay_18__0211e6a4 - readable. matched: src/ov018/FUN_overlay_18__0211e6a4.c
/* Reallocate the option list entry array, zero all ranges, and set the active cursor. */
#define OV_SELF_0211E6A4
#include "psz_ov018.h"

void WirelessMenu_OptionListResize(WirelessMenuOptionList *list, int row_count, unsigned int start_cursor)
{
    int row_idx;
    if (row_count > 0) {
        list->count = row_count;
        if (list->entries) {
            psz_delete_buf(list->entries);
            list->entries = 0;
        }
        list->entries = OV_PTR(WirelessMenuOptionRange *,
            G10_HeapAllocArray(list->count, 8, 0,
                OV_PTR(WirelessMenuObjFn, OV_U32(g_WirelessMenu_OptionRangeCtorThumb)), 0));
        for (row_idx = 0; row_idx < OV_INT(list->count); row_idx++) {
            WirelessMenuOptionRange *slot = list->entries + row_idx;
            slot->value = 0;
            slot->max_value = 0;
        }
        list->cursor = start_cursor;
    }
}
