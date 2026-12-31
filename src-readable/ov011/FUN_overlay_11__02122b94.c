// FUN_overlay_11__02122b94 - readable. matched: src/ov011/FUN_overlay_11__02122b94.c
/* Configure main-screen BG3 and load the Character Creation or Dressing Room 3D preview backdrop. */
#define OV_SELF_02122B94
#include "psz_ov011.h"

void CharCreate_PreviewSetupBg(unsigned char *preview, int alt_backdrop)
{
    void *bg_res;

    *OV011_REG_BG0CNT_MAIN = *OV011_REG_BG0CNT_MAIN & ~3u;
    G2_SetVisiblePlaneMask(1);
    G2_SetVisiblePlaneMask(8);
    *OV011_REG_BG3CNT_MAIN = (*OV011_REG_BG3CNT_MAIN & 0x43u) | 0x84u;
    if (!alt_backdrop) {
        bg_res = g_CharCreate_PreviewBgPaths[1];
        if (g_CharCreate_ModeFlags[1] == 1)
            bg_res = g_CharCreate_PreviewBgPaths[3];
        G2dBgLayer_LoadSync(preview + 4, bg_res, 3, 0, 1);
    } else {
        bg_res = g_CharCreate_PreviewBgPaths[2];
        if (g_CharCreate_ModeFlags[1] == 1)
            bg_res = g_CharCreate_PreviewBgPaths[0];
        G2dBgLayer_LoadSync(preview + 4, bg_res, 3, 0, 1);
    }
}
