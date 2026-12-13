// FUN_overlay_7__0211eee8 - readable. matched: src/ov007/FUN_overlay_7__0211eee8.c
/* Resolve the selected roster entry via vtable slot 6 and emit a selection event in game state 5. */
#define OV_SELF_0211EEE8
#include "psz_ov007.h"

#ifdef __cplusplus
extern "C" {
#endif

int ResultScreen_ListWidgetOnConfirm(ResultScreenListInterface *widget, char *event_out)
{
    char *base = OV_CPTR(widget);
    char *record;
    int entry_id;
    int entry_kind;

    if (OV_S32_AT(base, 96) > 0) {
        entry_id = OV_S32_AT(base, 4);
        record = widget->get_record(entry_id);
        if (record) {
            entry_kind = OV_S32(ResultScreen_GetEntryKind(entry_id));
            if (OV_S32_AT(GameStateManager_GetInstance(), 16) == 5) {
                if (!OV_S8_AT(record, 0) || entry_kind == 4) {
                    OV_S16_AT(event_out, 0) = 5;
                    OV_S16_AT(event_out, 2) = 1;
                    OV_S32_AT(event_out, 4) = OV_S32_AT(base, 4);
                    return 1;
                }
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
