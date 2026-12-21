// FUN_overlay_18__0211ede0 - readable. matched: src/ov018/FUN_overlay_18__0211ede0.c
/* Release the customization panel sprite bank and clear sub-screen BG0 VRAM buffers. */
#define OV_SELF_0211EDE0
#define OV018_ARM_BG0_FILL
#include "psz_ov018.h"

void WirelessMenu_CustomizeUnloadRes(WirelessMenuCustomizePanel *panel)
{
    if (panel->sprite_handle != -1)
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &panel->sprite_handle);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    {
        unsigned char *bg_ctx = panel->bg_ctx;
        int char_len = OV018_BG_CHAR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(bg_ctx), char_len);
    }
    {
        unsigned char *bg_ctx = panel->bg_ctx;
        int scr_len = OV018_BG_SCR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(bg_ctx), scr_len);
    }
}
