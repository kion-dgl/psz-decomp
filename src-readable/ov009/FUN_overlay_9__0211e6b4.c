// FUN_overlay_9__0211e6b4 - readable. matched: src/ov009/FUN_overlay_9__0211e6b4.c
/* Record the last highlighted menu cursor index in the global controller. */
#define OV_SELF_0211E6B4
#include "psz_ov009.h"

void OptionMenu_SetCursorIndex(int cursor_idx)
{
    g_OptionMenu_Controller[9] = cursor_idx;
}
