// FUN_overlay_18__0211e808 - readable. matched: src/ov018/FUN_overlay_18__0211e808.c
/* Emit the cancel transition from the customization panel back to class select or exit. */
#define OV_SELF_0211E808
#include "psz_ov018.h"

int WirelessMenu_CustomizeOnCancel(void *unused_panel, unsigned short *out_event)
{
    out_event[0] = 5;
    out_event[1] = 0;
    if (g_WirelessMenu_OptionsFlags.flags[1] == 1) {
        out_event[0] = 12;
        out_event[1] = 3;
        g_WirelessMenu_OptionsFlags.flags[0] = 2;
        g_WirelessMenu_OptionsFlags.flags[1] = 0;
    }
    return 1;
}
