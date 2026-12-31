// FUN_overlay_9__0211f968 - readable. matched: src/ov009/FUN_overlay_9__0211f968.c
/* Construct a confirmation dialog submenu and populate it from its initial dialog descriptor record. */
#define OV_SELF_0211F968
#include "psz_ov009.h"

void *OptionMenu_ConfirmDialogCtor(char *menu, int dialog_idx)
{
    SubBgMenu_Ctor(menu, 0);
    OV_U32_AT(menu, 0) = OV_U32(g_OptionMenu_ConfirmDialogVtable);
    OV_S32_AT(menu, 108) = dialog_idx;
    OV_S32_AT(menu, 112) = 0;
    OV_S32_AT(menu, 116) = -1;
    G8SoundSubHandler_Init(menu + 120);
    OptionMenu_ConfirmDialogLoadRecord(menu, OV_S32_AT(menu, 108));
    return menu;
}
