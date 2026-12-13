// FUN_overlay_7__0211ef48 - readable. matched: src/ov007/FUN_overlay_7__0211ef48.c
/* Poll toggle inputs, update the scroll list, refresh the detail panel on change, and publish cursor. */
#define OV_SELF_0211EF48
#include "psz_ov007.h"

int ResultScreen_ListWidgetUpdate(int *widget, void *input_ctx)
{
    int needs_refresh = 0;
    int update_status;
    int selected_id;
    void *detail_panel;

    if (Pad_IsRepeatPressed(2048)) {
        ResultScreen_RequestToggleFlagA();
        needs_refresh = 1;
    }
    if (Pad_IsRepeatPressed(1024))
        ResultScreen_RequestToggleFlagB();
    update_status = ScrollListUi_Update(widget, input_ctx);
    selected_id = widget[1];
    if (widget[30] != selected_id) {
        widget[30] = selected_id;
        detail_panel = ResultScreen_GetDetailPanel();
        if (detail_panel)
            ResultScreen_DetailPanelShowEntry(detail_panel, selected_id);
    }
    if (needs_refresh)
        widget[25] |= 1;
    ResultScreen_SetRosterCursor(selected_id);
    return update_status;
}
