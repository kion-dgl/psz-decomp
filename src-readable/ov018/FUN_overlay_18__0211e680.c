// FUN_overlay_18__0211e680 - readable. matched: src/ov018/FUN_overlay_18__0211e680.c
/* Initialize an option list controller with zero cursor, count, and entry pointer. */
#define OV_SELF_0211E680
#include "psz_ov018.h"

void WirelessMenu_OptionListCtor(WirelessMenuOptionList *list)
{
    list->cursor = 0;
    list->count = 0;
    list->entries = 0;
}
