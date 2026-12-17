// FUN_overlay_14__0211eef8 - readable. matched: src/ov014/FUN_overlay_14__0211eef8.c
/* Return the sprite handle matching the active keyboard layout and shift/variant state. */
#define OV_SELF_0211EEF8
#include "psz_ov014.h"

int MainMenu_KbGetActiveSprite(MainMenuKb *kb)
{
    int page_idx;
    switch (MainMenu_KbGetLayoutId(kb)) {
    case 0:
        return kb->sprite_handles[0];
    case 1:
        return kb->sprite_handles[3];
    case 2:
    case 4:
        page_idx = kb->active_page;
        if (page_idx >= 0 && page_idx < 2) {
            if (kb->page_entries[page_idx].variant_idx != 1)
                return kb->sprite_handles[1];
            return kb->sprite_handles[3];
        }
        return -1;
    case 3:
        return kb->sprite_handles[2];
    case 5:
        return kb->sprite_handles[2];
    }
    return -1;
}
