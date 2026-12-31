// FUN_overlay_15__0211f438 - readable. matched: src/ov015/FUN_overlay_15__0211f438.c
/* Select a compatible AOSS access-point entry from the scan list. */
#define OV_SELF_0211F438
#include "psz_ov015_a.h"

int WifiPlayA_AossSelectApRecord(WifiPlayA_RecList_0211F438 *list)
{
    int status_code = 0;
    int matches = 0;
    unsigned int count = list->count;
    int i;

    if (count == 0) {
        return 5;
    }
    if (count > 64)
        count = 64;
    for (i = 0; i < (int)count; i++) {
        if (list->recs[i].flags & 1) {
            if (list->recs[i].len == WifiPlayA_StrLen(g_WifiPlayA_AossDefaultSsid)) {
                if (WifiPlayA_MemCmp(list->recs[i].name, g_WifiPlayA_AossDefaultSsid, WifiPlayA_StrLen(g_WifiPlayA_AossDefaultSsid)) == 0)
                    matches++;
            }
        }
    }
    if (matches > 1)
        status_code = 4;
    if (matches == 0)
        status_code = 5;
    return status_code;
}
