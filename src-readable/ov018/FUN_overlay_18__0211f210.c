// FUN_overlay_18__0211f210 - readable. matched: src/ov018/FUN_overlay_18__0211f210.c
/* Allocate and construct a race/class selection panel instance. */
#define OV_SELF_0211F210
#include "psz_ov018.h"

void *WirelessMenu_CreateClassPanel(void)
{
    void *panel = psz_new(40);
    if (panel)
        panel = WirelessMenu_ClassPanelCtor(panel);
    return panel;
}
