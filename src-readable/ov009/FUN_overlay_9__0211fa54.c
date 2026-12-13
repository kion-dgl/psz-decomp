// FUN_overlay_9__0211fa54 - readable. matched: src/ov009/FUN_overlay_9__0211fa54.c
/* Poll controller state to switch dialog pages or emit an action event, then render dialog prompts. */
#include "psz_ov009.h"

int OptionMenu_ConfirmDialogUpdate(char *menu, short *out_event)
{
    int prev_cursor = OV_S32_AT(menu, 4);
    int handled = 0;
    int action_id;
    int next_dialog;

    if (OV9_ENUM_TEST((OV_S32_AT(menu, 104) & 4) == 4)) {
        action_id = OptionMenu_GetActionCode(OptionMenu_GetState());
        next_dialog = OptionMenu_GetActiveDialogIndex();
        if (action_id != -1) {
            if (action_id) {
                if (OptionMenu_IsStateReady()) {
                    out_event[0] = 7;
                    out_event[1] = action_id;
                    handled = 1;
                    OV_S32_AT(menu, 104) = 0;
                }
            } else if (OptionMenu_ConfirmDialogNeedsSwitch(menu, next_dialog))
                OptionMenu_ConfirmDialogLoadRecord(menu, next_dialog);
            else if (OptionMenu_ConfirmDialogNeedsSwitch(menu, OV_S32_AT(menu, 116)))
                OptionMenu_ConfirmDialogLoadRecord(menu, OV_S32_AT(menu, 116));
        }
    }
    switch (OV_S32_AT(menu, 108)) {
    case 3:
    case 7:
    case 8:
    case 9:
        UiV6_PromptSpriteSetVisible(menu + 120, 0);
        break;
    }
    handled |= SubMapHud_RenderStatusIcons(menu, out_event);
    OptionMenu_SetCursorIndex(prev_cursor);
    return handled;
}
