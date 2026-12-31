// FUN_overlay_18__0211f1e8 - readable. matched: src/ov018/FUN_overlay_18__0211f1e8.c
/* Allocate and construct a name-entry panel instance. */
#define OV_SELF_0211F1E8
#include "psz_ov018.h"

void *WirelessMenu_CreateNamePanel(void)
{
    void *panel = psz_new(12);
    if (panel)
        panel = WirelessMenu_NamePanelCtor(panel);
    return panel;
}
