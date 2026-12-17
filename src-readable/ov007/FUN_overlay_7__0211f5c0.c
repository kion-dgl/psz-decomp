// FUN_overlay_7__0211f5c0 - readable. matched: src/ov007/FUN_overlay_7__0211f5c0.c
/* Enter the root action menu state and render enabled action labels onto the header canvas. */
#define OV_SELF_0211F5C0
#include "psz_ov007.h"

#pragma opt_propagation off
void ResultScreen_ActionMenuShowRoot(char *menu)
{
    void *msg_table;
    const signed char *label;
    int option_idx;
    int cursor_y;

    OV_S32_AT(menu, 156) = 0;
    OV_S32_AT(menu, 164) = OV_S32_AT(menu, 156);
    OV_S32_AT(menu, 8) = ResultScreen_ActionMenuCountOptions(menu);
    OV_S32_AT(menu, 4) = 0;
    OV_S32_AT(menu, 12) = 1;
    label = 0;
    if (label)
        TextLayer_DrawControlStr(menu + 80, label, 0, 0, 2);
    else
        TextBoxCanvas_ClearSurface(menu + 80, 0);
    msg_table = MsgTableMgr_GetSlot(0);
    if (msg_table) {
        label = 0;
        if (label)
            TextLayer_DrawControlStr(menu + 20, label, 0, 0, 2);
        else
            TextBoxCanvas_ClearSurface(menu + 20, 0);
        cursor_y = 0;
        option_idx = 0;
        do {
            if (OV_U32_AT(menu, 160) & (1U << option_idx)) {
                label = MsgTable_LookupPair(msg_table, 5, g_ResultScreen_ActionMsgIds[option_idx]);
                if (label)
                    TextLayer_DrawControlStr(menu + 20, label, 0, cursor_y, 2);
                else
                    TextBoxCanvas_ClearSurface(menu + 20, 0);
                cursor_y += 16;
            }
            option_idx++;
        } while (option_idx < 2);
    }
}
