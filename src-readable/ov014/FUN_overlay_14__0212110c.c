// FUN_overlay_14__0212110c - readable. matched: src/ov014/FUN_overlay_14__0212110c.c
/* Handle cancel on the main mode select panel by emitting a back-to-character-select event. */
#define OV_SELF_0212110C
#include "psz_ov014.h"

int MainMenu_ModeSelectOnCancel(void *panel_unused, unsigned short *out_event)
{
    out_event[0] = 4;
    out_event[1] = 0;
    return 1;
}
