// FUN_overlay_9__0211f728 - readable. matched: src/ov009/FUN_overlay_9__0211f728.c
/* Poll controller readiness to emit a status-prompt transition event and update its prompt sprites. */
#include "psz_ov009.h"

int OptionMenu_StatusPromptUpdate(char *menu, unsigned short *out_event)
{
    int emitted = 0;
    int action_id;

    if (OV_S32_AT(menu, 112) == 0) {
        action_id = OptionMenu_GetActionCode(OptionMenu_GetState());
        if (OptionMenu_StatusPromptCanTransition(menu, action_id) && OptionMenu_IsStateReady()) {
            out_event[0] = 7;
            out_event[1] = action_id;
            emitted = 1;
            OV_S32_AT(menu, 112) = 1;
        }
    }
    if (OV_S32_AT(menu, 108) != 3)
        UiV6_PromptSpriteSetVisible(menu + 116, 0);
    if (OV_S32_AT(menu, 108) == 0 || OV_S32_AT(menu, 108) == 2)
        UiV6_PromptSpriteSetVisible(menu + 116, 2);
    SubMapHud_RenderStatusIcons(menu, out_event);
    return emitted;
}
