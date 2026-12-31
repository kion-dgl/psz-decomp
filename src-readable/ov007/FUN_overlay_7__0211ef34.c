// FUN_overlay_7__0211ef34 - readable. matched: src/ov007/FUN_overlay_7__0211ef34.c
/* Emit a cancel/exit event packet carrying the current game state ID and return success. */
#define OV_SELF_0211EF34
#include "psz_ov007.h"

int ResultScreen_ListWidgetOnCancel(void *widget, unsigned short *event_out)
{
    event_out[0] = 12;
    event_out[1] = OV_PTR(unsigned int *, GameStateManager_GetInstance())[4];
    return 1;
}
