// FUN_overlay_18__0211e6f4 - readable. matched: src/ov018/FUN_overlay_18__0211e6f4.c
/* Return a pointer to the clamped option range entry at the requested index. */
#define OV_SELF_0211E6F4
#include "psz_ov018.h"

WirelessMenuOptionRange *WirelessMenu_OptionListGet(WirelessMenuOptionList *list, int row_idx)
{
    if (row_idx < 0)
        row_idx = 0;
    else if (row_idx >= OV_INT(list->count))
        row_idx = list->count - 1;
    return list->entries + row_idx;
}
