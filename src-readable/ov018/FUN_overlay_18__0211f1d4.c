// FUN_overlay_18__0211f1d4 - readable. matched: src/ov018/FUN_overlay_18__0211f1d4.c
/* Allocate and construct a confirmation panel instance. */
#define OV_SELF_0211F1D4
#include "psz_ov018.h"

void *WirelessMenu_CreateConfirmPanel(void)
{
    void *panel = psz_new(112);
    if (panel)
        panel = WirelessMenu_ConfirmPanelCtor(panel);
    return panel;
}
