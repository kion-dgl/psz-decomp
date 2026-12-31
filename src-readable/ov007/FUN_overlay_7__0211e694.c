// FUN_overlay_7__0211e694 - readable. matched: src/ov007/FUN_overlay_7__0211e694.c
/* Read a bounded entry kind value from the primary session entry table. */
#define OV_SELF_0211E694
#include "psz_ov007.h"

unsigned int ResultScreen_GetEntryKind(int entry_idx)
{
    if (entry_idx < g_ResultScreen_Session[6])
        return g_ResultScreen_EntryKinds[entry_idx];
    return 0;
}
