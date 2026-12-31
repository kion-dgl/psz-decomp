// FUN_overlay_18__0211e738 - readable. matched: src/ov018/FUN_overlay_18__0211e738.c
/* Move the option list cursor up one row, skipping row 5 in restricted mode. */
#define OV_SELF_0211E738
#include "psz_ov018.h"

void WirelessMenu_OptionListPrevRow(WirelessMenuOptionList *list)
{
    --list->cursor;
    if (g_WirelessMenu_OptionsFlagsRaw[1] == 1 && list->cursor == 5)
        --list->cursor;
    if (OV_INT(list->cursor) < 0)
        list->cursor = list->count - 1;
}
