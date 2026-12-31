// FUN_overlay_9__02120adc - readable. matched: src/ov009/FUN_overlay_9__02120adc.c
/* Construct an error dialog submenu, reset party state, and format the last network error message. */
#define OV_SELF_02120ADC
#include "psz_ov009.h"

void *OptionMenu_ErrorDialogCtor(char *menu, int error_option)
{
    OptionMenuPromptEntry btn_entry;
    char msg_buf[256];
    int err_code = 0;
    int err_mode;
    char *err_prefix;

    SubBgMenu_Ctor(menu, 1);
    OV_U32_AT(menu, 0) = OV_U32(g_OptionMenu_ErrorDialogVtable);
    OV_S32_AT(menu, 108) = error_option;
    G8SoundSubHandler_Init(menu + 112);
    if (OV_S32_AT(menu, 108) < 1) {
        PartyMgr_ResetGlobal();
        btn_entry.kind = 7;
        btn_entry.key = g_OptionMenu_ErrorDialogKeys[OV_S32_AT(menu, 108)];
        PairSlotTable_CopyEntry(menu, 0, &btn_entry);
        err_code = NetSession_GetLastErrorCode();
        err_mode = NetSession_GetLastErrorMode();
        if (err_code > 0) {
            err_prefix = MsgTableMgr_LookupEntry(0, 10, 1);
            TextFmt_Printf(msg_buf, 256, g_OptionMenu_ErrorFmtStr, err_prefix, err_code,
                           ItemCatalog_GetCategoryLabel(err_code, err_mode, 0));
        } else
            PSZ_StrCopyPadControl1(msg_buf, ItemCatalog_GetCategoryLabel(0, err_mode, 0), 256);
        SubMapText_DrawCentered(menu, msg_buf);
    }
    return menu;
}
