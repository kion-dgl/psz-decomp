// FUN_overlay_14__02120138 - readable. matched: src/ov014/FUN_overlay_14__02120138.c
/* Enable main BG0/BG3 planes, configure BG3CNT, and load the character preview backdrop. */
#define OV_SELF_02120138
#include "psz_ov014.h"

#pragma opt_propagation off

void MainMenu_PreviewSetupBg3(void *preview)
{
    int screen_base;
    int char_base;

    G2_SetVisiblePlaneMask(1);
    char_base = 1;
    screen_base = 0;
    G2_SetVisiblePlaneMask(8);
    *OV014_REG_BG3CNT_MAIN = OV_U16((char_base << 2) | ((screen_base << 8) | (0x80 | (*OV014_REG_BG3CNT_MAIN & 0x43))));
    G2dBgLayer_LoadSync(preview, g_MainMenu_PreviewBgPath, 3, 0, 1);
}
