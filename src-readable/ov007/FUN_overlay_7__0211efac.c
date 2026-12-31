// FUN_overlay_7__0211efac - readable. matched: src/ov007/FUN_overlay_7__0211efac.c
/* Virtual thunk forwarding a roster entry lookup to ResultScreen_GetRosterRecord. */
#define OV_SELF_0211EFAC
#include "psz_ov007.h"

void *ResultScreen_ListWidgetGetRecord(void *widget, int entry_idx)
{
    return ResultScreen_GetRosterRecord(entry_idx);
}
