// FUN_overlay_11__02121b68 - readable. matched: src/ov011/FUN_overlay_11__02121b68.c
/* Release the customization panel sprite bank and clear sub BG0 character and screen VRAM. */
#define OV_SELF_02121B68
#define OV011_ARM_GX_BG0_ARG
#define OV011_ARM_CPU_FILL_FAST
#include "psz_ov011.h"

void CharCreate_CustomizeReleaseGraphics(CharCreateCustomizePanel *panel)
{
    if (panel->sprite_handle != -1)
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &panel->sprite_handle);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    {
        unsigned char *bg_ctx = panel->bg_layer_ctx;
        int char_bytes = OV011_BG_CHAR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(bg_ctx), OV_U32(char_bytes));
    }
    {
        unsigned char *bg_ctx = panel->bg_layer_ctx;
        int scr_bytes = OV011_BG_SCR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(bg_ctx), OV_U32(scr_bytes));
    }
}
