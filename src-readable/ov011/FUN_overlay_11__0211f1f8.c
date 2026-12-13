// FUN_overlay_11__0211f1f8 - readable. matched: src/ov011/FUN_overlay_11__0211f1f8.c
/* Return the sprite handle matching the active soft keyboard layout and shift variant. */
#define OV_SELF_0211F1F8
#include "psz_ov011.h"

int CharCreate_KbGetActiveSprite(CharCreateKb *kb)
{
    int page_idx;
    switch (CharCreate_KbGetLayoutId(kb)) {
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
