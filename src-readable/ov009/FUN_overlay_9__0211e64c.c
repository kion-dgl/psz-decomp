// FUN_overlay_9__0211e64c - readable. matched: src/ov009/FUN_overlay_9__0211e64c.c
/* Map the current controller state to its active dialog record index, or ~0U if none. */
#define OV_SELF_0211E64C
#include "psz_ov009.h"

unsigned int OptionMenu_GetActiveDialogIndex(void)
{
    switch (g_OptionMenu_Controller[0]) {
    case 0:
        return g_OptionMenu_Controller[1];
    case 14:
    case 15:
        return 9;
    default:
        return ~0U;
    }
}
