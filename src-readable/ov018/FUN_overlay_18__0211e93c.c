// FUN_overlay_18__0211e93c - readable. matched: src/ov018/FUN_overlay_18__0211e93c.c
/* Tear down the customization panel text surface, resources, option list, and BG layer. */
#define OV_SELF_0211E93C
#include "psz_ov018.h"

char *WirelessMenu_CustomizeDtor(char *panel)
{
    OV_S32_AT(panel, 0) = OV_U32(g_WirelessMenu_CustomizeVtable);
    TextBoxCanvas_ClearSurface(panel + 8, 0);
    PaletteFade_Reset(panel + 8);
    WirelessMenu_CustomizeUnloadRes(panel);
    WirelessMenu_OptionListDtor(panel + 72);
    PaletteFade_NullCallback(panel + 8);
    UiV6_TouchMenuBaseDtor(panel + 4);
    return panel;
}
