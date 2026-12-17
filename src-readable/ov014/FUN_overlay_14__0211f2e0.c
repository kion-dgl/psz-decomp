// FUN_overlay_14__0211f2e0 - readable. matched: src/ov014/FUN_overlay_14__0211f2e0.c
/* Look up the keyboard layout ID from input mode and active page index, or return -1. */
#define OV_SELF_0211F2E0
#include "psz_ov014.h"

int MainMenu_KbGetLayoutId(MainMenuKb *kb)
{
    int mode = OV_S32(kb->input_mode);
    if (mode >= 0 && mode < 4) {
        int page = kb->active_page;
        if (page >= 0 && page < 2)
            return g_MainMenu_KbModeLayoutTable[mode][page];
    }
    return -1;
}
