// FUN_overlay_7__0211e670 - readable. matched: src/ov007/FUN_overlay_7__0211e670.c
/* Resolve a bounded session entry index to its resident Wi-Fi roster record pointer. */
#define OV_SELF_0211E670
#include "psz_ov007.h"

void *ResultScreen_GetRosterRecord(int entry_idx)
{
    if (entry_idx < g_ResultScreen_Session[6])
        return WifiRoster_GetRecordByIndex(g_ResultScreen_RosterIds[entry_idx]);
    return 0;
}
