// FUN_overlay_14__0211edc0 - readable. matched: src/ov014/FUN_overlay_14__0211edc0.c
/* Return the active keycode grid pointer for the current keyboard zone and page. */
#define OV_SELF_0211EDC0
#include "psz_ov014.h"

void *MainMenu_KbGetActiveGrid(MainMenuKb *kb)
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
