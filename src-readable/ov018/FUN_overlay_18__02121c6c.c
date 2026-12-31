// FUN_overlay_18__02121c6c - readable. matched: src/ov018/FUN_overlay_18__02121c6c.c
/* Look up the layout page ID for the keyboard's active mode and page slot. */
#define OV_SELF_02121C6C
#include "psz_ov018.h"

int WirelessMenu_KbGetLayoutId(unsigned char *kb)
{
    int kb_mode = OV_S32_AT(kb, 0);
    if (kb_mode >= 0 && kb_mode < 4) {
        int page_slot = OV_S32_AT(kb, 152);
        if (page_slot >= 0 && page_slot < 2)
            return g_WirelessMenu_KbModeLayoutTable[kb_mode][page_slot];
    }
    return -1;
}
