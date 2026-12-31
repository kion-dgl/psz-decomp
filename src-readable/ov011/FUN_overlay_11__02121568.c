// FUN_overlay_11__02121568 - readable. matched: src/ov011/FUN_overlay_11__02121568.c
/* Handle confirm input on the customization panel, advancing to name entry when OK (row 6) is selected. */
#define OV_SELF_02121568
#include "psz_ov011.h"

int CharCreate_CustomizeOnConfirm(CharCreateCustomizePanel *panel, unsigned short *out_event)
{
    if (panel->rows.selected == 6u) {
        out_event[0] = 5;
        out_event[1] = 2;
        return 1;
    }
    return 0;
}
