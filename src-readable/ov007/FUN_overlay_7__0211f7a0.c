// FUN_overlay_7__0211f7a0 - readable. matched: src/ov007/FUN_overlay_7__0211f7a0.c
/* Enter confirmation prompt state 2 and render its alternate title, prompt text, and Yes/No labels. */
#define OV_SELF_0211F7A0
#include "psz_ov007.h"

void ResultScreen_ActionMenuShowConfirmB(char *menu)
{
    void *msg_main;
    void *msg_common;

    OV_S32_AT(menu, 156) = 2;
    OV_S32_AT(menu, 164) = OV_S32_AT(menu, 156);
    OV_S32_AT(menu, 8) = 2;
    OV_S32_AT(menu, 4) = 0;
    OV_S32_AT(menu, 12) = 0;
    msg_main = MsgTableMgr_GetSlot(0);
    msg_common = MsgTableMgr_GetSlot(1);
    if (!msg_main || !msg_common)
        return;
    ResultScreen_DrawOrClearText(menu + 20, 0, 0, 0);
    ResultScreen_DrawOrClearText(menu + 20, MsgTable_LookupPair(msg_main, 5, 7), 0, 0);
    ResultScreen_DrawOrClearText(menu + 80, 0, 0, 0);
    ResultScreen_DrawOrClearText(menu + 80, MsgTable_LookupPair(msg_main, 7, 0), 100, 0);
    ResultScreen_DrawOrClearText(menu + 80, MsgTable_LookupPair(msg_common, 2, 0), 100, 41);
    ResultScreen_DrawOrClearText(menu + 80, MsgTable_LookupPair(msg_common, 2, 1), 100, 51);
}
