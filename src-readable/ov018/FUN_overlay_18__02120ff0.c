// FUN_overlay_18__02120ff0 - readable. matched: src/ov018/FUN_overlay_18__02120ff0.c
/* Destroy and free the soft keyboard singleton if present. */
#define OV_SELF_02120FF0
#include "psz_ov018.h"

void WirelessMenu_KbDestroy(void)
{
    void *kb = g_WirelessMenu_KbGlobals.instance;
    if (kb) {
        if (kb) {
            WirelessMenu_KbDtor(kb);
            psz_delete(kb);
        }
        g_WirelessMenu_KbGlobals.instance = 0;
    }
}
