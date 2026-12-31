// FUN_overlay_18__0211f1fc - readable. matched: src/ov018/FUN_overlay_18__0211f1fc.c
/* Allocate and construct a character customization panel instance. */
#define OV_SELF_0211F1FC
#include "psz_ov018.h"

void *WirelessMenu_CreateCustomizePanel(void)
{
    void *panel = psz_new(96);
    if (panel)
        panel = WirelessMenu_CustomizeCtor(panel);
    return panel;
}
