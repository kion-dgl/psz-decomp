// FUN_overlay_7__0211f014 - readable. matched: src/ov007/FUN_overlay_7__0211f014.c
/* Destroy the singleton sub-screen detail panel via vtable slot 2 and clear its pointer. */
#define OV_SELF_0211F014
#include "psz_ov007.h"

void ResultScreen_DestroyDetailPanel(void)
{
    void *panel = g_ResultScreen_DetailPanel;

    if (panel) {
        if (panel) {
            if (panel)
                OV_VCALL0_VOID(panel, 2);
            g_ResultScreen_DetailPanel = 0;
        }
    }
}
