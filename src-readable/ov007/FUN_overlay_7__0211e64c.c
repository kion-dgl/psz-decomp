// FUN_overlay_7__0211e64c - readable. matched: src/ov007/FUN_overlay_7__0211e64c.c
/* Store the selected action menu cursor into the global result-screen session state. */
#define OV_SELF_0211E64C
#include "psz_ov007.h"

void ResultScreen_SetActionCursor(int cursor_index)
{
    g_ResultScreen_Session[1] = cursor_index;
}
