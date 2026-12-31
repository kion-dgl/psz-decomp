// FUN_overlay_18__021220a8 - readable. matched: src/ov018/FUN_overlay_18__021220a8.c
/* Clear the keyboard text canvas, release all 4 sprite banks, and wipe sub-BG0 VRAM. */
#define OV_SELF_021220A8
#define OV018_ARM_BG0_FILL
#include "psz_ov018.h"

void WirelessMenu_KbReleaseGraphics(WirelessMenuKbGfxView *kb)
{
    int bank_idx;
    TextBoxCanvas_ClearSurface(kb->text_box, 0);
    PaletteFade_Reset(kb->text_box);
    for (bank_idx = 0; bank_idx < 4; bank_idx++) {
        if (kb->sprite_handles[bank_idx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &kb->sprite_handles[bank_idx]);
    }
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    {
        unsigned char *bg_ctx = kb->bg_ctx;
        int char_len = OV018_BG_CHAR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(bg_ctx), char_len);
    }
    {
        unsigned char *bg_ctx = kb->bg_ctx;
        int scr_len = OV018_BG_SCR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(bg_ctx), scr_len);
    }
}
