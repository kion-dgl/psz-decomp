// FUN_overlay_9__0211e670 - readable. matched: src/ov009/FUN_overlay_9__0211e670.c
/* Look up a 24-byte dialog descriptor record by index [0, 13), or return the fallback entry. */
#define OV_SELF_0211E670
#include "psz_ov009.h"

void *OptionMenu_GetDialogRecord(int dialog_idx)
{
    if (dialog_idx >= 0 && dialog_idx < 13)
        return g_OptionMenu_DialogRecordTable + 24 * dialog_idx;
    return g_OptionMenu_FallbackDialogRecord;
}
