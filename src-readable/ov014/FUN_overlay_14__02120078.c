// FUN_overlay_14__02120078 - readable. matched: src/ov014/FUN_overlay_14__02120078.c
/* Return the global character preview stage singleton pointer. */
#define OV_SELF_02120078
#include "psz_ov014.h"

void *MainMenu_PreviewGetInstance(void)
{
    return g_MainMenu_PreviewSlot.preview_slot;
}
