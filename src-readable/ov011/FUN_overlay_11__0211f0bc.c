// FUN_overlay_11__0211f0bc - readable. matched: src/ov011/FUN_overlay_11__0211f0bc.c
/* Return the active keyboard key-code grid for either the main key zone or action bar. */
#define OV_SELF_0211F0BC
#include "psz_ov011.h"

void *CharCreate_KbGetActiveGrid(CharCreateKb *kb)
{
    int zone = kb->active_zone;
    if (zone == 0) {
        int page_idx = kb->active_page;
        if (page_idx >= 0 && page_idx < 2)
            return kb->page_entries[page_idx].grid;
    } else if (zone == 1)
        return kb->action_bar_entry.grid;
    return 0;
}
