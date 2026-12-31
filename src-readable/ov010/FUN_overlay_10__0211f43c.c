// FUN_overlay_10__0211f43c - readable. matched: src/ov010/FUN_overlay_10__0211f43c.c
/* Look up the active character-set ID from the keyboard's input mode and page index. */
#define OV_SELF_0211F43C
#include "psz_ov010.h"

int WifiMenu_Kb_GetCurrentCharsetId(unsigned char *kb)
{
    int inputMode = OV_S32_AT(kb, 0);

    if (inputMode >= 0 && inputMode < 4) {
        int pageIdx = OV_S32_AT(kb, 152);
        if (pageIdx >= 0 && pageIdx < 2)
            return g_WifiMenu_KbModeCharsetTable[inputMode][pageIdx];
    }
    return -1;
}
