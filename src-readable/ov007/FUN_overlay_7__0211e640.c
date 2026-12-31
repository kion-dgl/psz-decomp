// FUN_overlay_7__0211e640 - readable. matched: src/ov007/FUN_overlay_7__0211e640.c
/* Store the selected roster list cursor into the global result-screen session state. */
#define OV_SELF_0211E640
#include "psz_ov007.h"

void ResultScreen_SetRosterCursor(int cursor_index)
{
    g_ResultScreen_Session[2] = cursor_index;
}
