// FUN_overlay_18__021212f0 - readable. matched: src/ov018/FUN_overlay_18__021212f0.c
/* Return the soft keyboard singleton, lazily creating it with default mode if absent. */
#define OV_SELF_021212F0
#include "psz_ov018.h"

void *WirelessMenu_KbGetInstance(void)
{
    if (!g_WirelessMenu_KbGlobals.instance) {
        int default_cfg[2];
        default_cfg[0] = 0;
        default_cfg[1] = -1;
        WirelessMenu_KbCreate(default_cfg);
    }
    return g_WirelessMenu_KbGlobals.instance;
}
