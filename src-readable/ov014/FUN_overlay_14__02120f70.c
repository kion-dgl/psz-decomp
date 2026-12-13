// FUN_overlay_14__02120f70 - readable. matched: src/ov014/FUN_overlay_14__02120f70.c
/* Handle cancel on the character selection panel by emitting a return-to-title/prev event. */
#define OV_SELF_02120F70
#include "psz_ov014.h"

int MainMenu_CharSelectOnCancel(void *panel_unused, unsigned short *out_event)
{
    out_event[0] = 11;
    out_event[1] = 0;
    return 1;
}
