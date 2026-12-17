// FUN_overlay_11__02121580 - readable. matched: src/ov011/FUN_overlay_11__02121580.c
/* Handle cancel input on the customization panel, returning to race/class select or exiting Dressing Room. */
#define OV_SELF_02121580
#include "psz_ov011.h"

int CharCreate_CustomizeOnCancel(void *panel_unused, unsigned short *out_event)
{
    out_event[0] = 5;
    out_event[1] = 0;
    if (g_CharCreate_ModeFlags[1] == 1) {
        out_event[0] = 12;
        out_event[1] = 3;
        g_CharCreate_ModeFlags[0] = 2;
    }
    return 1;
}
