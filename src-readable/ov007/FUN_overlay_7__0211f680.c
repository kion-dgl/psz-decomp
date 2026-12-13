// FUN_overlay_7__0211f680 - readable. matched: src/ov007/FUN_overlay_7__0211f680.c
/* Enter confirmation prompt state 1 and render its title, prompt text, and Yes/No labels. */
#define OV_SELF_0211F680
#include "psz_ov007.h"

void ResultScreen_ActionMenuShowConfirmA(char *menu)
{
    void *msg_main;
    void *msg_common;

    OV_S32_AT(menu, 156) = 1;
    OV_S32_AT(menu, 164) = OV_S32_AT(menu, 156);
    OV_S32_AT(menu, 8) = 2;
    OV_S32_AT(menu, 4) = 1;
    OV_S32_AT(menu, 12) = 0;

    msg_main = MsgTableMgr_GetSlot(0);
    msg_common = MsgTableMgr_GetSlot(1);
    if (msg_main && msg_common) {
        ResultScreen_DrawOrClearText(menu + 20, 0, 0, 0);
        ResultScreen_DrawOrClearText(menu + 20, MsgTable_LookupPair(msg_main, 5, 6), 0, 0);
        ResultScreen_DrawOrClearText(menu + 80, 0, 0, 0);
        ResultScreen_DrawOrClearText(menu + 80, MsgTable_LookupPair(msg_main, 6, 2), 100, 0);
        ResultScreen_DrawOrClearText(menu + 80, MsgTable_LookupPair(msg_common, 2, 0), 100, 41);
        ResultScreen_DrawOrClearText(menu + 80, MsgTable_LookupPair(msg_common, 2, 1), 100, 51);
    }
}
