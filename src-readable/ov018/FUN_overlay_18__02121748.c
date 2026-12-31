// FUN_overlay_18__02121748 - readable. matched: src/ov018/FUN_overlay_18__02121748.c
/* Return the active keyboard key grid for either the main character region or bottom action bar. */
#define OV_SELF_02121748
#include "psz_ov018.h"

unsigned int WirelessMenu_KbGetActiveGrid(unsigned int *kb_words)
{
    int region = OV_INT(kb_words[37]);
    if (region == 0) {
        int page_slot = OV_INT(kb_words[38]);
        if (page_slot >= 0 && page_slot < 2)
            return OV_U32(OV_PTR(WirelessMenuKbPageEntry *, kb_words + 3)[page_slot].grid);
    } else if (region == 1)
        return kb_words[15];
    return 0;
}
