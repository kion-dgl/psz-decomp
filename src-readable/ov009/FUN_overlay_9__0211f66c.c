// FUN_overlay_9__0211f66c - readable. matched: src/ov009/FUN_overlay_9__0211f66c.c
/* Construct a status prompt submenu, initialize its prompt sprite, and draw its mode message. */
#define OV_SELF_0211F66C
#include "psz_ov009.h"

void *OptionMenu_StatusPromptCtor(char *menu, int prompt_mode)
{
    void *msg_slot;

    SubBgMenu_Ctor(menu, 0);
    OV_U32_AT(menu, 0) = OV_U32(g_OptionMenu_StatusPromptVtable);
    OV_S32_AT(menu, 108) = prompt_mode;
    OV_S32_AT(menu, 112) = 0;
    G8SoundSubHandler_Init(menu + 116);
    OV_S32_AT(menu, 104) = 0;
    if (OV_S32_AT(menu, 108) == 2)
        OV_S32_AT(menu, 108) = 3;
    msg_slot = MsgTableMgr_GetSlot(0);
    if (msg_slot) {
        switch (OV_S32_AT(menu, 108)) {
        case 0:
            SubMapText_DrawCentered(menu, MsgTable_LookupPair(msg_slot, 8, 7));
            break;
        case 1:
        case 3:
            SubMapText_DrawCentered(menu, MsgTable_LookupPair(msg_slot, 0, 6));
            break;
        case 2:
            SubMapText_DrawCentered(menu, MsgTable_LookupPair(msg_slot, 8, 11));
            break;
        }
    }
    return menu;
}
