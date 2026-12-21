// FUN_overlay_11__0211f5e0 - readable. matched: src/ov011/FUN_overlay_11__0211f5e0.c
/* Look up the active keyboard layout ID from the input mode and page index table. */
#define OV_SELF_0211F5E0
#include "psz_ov011.h"

int CharCreate_KbGetLayoutId(CharCreateKb *kb)
{
    int mode = OV_S32(kb->input_mode);
    if (mode >= 0 && mode < 4) {
        int page_idx = kb->active_page;
        if (page_idx >= 0 && page_idx < 2)
            return g_CharCreate_KbModeLayoutTable[mode][page_idx];
    }
    return -1;
}
