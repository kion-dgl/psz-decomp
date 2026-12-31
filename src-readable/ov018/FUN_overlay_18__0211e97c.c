// FUN_overlay_18__0211e97c - readable. matched: src/ov018/FUN_overlay_18__0211e97c.c
/* Deleting destructor for the customization panel. */
#define OV_SELF_0211E97C
#include "psz_ov018.h"

char *WirelessMenu_CustomizeDeletingDtor(char *panel)
{
    OV_S32_AT(panel, 0) = OV_U32(g_WirelessMenu_CustomizeVtable);
    TextBoxCanvas_ClearSurface(panel + 8, 0);
    PaletteFade_Reset(panel + 8);
    WirelessMenu_CustomizeUnloadRes(panel);
    WirelessMenu_OptionListDtor(panel + 72);
    PaletteFade_NullCallback(panel + 8);
    UiV6_TouchMenuBaseDtor(panel + 4);
    psz_delete(panel);
    return panel;
}
