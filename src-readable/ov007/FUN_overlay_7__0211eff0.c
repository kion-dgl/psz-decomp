// FUN_overlay_7__0211eff0 - readable. matched: src/ov007/FUN_overlay_7__0211eff0.c
/* Allocate and construct the singleton sub-screen detail panel if it does not yet exist. */
#define OV_SELF_0211EFF0
#include "psz_ov007.h"

void ResultScreen_CreateDetailPanel(void)
{
    if (!g_ResultScreen_DetailPanel) {
        void *panel = psz_new(136);
        if (panel)
            panel = ResultScreen_DetailPanelCtor(panel);
        g_ResultScreen_DetailPanel = panel;
    }
}
