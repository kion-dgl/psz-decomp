// FUN_overlay_18__0211e70c - readable. matched: src/ov018/FUN_overlay_18__0211e70c.c
/* Move the option list cursor down one row, skipping row 5 in restricted mode. */
#define OV_SELF_0211E70C
#include "psz_ov018.h"

void WirelessMenu_OptionListNextRow(WirelessMenuOptionList *list)
{
    ++list->cursor;
    if (g_WirelessMenu_OptionsFlagsData[1] == 1 && list->cursor == 5)
        ++list->cursor;
    if (OV_INT(list->cursor) >= OV_INT(list->count))
        list->cursor = 0;
}
