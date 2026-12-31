// FUN_overlay_9__0211f790 - readable. matched: src/ov009/FUN_overlay_9__0211f790.c
/* Gate status-prompt state transitions across its four modes, updating prompt text on mid-step matches. */
#define OV_SELF_0211F790
#include "psz_ov009.h"

int OptionMenu_StatusPromptCanTransition(int *menu, int action_code)
{
    if (action_code == -1)
        return 0;
    switch (menu[27]) {
    case 0:
        if (action_code == 2) {
            menu[27] = 1;
            SubMapText_DrawCentered(menu, MsgTableMgr_LookupEntry(0, 0, 6));
            return 0;
        }
        return OV_BOOL_TEST(action_code != 1);
    case 1:
        return OV_BOOL_TEST(action_code != 2);
    case 2:
        if (action_code == 12) {
            menu[27] = 3;
            SubMapText_DrawCentered(menu, MsgTableMgr_LookupEntry(0, 0, 6));
            return 0;
        }
        return OV_BOOL_TEST(action_code != 11 && action_code != 10);
    case 3:
        return OV_BOOL_TEST(action_code != 12);
    }
    return 1;
}
