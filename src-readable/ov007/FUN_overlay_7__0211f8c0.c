// FUN_overlay_7__0211f8c0 - readable. matched: src/ov007/FUN_overlay_7__0211f8c0.c
/* Handle confirm input in root and confirmation states, queueing transitions or emitting events. */
#define OV_SELF_0211F8C0
#include "psz_ov007.h"

int ResultScreen_ActionMenuOnConfirm(char *menu, char *event_out)
{
    int cur_state = OV_S32_AT(menu, 156);

    if (cur_state == 0) {
        switch (ResultScreen_ActionMenuGetOptionIndex(menu)) {
        case 0:
            OV_S32_AT(menu, 164) = 2;
            break;
        case 1:
            OV_S32_AT(menu, 164) = 1;
            break;
        }
    } else if (cur_state == 1) {
        switch (OV_S32_AT(menu, 4)) {
        case 0:
            OV_S16_AT(event_out, 0) = 5;
            OV_S16_AT(event_out, 2) = 0;
            OV_S32_AT(event_out, 4) = OV_S32_AT(menu, 152);
            break;
        case 1:
            OV_S32_AT(menu, 164) = 0;
            break;
        }
    } else if (cur_state == 2) {
        switch (OV_S32_AT(menu, 4)) {
        case 0:
            OV_S16_AT(event_out, 0) = 11;
            OV_S16_AT(event_out, 2) = OV_S32_AT(GameStateManager_GetInstance(), 16);
            break;
        case 1:
            OV_S32_AT(menu, 164) = 0;
            break;
        }
    }
    return 1;
}
