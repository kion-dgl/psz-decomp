// FUN_overlay_7__0211e6b0 - readable. matched: src/ov007/FUN_overlay_7__0211e6b0.c
/* Read a bounded secondary flag value from the session entry attribute table. */
#define OV_SELF_0211E6B0
#include "psz_ov007.h"

unsigned int ResultScreen_GetEntryFlags(int entry_idx)
{
    if (entry_idx < g_ResultScreen_Session[6])
        return g_ResultScreen_EntryFlags[entry_idx];
    return 0;
}
