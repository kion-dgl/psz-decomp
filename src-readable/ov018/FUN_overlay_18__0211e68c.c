// FUN_overlay_18__0211e68c - readable. matched: src/ov018/FUN_overlay_18__0211e68c.c
/* Release the heap-allocated entry buffer owned by an option list. */
#define OV_SELF_0211E68C
#include "psz_ov018.h"

void *WirelessMenu_OptionListDtor(WirelessMenuOptionList *list)
{
    if (list->entries) {
        psz_delete_buf(list->entries);
        list->entries = 0;
    }
    return list;
}
